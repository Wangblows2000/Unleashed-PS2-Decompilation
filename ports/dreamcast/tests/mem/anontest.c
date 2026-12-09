/* dc_vmem ANON regions (demand-backed, zero-filled on first touch, never evicted; docs/MEMORY_FIT.md section 14).
 * Built twice: grain 64 KiB (default) and grain 1 MiB (-DGRAIN_1M). Needs real TLB misses: FLYCAST_FULLMMU=1.
 * Serial: "TEST <name> PASS|FAIL", "INFO ...", "ANONTEST DONE <fails>". */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdint.h>
#include <arch/timer.h>
#include <arch/cache.h>
#include "dc_vmem.h"

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

#define VA    0x10000000u               /* ANON region (P0, unused by KOS) */
#define ALIAS 0x30000000u               /* second view, same 1 MiB phase */
#define VA4   0x18000000u               /* 4 KiB ANON region (64 KiB grain build) */
#define ALIAS4 0x38000000u
#define MB    (1u << 20)
#ifdef GRAIN_1M
#define GRAIN DC_VM_1M
#define POOL  (3u * MB)                 /* 3 groups */
#define SIZE  (4u * MB + 0x30000u)      /* 4 full groups + a 192 KiB partial group: more than the pool */
#else
#define GRAIN DC_VM_64K
#define POOL  (24u * DC_VM_FRAME)
#define SIZE  (64u * DC_VM_FRAME)       /* more pages than frames */
#endif
#define PG DC_VM_FRAME

