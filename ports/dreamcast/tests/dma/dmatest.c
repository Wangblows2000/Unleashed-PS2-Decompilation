/* DMA workstream test + benchmark ELF (build: tests/dma/Makefile -> build-dma/dmatest.elf, run in flycast).
 * Part 1: integrity tests of src/dma (address translation over a dc_psmem-like MMU map, PVR/AICA DMA data, alignment
 *         rejection, AICA PIO tail, queued concurrent completion order/IRQ context, deferred free, TA DMA scene).
 * Part 2: benchmark matrix (EMULATOR NUMBERS: flycast does not model caches, bus contention or PVR DMA time).
 * Serial lines: "TEST <name> PASS|FAIL ...", "BENCH <name> <bytes> <ns/op> <MB/s>", "DMATEST DONE <fails>". */
#include <kos.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <arch/cache.h>
#include <dc/sq.h>
#include <dc/spu.h>
#include <dc/pvr.h>
#include "dma/dc_dma.h"

static int fails;
#define CHECK(name, cond, ...) do { if (cond) printf("TEST %s PASS\n", name); else { fails++; printf("TEST %s FAIL ", name); printf(__VA_ARGS__); printf("\n"); } } while (0)

static uint32_t rng = 0x12345678u;
static uint32_t rnd(void) { rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5; return rng; }
static void fill(void *p, size_t n) { uint8_t *b = p; for (size_t i = 0; i < n; i++) b[i] = (uint8_t)rnd(); }

#define VRAM64(off) ((volatile uint8_t *)(0xA4000000u | (off)))
#define ARAM_RD(off) ((volatile uint32_t *)(0xA0800000u | (off)))
static int vram_eq(uint32_t off, const uint8_t *src, size_t n) {
    for (size_t i = 0; i < n; i += 4) if (*(volatile uint32_t *)(VRAM64(off) + i) != *(const uint32_t *)(src + i)) return (int)i + 1;
    return 0;
}
static int aram_eq(uint32_t off, const uint8_t *src, size_t n) {
    for (size_t i = 0; i < n; i += 4) { uint32_t v = g2_read_32((uintptr_t)ARAM_RD(off + i)); if (v != *(const uint32_t *)(src + i)) return (int)i + 1; }
    return 0;
}

/* ---- dc_psmem-like MMU map: two 1 MiB pages physically swapped (discontiguous), two adjacent ones, one 4 KiB page */
static uint8_t *blk;          /* 2 MiB, 1 MiB aligned (P1) */
static uint8_t *page4k;
static void map_test_pages(void) {
    blk = memalign(1 << 20, 2 << 20);
    page4k = memalign(4096, 4096);
    mmu_init_basic();
    uint32_t A = (uint32_t)blk & 0x1FFFFFFFu, B = A + (1 << 20);
    mmu_page_map_static(0x00600000, B, PAGE_SIZE_1M, MMU_ALL_RDWR, true);   /* 0x600000 -> B */
    mmu_page_map_static(0x00700000, A, PAGE_SIZE_1M, MMU_ALL_RDWR, true);   /* 0x700000 -> A (before B) */
    mmu_page_map_static(0x00A00000, A, PAGE_SIZE_1M, MMU_ALL_RDWR, true);   /* 0xA00000.. -> A, B adjacent */
    mmu_page_map_static(0x00B00000, B, PAGE_SIZE_1M, MMU_ALL_RDWR, true);
    mmu_page_map_static(0x00C03000, (uint32_t)page4k & 0x1FFFFFFFu, PAGE_SIZE_4K, MMU_ALL_RDWR, true);
}

static void test_phys(void) {
    size_t c = 0;
    uint32_t A = (uint32_t)blk & 0x1FFFFFFFu, B = A + (1 << 20);
    uint32_t p = dc_dma_phys((void *)0x00612340, &c);
    CHECK("phys_1m", p == B + 0x12340 && c == 0x100000 - 0x12340, "pa %lx want %lx contig %lx", (unsigned long)p, (unsigned long)(B + 0x12340), (unsigned long)c);
    p = dc_dma_phys((void *)0x00A80000, &c);
    CHECK("phys_merge", p == A + 0x80000 && c == 0x180000, "pa %lx contig %lx", (unsigned long)p, (unsigned long)c);
    p = dc_dma_phys((void *)0x00C03120, &c);
    CHECK("phys_4k", p == ((uint32_t)page4k & 0x1FFFFFFFu) + 0x120 && c == 0x1000 - 0x120, "pa %lx contig %lx", (unsigned long)p, (unsigned long)c);
    p = dc_dma_phys((void *)0x00D00000, NULL);
    CHECK("phys_unmapped", p == 0xFFFFFFFFu, "pa %lx", (unsigned long)p);
    p = dc_dma_phys((void *)0x8C123460, &c);
    CHECK("phys_p1", p == 0x0C123460, "pa %lx", (unsigned long)p);
    /* the mapping really aliases: write via 0x700000, read via P1 */
    *(volatile uint32_t *)0x00700040 = 0xCAFEF00D; dcache_wback_range(0x00700040, 4);
    CHECK("phys_alias", *(volatile uint32_t *)(0xA0000000u | (A + 0x40)) == 0xCAFEF00D, "alias read %lx", (unsigned long)*(volatile uint32_t *)(0xA0000000u | (A + 0x40)));
}

/* ---- PVR VRAM DMA data integrity (P1 source, P0 source split over discontiguous pages) */
static void test_pvr_vram(void) {
    static const uint32_t sizes[] = { 32, 64, 96, 4096, 65536, 262144, 1 << 20 };
    uint8_t *src = memalign(32, 1 << 20);
    pvr_ptr_t v = pvr_mem_malloc(1 << 20);
    uint32_t off = (uint32_t)v & 0xFFFFFF;
    int bad = 0;
    for (unsigned i = 0; i < sizeof sizes / sizeof *sizes; i++) {
        fill(src, sizes[i]);
        dc_dma_ticket t = dc_dma_pvr(src, off, sizes[i], DC_DMA_VRAM64, 0, NULL, NULL);
        dc_dma_wait(DC_DMA_PVR, t);
        int r = vram_eq(off, src, sizes[i]);
        if (!t || r) { bad++; printf("  vram size %lu ticket %lu mismatch at %d\n", (unsigned long)sizes[i], (unsigned long)t, r - 1); }
    }
    CHECK("pvr_vram64_p1", !bad, "%d sizes bad", bad);
    /* P0 source 0x6F0000..0x710000: crosses 0x700000 where physical goes B+0xF0000 -> A (discontiguous) */
    uint8_t *ps2 = (uint8_t *)0x006F0000;
    fill(ps2, 0x20000);
    uint32_t chunks0 = dc_dma_stats.chunks[DC_DMA_PVR];
    dc_dma_ticket t = dc_dma_pvr(ps2, off, 0x20000, DC_DMA_VRAM64, 0, NULL, NULL);
    dc_dma_wait(DC_DMA_PVR, t);
    int r = vram_eq(off, ps2, 0x20000);
    CHECK("pvr_vram64_p0_split", t && !r && dc_dma_stats.chunks[DC_DMA_PVR] - chunks0 == 2, "mismatch %d chunks %lu", r - 1,
          (unsigned long)(dc_dma_stats.chunks[DC_DMA_PVR] - chunks0));
    /* cache write-back: source written by the CPU just before submit (dirty lines) */
    for (int k = 0; k < 4096; k += 4) *(uint32_t *)(src + k) = 0xA5A50000u | k;
    t = dc_dma_pvr(src, off, 4096, DC_DMA_VRAM64, 0, NULL, NULL); dc_dma_wait(DC_DMA_PVR, t);
    CHECK("pvr_vram64_dirty_src", !vram_eq(off, src, 4096), "dirty source not written back");
    uint32_t rej0 = dc_dma_stats.rejected;
    CHECK("reject_unaligned_src", dc_dma_pvr(src + 4, off, 64, DC_DMA_VRAM64, 0, NULL, NULL) == 0, "accepted");
    CHECK("reject_len", dc_dma_pvr(src, off, 40, DC_DMA_VRAM64, 0, NULL, NULL) == 0, "accepted");
    CHECK("reject_aram_off", dc_dma_aica(0x100004, src, 64, 0, NULL, NULL) == 0, "accepted");
    CHECK("reject_count", dc_dma_stats.rejected - rej0 == 3, "%lu", (unsigned long)(dc_dma_stats.rejected - rej0));
    pvr_mem_free(v); free(src);
}