static volatile int fatal_seen, fatal_reason;
static int hook(const dc_vm_fatal_t *f, void *irq_ctx) {   /* out of frames: skip the faulting instruction */
    irq_context_t *c = irq_ctx;
    fatal_seen++; fatal_reason = f->reason;
    c->pc += 2;                                         /* skip poke()'s mov.l r5,@r4 */
    return 1;
}
/* one 32-bit store at a known instruction (the hook skips it; never in a delay slot) */
static void __attribute__((noinline)) poke(uint32_t va, uint32_t v) {
    register uint32_t a __asm__("r4") = va, d __asm__("r5") = v;
    __asm__ volatile("mov.l r5,@r4" :: "r"(a), "r"(d) : "memory");
}
/* accessors are compiler barriers: the miss handler updates dc_vm_stats behind the compiler's back */
static uint32_t rd(uint32_t a) { uint32_t v = *(volatile uint32_t *)(uintptr_t)a; __asm__ volatile("" ::: "memory"); return v; }
static void wr(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; __asm__ volatile("" ::: "memory"); }
static uint32_t p2(uint32_t pa) { return *(volatile uint32_t *)(uintptr_t)(pa | 0xA0000000u); }

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    uint32_t g = GRAIN == DC_VM_1M ? MB : PG;
    uint8_t *pool = memalign(g, POOL);
    memset(pool, 0xA5, POOL);                           /* garbage: a backed page must still read zero */
    dcache_wback_range((uintptr_t)pool, POOL);
    CHECK("init", pool && dc_vm_init(NULL, 0) == 0 && dc_vm_anon_pool(pool, POOL, GRAIN) == 0, "init");
    int id = dc_vm_add_anon(VA, SIZE);
    CHECK("add_anon_alias", id >= 0 && dc_vm_add_alias(ALIAS, id) >= 0, "id %d", id);
    CHECK("misaligned_rejected", dc_vm_add_anon(VA + SIZE + 0x8000u, PG) < 0, "accepted");

    /* first touch by a read: zero, one frame (grain) used */
    uint32_t z = rd(VA + 0x1234 * 4);
    CHECK("first_read_zero", z == 0 && dc_vm_stats.anon_frames_used == g / PG, "val %08lx frames %lu", (unsigned long)z,
          (unsigned long)dc_vm_stats.anon_frames_used);
    int allz = 1;
    for (uint32_t a = VA; a < VA + PG; a += 4) if (rd(a)) { allz = 0; break; }
    CHECK("page_all_zero", allz, "garbage visible");
    /* peek (diagnostic scans): never backs */
    uint32_t pk = 0, u0 = dc_vm_stats.anon_frames_used;
    int pb = dc_vm_anon_peek(VA, &pk), pu = dc_vm_anon_peek(VA + 2 * MB + 0x40, NULL), po = dc_vm_anon_peek(0x0C000000u, NULL);
    CHECK("peek", pb == 1 && pk == dc_vm_phys(VA, NULL) && pu == 0 && po == -1 && dc_vm_stats.anon_frames_used == u0,
          "pb %d pu %d po %d", pb, pu, po);
    /* write via the region, read via the alias and via P2 (memory, after write-back) */
    for (uint32_t k = 0; k < 256; k++) wr(VA + k * 4, 0xC0DE0000u | k);
    int ok = 1;
    for (uint32_t k = 0; k < 256; k++) if (rd(ALIAS + k * 4) != (0xC0DE0000u | k)) ok = 0;
    CHECK("alias_same_page", ok, "alias differs");
    uint32_t run = 0, pa = dc_vm_phys(VA, &run);
    dcache_wback_range((uintptr_t)(pa | 0x80000000u), 1024);
    CHECK("phys_sees_data", p2(pa + 8) == (0xC0DE0000u | 2), "p2 %08lx", (unsigned long)p2(pa + 8));
    /* zero fill reached memory (DMA would see zeros, no stale write-back later) */
    uint32_t pz = dc_vm_phys(VA + PG / 2, NULL);
    CHECK("zero_in_memory", p2(pz) == 0 && p2(pz + 0x100) == 0, "p2 %08lx", (unsigned long)p2(pz));
    /* survives a TLB flush (refilled from the page table, not re-zeroed) */
    dc_vm_flush();
    uint32_t m0 = dc_vm_stats.miss_anon;
    CHECK("persist_after_flush", rd(VA + 4 * 7) == (0xC0DE0000u | 7) && dc_vm_stats.miss_anon == m0 + 1, "val %08lx misses %lu",
          (unsigned long)rd(VA + 4 * 7), (unsigned long)(dc_vm_stats.miss_anon - m0));
    /* DMA path: an untouched page backed by dc_vm_phys, zero, then visible through the VA */
    uint32_t d0 = dc_vm_stats.anon_dma_backed, va2 = VA + (GRAIN == DC_VM_1M ? MB : 3 * PG);
    uint32_t pd = dc_vm_phys(va2 + 0x40, &run);
    *(volatile uint32_t *)(uintptr_t)((pd & ~3u) | 0xA0000000u) = 0x5EED5EEDu;   /* "DMA" store to memory */
    CHECK("dma_backs_page", pd != 0xFFFFFFFFu && dc_vm_stats.anon_dma_backed == d0 + 1 && rd(va2 + 0x40) == 0x5EED5EEDu
          && rd(va2) == 0, "pd %08lx dma %lu val %08lx", (unsigned long)pd, (unsigned long)(dc_vm_stats.anon_dma_backed - d0),
          (unsigned long)rd(va2 + 0x40));
    CHECK("phys_run", run >= PG - 0x40 && run % PG == PG - 0x40, "run %lu", (unsigned long)run);
#ifdef GRAIN_1M
    /* a group is one frame: pages of the same MiB share it, physically contiguous; partial last group: 64 KiB entries */
    uint32_t pa5 = dc_vm_phys(VA + 5 * PG, NULL), pa0 = dc_vm_phys(VA, NULL);
    CHECK("group_contiguous", pa5 == pa0 + 5 * PG, "pa0 %08lx pa5 %08lx", (unsigned long)pa0, (unsigned long)pa5);
    wr(VA + 4 * MB + 0x20000u, 0x77);                    /* partial group (3rd and last frame of the pool) */
    CHECK("partial_group", rd(VA + 4 * MB + 0x20000u) == 0x77 && rd(ALIAS + 4 * MB + 0x20000u) == 0x77, "val");