/* ---- AICA DMA data integrity + PIO tail */
static void test_aica(void) {
    static const uint32_t sizes[] = { 32, 64, 2048, 65536, 262144, 1 << 20 };
    uint8_t *src = memalign(32, (1 << 20) + 64);
    int bad = 0;
    for (unsigned i = 0; i < sizeof sizes / sizeof *sizes; i++) {
        fill(src, sizes[i]);
        dc_dma_ticket t = dc_dma_aica(0x100000, src, sizes[i], 0, NULL, NULL);
        dc_dma_wait(DC_DMA_AICA, t);
        int r = aram_eq(0x100000, src, sizes[i]);
        if (!t || r) { bad++; printf("  aram size %lu mismatch at %d\n", (unsigned long)sizes[i], r - 1); }
    }
    CHECK("aica_dma_p1", !bad, "%d sizes bad", bad);
    /* tail: 32*5 + 12 bytes; the 4 words after the rounded end stay untouched */
    uint32_t sentinel[4] = { 0x11111111, 0x22222222, 0x33333333, 0x44444444 };
    spu_memload(0x100000 + 172, sentinel, 16);
    fill(src, 172);
    dc_dma_ticket t = dc_dma_aica(0x100000, src, 172, 0, NULL, NULL);
    dc_dma_wait(DC_DMA_AICA, t);
    int r = aram_eq(0x100000, src, 172), r2 = aram_eq(0x100000 + 172, (uint8_t *)sentinel, 16);
    CHECK("aica_tail", t && !r && !r2, "data %d sentinel %d", r - 1, r2 - 1);
    fill(src, 12);
    t = dc_dma_aica(0x100200, src, 12, 0, NULL, NULL);
    CHECK("aica_tail_only", t && dc_dma_done(DC_DMA_AICA, t) && !aram_eq(0x100200, src, 12), "ticket %lu", (unsigned long)t);
    /* P0 source across the discontiguous boundary */
    uint8_t *ps2 = (uint8_t *)0x006F8000; fill(ps2, 0x10000);
    t = dc_dma_aica(0x110000, ps2, 0x10000, 0, NULL, NULL); dc_dma_wait(DC_DMA_AICA, t);
    CHECK("aica_dma_p0_split", t && !aram_eq(0x110000, ps2, 0x10000), "mismatch");
    free(src);
}

/* ---- many queued requests on both engines: completion order, IRQ context, data */
#define NQ 48
static volatile uint32_t cb_order[2][NQ], cb_count[2], cb_not_irq;
static void cb_rec(void *arg) {
    uint32_t a = (uint32_t)(uintptr_t)arg, e = a >> 16;
    if (!irq_inside_int()) cb_not_irq++;
    cb_order[e][cb_count[e]++ % NQ] = a & 0xFFFF;
}
static void test_concurrent(void) {
    uint8_t *src[NQ]; uint32_t len[NQ];
    pvr_ptr_t v = pvr_mem_malloc(NQ * 8192);
    uint32_t voff = (uint32_t)v & 0xFFFFFF;
    dc_dma_ticket tp[NQ], ta[NQ];
    cb_count[0] = cb_count[1] = 0; cb_not_irq = 0;
    for (int i = 0; i < NQ; i++) { len[i] = 32 * (1 + rnd() % 256); src[i] = memalign(32, len[i]); fill(src[i], len[i]); }
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < NQ; i++) {
        tp[i] = dc_dma_pvr(src[i], voff + i * 8192, len[i], DC_DMA_VRAM64, 0, cb_rec, (void *)(uintptr_t)i);
        ta[i] = dc_dma_aica(0x100000 + i * 8192, src[i], len[i], 0, cb_rec, (void *)(uintptr_t)(0x10000 | i));
    }
    uint64_t t1 = timer_ns_gettime64();
    dc_dma_wait_all();
    uint64_t t2 = timer_ns_gettime64();
    int order_ok = cb_count[0] == NQ && cb_count[1] == NQ, data_ok = 1, tick_ok = 1;
    for (int i = 0; i < NQ; i++) {
        if (cb_order[0][i] != (uint32_t)i || cb_order[1][i] != (uint32_t)i) order_ok = 0;
        if (vram_eq(voff + i * 8192, src[i], len[i]) || aram_eq(0x100000 + i * 8192, src[i], len[i])) data_ok = 0;
        if (!dc_dma_done(DC_DMA_PVR, tp[i]) || !dc_dma_done(DC_DMA_AICA, ta[i]) || (i && (tp[i] != tp[i - 1] + 1 || ta[i] != ta[i - 1] + 1))) tick_ok = 0;
    }
    CHECK("concurrent_order", order_ok, "pvr %lu aica %lu", (unsigned long)cb_count[0], (unsigned long)cb_count[1]);
    CHECK("concurrent_irq_ctx", cb_not_irq == 0, "%lu callbacks outside IRQ", (unsigned long)cb_not_irq);
    CHECK("concurrent_data", data_ok, "mismatch");
    CHECK("concurrent_tickets", tick_ok, "ticket sequence");
    printf("INFO concurrent: %d+%d requests submit %lu us, drain %lu us (emulator)\n", NQ, NQ, (unsigned long)((t1 - t0) / 1000), (unsigned long)((t2 - t1) / 1000));
    for (int i = 0; i < NQ; i++) free(src[i]);
    pvr_mem_free(v);
}

static void test_free_src(void) {
    struct mallinfo m0 = mallinfo();
    pvr_ptr_t v = pvr_mem_malloc(4096);
    for (int i = 0; i < 20; i++) {
        void *b = memalign(32, 4096); fill(b, 4096);
        dc_dma_pvr(b, (uint32_t)v, 4096, DC_DMA_VRAM64, DC_DMA_FREE_SRC, NULL, NULL);
    }
    dc_dma_wait_all(); dc_dma_poll();
    struct mallinfo m1 = mallinfo();
    CHECK("free_src", m1.uordblks <= m0.uordblks + 64, "in use before %d after %d", m0.uordblks, m1.uordblks);
    pvr_mem_free(v);
}