#else
    /* touch order: pages map to frames in first-touch order, not by address */
    wr(VA + 40 * PG, 1); wr(VA + 10 * PG, 2);
    uint32_t p40 = dc_vm_phys(VA + 40 * PG, NULL), p10 = dc_vm_phys(VA + 10 * PG, NULL);
    CHECK("touch_order", p10 == p40 + PG, "p40 %08lx p10 %08lx", (unsigned long)p40, (unsigned long)p10);
#endif
#ifdef GRAIN_1M
    CHECK("anon4k_needs_64k_pool", dc_vm_add_anon4k(VA4, 16 * 4096) < 0, "accepted");
#else
    /* 4 KiB regions (sparse ranges): 4 KiB slots of a 64 KiB frame, cache colour kept, 4 KiB UTLB entries */
    uint32_t f0 = dc_vm_stats.anon_frames_used, k0 = dc_vm_stats.anon_4k_pages;
    int id4 = dc_vm_add_anon4k(VA4, 16 * 4096);
    CHECK("anon4k_add", id4 >= 0 && dc_vm_add_alias(ALIAS4, id4) >= 0 && dc_vm_add_alias(ALIAS4 + 0x1000u, id4) < 0, "id %d", id4);
    uint32_t z4 = rd(VA4 + 0x1000u + 0x10);
    wr(VA4 + 0x5000u + 0x20, 0xF00D0005u);
    wr(VA4 + 0x1000u + 0x24, 0xF00D0001u);
    uint32_t q1 = dc_vm_phys(VA4 + 0x1000u, &run), q5 = dc_vm_phys(VA4 + 0x5000u, NULL);
    CHECK("anon4k_colour", z4 == 0 && (q1 & 0x3000u) == 0x1000u && (q5 & 0x3000u) == 0x1000u && (q1 & ~0xFFFFu) == (q5 & ~0xFFFFu)
          && q1 != q5, "q1 %08lx q5 %08lx", (unsigned long)q1, (unsigned long)q5);
    CHECK("anon4k_one_frame", dc_vm_stats.anon_frames_used == f0 + 1 && dc_vm_stats.anon_4k_pages == k0 + 2 && run == 4096,
          "frames +%lu 4k +%lu run %lu", (unsigned long)(dc_vm_stats.anon_frames_used - f0),
          (unsigned long)(dc_vm_stats.anon_4k_pages - k0), (unsigned long)run);
    CHECK("anon4k_alias", rd(ALIAS4 + 0x5000u + 0x20) == 0xF00D0005u && rd(ALIAS4 + 0x1000u + 0x24) == 0xF00D0001u, "alias");
    dc_vm_flush();
    uint32_t m4 = dc_vm_stats.miss_anon;
    uint32_t v5 = rd(VA4 + 0x5000u + 0x20), v5b = rd(VA4 + 0x5800u), v6 = rd(VA4 + 0x6000u);
    CHECK("anon4k_refill", v5 == 0xF00D0005u && v5b == 0 && v6 == 0 && dc_vm_stats.miss_anon == m4 + 1
          && dc_vm_stats.anon_4k_pages == k0 + 3, "v5 %08lx misses %lu 4k +%lu", (unsigned long)v5,
          (unsigned long)(dc_vm_stats.miss_anon - m4), (unsigned long)(dc_vm_stats.anon_4k_pages - k0));