/* ---- TA: vertex stream generator (OP list, flat-coloured triangles inside the screen) */
static uint32_t *ta_buf;
static size_t ta_make(size_t bytes, int pattern) {
    pvr_poly_cxt_t cxt; pvr_poly_hdr_t hdr;
    pvr_poly_cxt_col(&cxt, PVR_LIST_OP_POLY); pvr_poly_compile(&hdr, &cxt);
    memcpy(ta_buf, &hdr, 32);
    size_t n = 1, nv = bytes / 32 - 1;
    nv -= nv % 3;
    for (size_t i = 0; i < nv; i++) {
        pvr_vertex_t *vx = (pvr_vertex_t *)(ta_buf + 8 * n++);
        size_t tri = i / 3, k = i % 3;
        float x = pattern ? 40.0f + (tri % 16) * 36.0f : 300.0f + (tri % 8), y = pattern ? 40.0f + (tri / 16) * 36.0f : 200.0f + (tri % 4);
        vx->flags = k == 2 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        vx->x = x + (k == 1 ? 30.0f : 0.0f); vx->y = y + (k == 2 ? 30.0f : 0.0f); vx->z = 1.0f;
        vx->u = vx->v = 0; vx->argb = pattern ? 0xFF000000u | (tri * 0x0F3A71u) : 0xFF808080u; vx->oargb = 0;
    }
    return n * 32;
}
static uint64_t ta_scene_submit(size_t bytes, int mode) {   /* 0 = SQ (pvr_prim), 1 = DMA + wait; returns ns */
    pvr_wait_ready();
    pvr_scene_begin();
    pvr_list_begin(PVR_LIST_OP_POLY);
    uint64_t t0 = timer_ns_gettime64();
    if (mode == 0) pvr_prim(ta_buf, bytes);
    else dc_dma_wait(DC_DMA_PVR, dc_dma_pvr(ta_buf, 0, bytes, DC_DMA_TA, 0, NULL, NULL));
    uint64_t t1 = timer_ns_gettime64();
    pvr_list_finish();
    pvr_scene_finish();
    return t1 - t0;
}
static void test_ta(void) {
    size_t n = ta_make(32 * (1 + 3 * 16 * 12), 1);   /* 192 coloured triangles: visible pattern (screenshot) */
    uint32_t r0 = dc_dma_stats.rejected;
    for (int f = 0; f < 3; f++) ta_scene_submit(n, 1);
    pvr_wait_ready();
    CHECK("ta_dma_scene", dc_dma_stats.rejected == r0, "rejected");
    printf("INFO ta_dma_scene: 192 triangles by DMA on screen (check build-dma/run_test/*.png)\n");
}

/* ================================================================ game memcpy/memmove replacements (dc_gmem.c) */
extern uint32_t func_0067EB10(uint32_t, uint32_t, uint32_t);   /* translated original EE memcpy (mips2c) */
extern uint32_t func_0067EBC0(uint32_t, uint32_t, uint32_t);   /* translated original EE memmove (mips2c) */
volatile uint32_t dc_trace[32], dc_trace_i;
/* Byte-exact comparison against the translated originals in one buffer, so every overlap case (dst < src,
 * dst == src, src < dst < src + n, disjoint) and every alignment pair is exercised; sizes 0..300 and large. */
static void test_gmem(void) {
    enum { W = 8192 };
    uint8_t *ref = memalign(32, W), *got = memalign(32, W), *init = memalign(32, W);
    uint32_t bad_cpy = 0, bad_mov = 0, bad_ret = 0, cases = 0, ovl = 0;
    for (int it = 0; it < 6000; it++) {
        uint32_t n = it < 4000 ? rnd() % 301 : (it < 5500 ? rnd() % 4096 : 4096 + rnd() % 3000);
        uint32_t s = rnd() % (W - n), d;
        int mode = it % 4;
        if (mode == 0) d = rnd() % (W - n);                                           /* anywhere */
        else if (mode == 1) { uint32_t k = n ? rnd() % (n + 1) : 0; d = s + k < W - n ? s + k : s; }   /* src <= dst */
        else if (mode == 2) { uint32_t k = n ? rnd() % (n + 1) : 0; d = s >= k ? s - k : 0; }           /* dst <= src */
        else { d = (rnd() % ((W - n) / 16)) * 16; s = (rnd() % ((W - n) / 16)) * 16; }               /* 16-aligned */
        if ((d < s + n && s < d + n) && n) ovl++;
        fill(init, W);
        for (int f = 0; f < 2; f++) {
            memcpy(ref, init, W); memcpy(got, init, W);
            uint32_t r0 = f ? func_0067EBC0((uint32_t)(ref + d), (uint32_t)(ref + s), n) : func_0067EB10((uint32_t)(ref + d), (uint32_t)(ref + s), n);
            uint32_t r1 = f ? dc_game_memmove((uint32_t)(got + d), (uint32_t)(got + s), n) : dc_game_memcpy((uint32_t)(got + d), (uint32_t)(got + s), n);
            if (r0 - (uint32_t)ref != r1 - (uint32_t)got) bad_ret++;
            if (memcmp(ref, got, W)) { if (f) bad_mov++; else bad_cpy++;
                if (bad_cpy + bad_mov <= 4) printf("INFO gmem mismatch %s d=%lu s=%lu n=%lu\n", f ? "memmove" : "memcpy", (unsigned long)d, (unsigned long)s, (unsigned long)n); }
        }
        cases++;
    }
    CHECK("game_memcpy_equiv", bad_cpy == 0 && bad_ret == 0, "%lu/%lu mismatches, ret %lu", (unsigned long)bad_cpy, (unsigned long)cases, (unsigned long)bad_ret);
    CHECK("game_memmove_equiv", bad_mov == 0, "%lu/%lu mismatches", (unsigned long)bad_mov, (unsigned long)cases);
    printf("INFO gmem cases %lu overlapping %lu\n", (unsigned long)cases, (unsigned long)ovl);
    free(ref); free(got); free(init);
}

/* ================================================================ benchmarks */
static uint8_t *bsrc, *bdst;
static pvr_ptr_t bvram;
static uint32_t bvoff;

typedef void (*bench_fn)(size_t n);
static void b_memcpy(size_t n) { memcpy(bdst, bsrc, n); }
static void b_game(size_t n) { func_0067EB10((uint32_t)bdst, (uint32_t)bsrc, n); }
static void b_movca(size_t n) { dc_memcpy_movca(bdst, bsrc, n); }
static void b_sq_ram(size_t n) { sq_cpy(bdst, bsrc, n); }
static void b_sq_tex(size_t n) { pvr_txr_load(bsrc, bvram, n); }
static void b_pio_vram(size_t n) { volatile uint32_t *d = (volatile uint32_t *)(0xA5000000u | bvoff); const uint32_t *s = (const uint32_t *)bsrc; for (size_t i = 0; i < n / 4; i++) d[i] = s[i]; }
static void b_dma_vram(size_t n) { dc_dma_wait(DC_DMA_PVR, dc_dma_pvr(bsrc, bvoff, n, DC_DMA_VRAM64, 0, NULL, NULL)); }
static dc_dma_ticket last_t;
static void b_dma_vram_submit(size_t n) { last_t = dc_dma_pvr(bsrc, bvoff, n, DC_DMA_VRAM64, 0, NULL, NULL); }
static void b_pio_aram(size_t n) { spu_memload(0x100000, bsrc, n); }
static void b_sq_aram(size_t n) { spu_memload_sq(0x100000, bsrc, n); }
static void b_dma_aram(size_t n) { dc_dma_wait(DC_DMA_AICA, dc_dma_aica(0x100000, bsrc, n, 0, NULL, NULL)); }
static void b_dma_aram_submit(size_t n) { last_t = dc_dma_aica(0x100000, bsrc, n, 0, NULL, NULL); }
static void b_wback(size_t n) { memset(bsrc, 1, n < 16384 ? n : 16384); dcache_wback_range((uintptr_t)bsrc, n); }
static void b_wback_all(size_t n) { memset(bsrc, 1, n < 16384 ? n : 16384); dcache_wback_all(); }
static void b_purge(size_t n) { memset(bsrc, 1, n < 16384 ? n : 16384); dcache_purge_range((uintptr_t)bsrc, n); }
static void b_purge_all(size_t n) { memset(bsrc, 1, n < 16384 ? n : 16384); dcache_purge_all(); }
static void b_dirty_only(size_t n) { memset(bsrc, 1, n < 16384 ? n : 16384); }
static void b_inval(size_t n) { dcache_inval_range((uintptr_t)bdst, n); }
static int al_s, al_d;
static void b_memcpy_al(size_t n) { memcpy(bdst + al_d, bsrc + al_s, n); }
static void b_game_al(size_t n) { func_0067EB10((uint32_t)(bdst + al_d), (uint32_t)(bsrc + al_s), n); }
static void b_gmem_al(size_t n) { dc_game_memcpy((uint32_t)(bdst + al_d), (uint32_t)(bsrc + al_s), n); }
static void b_gmem(size_t n) { dc_game_memcpy((uint32_t)bdst, (uint32_t)bsrc, n); }