#endif
    /* carve: platform blocks (overlay images) from the pool's untouched top; ANON's limit drops while they are out */
    {
        uint32_t fr0 = dc_vm_stats.anon_frames, unit = (((100000u + PG - 1) & ~(PG - 1)) + g - 1) & ~(g - 1), room = (fr0 - dc_vm_stats.anon_frames_used) * PG;
        uint8_t *c1 = room >= unit ? dc_vm_anon_carve(100000u) : NULL;
        int ok = c1 && !((uintptr_t)c1 & (PG - 1)) && c1 >= pool && c1 + 100000u <= pool + POOL
                 && dc_vm_stats.anon_frames == fr0 - unit / PG;
        if (c1) { memset(c1, 0xA5, 100000u); ok = ok && c1[99999] == 0xA5; }
        CHECK("carve", room < unit || ok, "c1 %p frames %lu -> %lu", (void *)c1, (unsigned long)fr0, (unsigned long)dc_vm_stats.anon_frames);
        CHECK("carve_too_big", dc_vm_anon_carve(POOL) == NULL, "accepted");
        CHECK("uncarve", (!c1 || dc_vm_anon_uncarve(c1) == 1) && dc_vm_anon_uncarve(pool) == 0 && dc_vm_stats.anon_frames == fr0,
              "frames %lu (was %lu)", (unsigned long)dc_vm_stats.anon_frames, (unsigned long)fr0);
    }
    /* release (game heap free, src/mem/dc_heaprel.c): whole 64 KiB pages go back, read zero, the frame is reused */
    {
        uint32_t va = VA + 20 * PG, u0, r0 = dc_vm_stats.anon_released, pa0 = 0, pa1 = 0;
        wr(va + 0x10, 0xFEEDu);
        int bk = dc_vm_anon_peek(va, &pa0);
        u0 = dc_vm_stats.anon_frames_used;
        int part = dc_vm_anon_release(va + 4, PG), n = dc_vm_anon_release(va, PG);
#ifdef GRAIN_1M
        (void)bk; (void)u0; (void)r0; (void)pa1;
        CHECK("release_1m_noop", part == 0 && n == 0 && rd(va + 0x10) == 0xFEEDu, "part %d n %d", part, n);
#else
        uint32_t u1 = dc_vm_stats.anon_frames_used, z = rd(va + 0x10);
        dc_vm_anon_peek(va, &pa1);
        CHECK("release", bk == 1 && part == 0 && n == 1 && u1 == u0 - 1 && dc_vm_stats.anon_released == r0 + 1,
              "bk %d part %d n %d used %lu -> %lu", bk, part, n, (unsigned long)u0, (unsigned long)u1);
        CHECK("release_zero_reuse", z == 0 && pa1 == pa0 && dc_vm_stats.anon_frames_used == u0 && rd(ALIAS + 20 * PG + 0x10) == 0,
              "val %08lx pa %08lx -> %08lx", (unsigned long)z, (unsigned long)pa0, (unsigned long)pa1);
#endif
    }
    /* exhaustion: fatal NOFRAME reported with the address (test hook skips the access) */
    dc_vm_fatal_hook = hook;
    uint32_t used = dc_vm_stats.anon_frames_used;
    for (uint32_t a = VA; a < VA + SIZE && !fatal_seen; a += PG) poke(a + 0x10, a);
    CHECK("exhaustion_fatal", fatal_seen == 1 && fatal_reason == DC_VM_F_NOFRAME && dc_vm_stats.anon_frames_used == POOL / PG,
          "seen %d reason %d used %lu (was %lu)", fatal_seen, fatal_reason, (unsigned long)dc_vm_stats.anon_frames_used, (unsigned long)used);
    dc_vm_fatal_hook = NULL;
    CHECK("data_kept", rd(VA + 4 * 7) == (0xC0DE0000u | 7) && rd(va2 + 0x40) == 0x5EED5EEDu, "lost");

    /* cost (emulator): zero fill per 64 KiB, and a TLB reload of a backed page */
    uint64_t c0 = timer_ns_gettime64();
    for (int i = 0; i < 200; i++) { dc_vm_flush(); (void)rd(VA + 4 * 7); }
    uint64_t soft = (timer_ns_gettime64() - c0) / 200;
    dc_vm_anon_report();
    printf("INFO grain %lu KiB: zero fill %lu ns per 64 KiB, reload of a backed page incl. flush %lu ns (emulator)\n",
           (unsigned long)(g >> 10), (unsigned long)(dc_vm_stats.anon_pages ? dc_vm_stats.anon_zero_ns / dc_vm_stats.anon_pages : 0),
           (unsigned long)soft);
    printf("ANONTEST DONE %d\n", fails);
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