static uint64_t bench_ns(bench_fn f, size_t n) {
    unsigned reps = (unsigned)((4u << 20) / n); if (reps < 4) reps = 4; if (reps > 2000) reps = 2000;
    f(n);   /* warm */
    uint64_t t0 = timer_ns_gettime64();
    for (unsigned r = 0; r < reps; r++) f(n);
    uint64_t t1 = timer_ns_gettime64();
    if (f == b_dma_vram_submit) dc_dma_wait(DC_DMA_PVR, last_t);
    if (f == b_dma_aram_submit) dc_dma_wait(DC_DMA_AICA, last_t);
    return (t1 - t0) / reps;
}
static void bench(const char *name, bench_fn f, size_t n) {
    if (f == b_dma_vram_submit || f == b_dma_aram_submit) {   /* CPU cost per submit: queue drained between reps */
        uint64_t tot = 0; unsigned reps = 32;
        for (unsigned r = 0; r < reps; r++) {
            uint64_t t0 = timer_ns_gettime64(); f(n); tot += timer_ns_gettime64() - t0;
            dc_dma_wait_all();
        }
        uint64_t ns = tot / reps;
        printf("BENCH %s %lu %lu %lu\n", name, (unsigned long)n, (unsigned long)ns, (unsigned long)(ns ? (uint64_t)n * 1000 / ns : 0));
        return;
    }
    uint64_t ns = bench_ns(f, n);
    printf("BENCH %s %lu %lu %lu\n", name, (unsigned long)n, (unsigned long)ns, (unsigned long)(ns ? (uint64_t)n * 1000 / ns : 0));
}

static void run_benches(void) {
    static const size_t sz[] = { 64, 256, 1024, 4096, 16384, 65536, 262144, 1 << 20 };
    bsrc = memalign(32, (1 << 20) + 64); bdst = memalign(32, (1 << 20) + 64);
    fill(bsrc, (1 << 20) + 64);
    bvram = pvr_mem_malloc(1 << 20); bvoff = (uint32_t)bvram & 0xFFFFFF;
    for (unsigned i = 0; i < sizeof sz / sizeof *sz; i++) {
        size_t n = sz[i];
        bench("memcpy_newlib", b_memcpy, n);
        bench("memcpy_game_mips2c", b_game, n);
        bench("memcpy_movca", b_movca, n);
        bench("memcpy_dc_game", b_gmem, n);
        bench("sq_to_ram", b_sq_ram, n);
        bench("sq_to_vram_txrload", b_sq_tex, n);
        bench("pio_to_vram32", b_pio_vram, n);
        bench("dma_to_vram64_wait", b_dma_vram, n);
        bench("dma_to_vram64_submit", b_dma_vram_submit, n);
        bench("pio_to_aram", b_pio_aram, n);
        bench("sq_to_aram", b_sq_aram, n);
        bench("dma_to_aram_wait", b_dma_aram, n);
        bench("dma_to_aram_submit", b_dma_aram_submit, n);
        bench("cache_dirty_only", b_dirty_only, n);
        bench("cache_wback_range", b_wback, n);
        bench("cache_wback_all", b_wback_all, n);
        bench("cache_purge_range", b_purge, n);
        bench("cache_purge_all", b_purge_all, n);
        bench("cache_inval_range", b_inval, n);
    }
    static const int als[][2] = { { 0, 0 }, { 1, 0 }, { 0, 1 }, { 2, 2 }, { 4, 0 }, { 8, 8 }, { 16, 16 } };
    for (unsigned k = 0; k < sizeof als / sizeof *als; k++) {
        char nm[48];
        al_s = als[k][0]; al_d = als[k][1];
        for (size_t n = 4096; n <= 65536; n *= 16) {
            snprintf(nm, sizeof nm, "align_newlib_s%d_d%d", al_s, al_d); bench(nm, b_memcpy_al, n);
            snprintf(nm, sizeof nm, "align_game_s%d_d%d", al_s, al_d); bench(nm, b_game_al, n);
            snprintf(nm, sizeof nm, "align_dcgame_s%d_d%d", al_s, al_d); bench(nm, b_gmem_al, n);
        }
    }
    /* TA submission: SQ (pvr_prim) vs DMA, per scene, sizes up to 512 KiB of parameter data */
    for (size_t n = 1024; n <= (512u << 10); n *= 4) {
        size_t b = ta_make(n, 0);
        uint64_t sq = 0, dm = 0;
        for (int r = 0; r < 4; r++) { sq += ta_scene_submit(b, 0); dm += ta_scene_submit(b, 1); }
        printf("BENCH ta_sq_pvr_prim %lu %lu %lu\n", (unsigned long)b, (unsigned long)(sq / 4), (unsigned long)(sq ? (uint64_t)b * 4000 / sq : 0));
        printf("BENCH ta_dma_wait %lu %lu %lu\n", (unsigned long)b, (unsigned long)(dm / 4), (unsigned long)(dm ? (uint64_t)b * 4000 / dm : 0));
    }
    pvr_wait_ready();
    printf("INFO dma stats: pvr reqs %lu chunks %lu bytes %lu | aica reqs %lu chunks %lu bytes %lu | waits %lu wait_ns %lu wback_ns %lu start_fail %lu\n",
           (unsigned long)dc_dma_stats.reqs[0], (unsigned long)dc_dma_stats.chunks[0], (unsigned long)dc_dma_stats.bytes[0],
           (unsigned long)dc_dma_stats.reqs[1], (unsigned long)dc_dma_stats.chunks[1], (unsigned long)dc_dma_stats.bytes[1],
           (unsigned long)dc_dma_stats.waits, (unsigned long)dc_dma_stats.wait_ns, (unsigned long)dc_dma_stats.wback_ns,
           (unsigned long)dc_dma_stats.start_fail);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    pvr_init_params_t p = { .opb_sizes = { PVR_BINSIZE_16, PVR_BINSIZE_0, PVR_BINSIZE_0, PVR_BINSIZE_0, PVR_BINSIZE_0 },
                            .vertex_buf_size = 1100 * 1024, .opb_overflow_count = 3 };
    pvr_init(&p);
    pvr_set_bg_color(0.1f, 0.1f, 0.3f);
    dc_dma_init();
    ta_buf = memalign(32, 600 << 10);
    printf("DMATEST START\n");
    map_test_pages();
    test_phys();
    test_pvr_vram();
    test_aica();
    test_concurrent();
    test_free_src();
    test_ta();
    test_gmem();
#ifndef NO_BENCH
    run_benches();
#endif
    ta_scene_submit(ta_make(32 * (1 + 3 * 16 * 12), 1), 1);   /* leave the TA pattern on screen for the screenshot */
    pvr_wait_ready();
    printf("DMATEST DONE %d\n", fails);
    thd_sleep(6000);   /* screenshot window (run_flycast.sh --png-every 300) */
    printf("UNLEASHED-DC: exit\n");
    for (;;) thd_sleep(100);
    return 0;
}
