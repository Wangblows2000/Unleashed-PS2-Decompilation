#include "dc_psmem.h"
#include "dc_disc.h"
#include <arch/mmu.h>
#include "../mem/dc_vmem.h"
#include "../mem/dc_cold.h"
#include <arch/arch.h>
#include <arch/stack.h>   /* THD_KERNEL_STACK_SIZE: sbrk stops this far below _arch_mem_top */
#include <arch/cache.h>
#include <malloc.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>

void *dc_psheap_mem;
uint32_t dc_psheap_mb;       /* whole 1 MiB pages */
uint32_t dc_psheap_tail;     /* extra 64 KiB pages after them */
uintptr_t dc_psheap_phys_end; /* SH-4 address just past the last heap page backing (diagnostics) */
/* Window page [0x600000,0x700000) holds the original MIPS .text (ends 0x6FF1E0, never executed or read on DC: code is
 * AOT-translated) plus 3.5 KiB of data at [0x6FF200,0x700000). Only that 4 KiB is mapped (own backing); the 1 MiB
 * of RAM behind the page becomes heap page 0 at PS2 0xA00000. A stray access to the text range is a TLB miss
 * (identifiable fault), never silent corruption. */
#define TEXT_PAGE_DATA 0x006FF000u
/* The 4 KiB page is mapped at VA colour 3 (VA bits 13:12) but text_page_data is only 4 KiB aligned, so its P1 alias
 * may index other operand-cache lines (SH-4 OC: 16 KiB direct mapped, virtual index, physical tag). Lines dirtied by the
 * P1 copy would stay there unseen by the P0 views and be written back later over the game's own stores: the copy is
 * purged right after it (dc_ps2k_sys.c), no P1 access follows. */
void dc_dcache_purge_range(uintptr_t start, size_t count);
static uint8_t text_page_data[0x1000] __attribute__((aligned(0x1000)));
uint32_t dc_psheap_end(void) { return DC_PSMEM_HI + dc_psheap_mb * (1u << 20) + dc_psheap_tail * (1u << 16); }
/* KOS fs_iso9660 (INIT_CDROM, part of INIT_DEFAULT) allocates its 64 KiB block cache at init, before the ANON pool is
 * sized, and nothing in the port opens /cd: dc_disc reads the GD-ROM with cdrom_read_sectors_ex (cdrom_init stays).
 * These no-ops take the place of fs_iso9660.o, whose only references are KOS init's (docs/MEMORY_FIT.md section 21):
 * 64 KiB more for the pool (1 frame) and ~4 KiB less .text. */
void fs_iso9660_init(void) { }
void fs_iso9660_shutdown(void) { }
/* fs_vmu (/vmu) likewise: the memory card emulation reads and writes blocks itself (src/vmu/vmu_fs.c on vmu_block_read /
 * write). It was the only user of vmufs_write, whose time stamps link newlib's localtime, tzset and siscanf (10 KB of .text) */
int fs_vmu_init(void) { return 0; }
int fs_vmu_shutdown(void) { return 0; }

/* KOS heap left for platform code after the PS2 heap is carved out. Measured (WD line, 2026-12-07): ~300 KiB of
 * non-window KOS heap in use at the first game frames; 1 MiB keeps headroom for thread stacks / file buffers. */
#define PSHEAP_RESERVE (1024u << 10)
#define PS2_HEAP_END 0x01F30000u   /* original EndOfHeap: 32 MiB EE RAM minus the 0xD0000 main stack (crt0) */
/* [PS2_HEAP_END, 0x02000000): the CSD UI data arena (src/mem/dc_csdarena.c, DIRECT onto a pool carve) */
#define UTLB_STATIC_MAX 60  /* SH-4 UTLB has 64 entries, KOS wires 2, dc_sqmmu.c 1 or 2; mmu_page_map_static does not bound-check */

#if !defined(DC_WATCH_ADDR) && !defined(DC_PSMEM_PHYS)
/* Demand-backed PS2 memory (default; docs/MEMORY_FIT.md sections 11.5 and 14). PS2 virtual layout, in the EE views
 * 0, 0x20000000 (uncached) and 0x30000000 (uncached accelerated):
 *   [0x6FF000,0x700000)  4 KiB text_page_data (DIRECT); the MIPS text below it faults
 *   [0x700000,EndOfHeap) dc_vmem ANON: the window data (image .rodata/.data 0x700000-0x872C00, bss, overlay regions)
 *                        and the whole original malloc heap at its PS2 size. Physical frames only for touched pages,
 *                        zero-filled on first touch, never released (the original code reads stale heap data after
 *                        a config switch, section 11.1). The window page [0x700000,0x800000) was one DIRECT 1 MiB
 *                        block until i12: 16 frames held whether its pages were used or not (docs/MEMORY_FIT.md
 *                        section 21); as ANON pages its cold rodata/data goes to zram like the image above it.
 * The game's sbrk always gets the full PS2 block (EndOfHeap 0x01F30000), so every heap keeps its PS2 base and size in
 * every config on any RAM size. The pool is the KOS heap left after PSHEAP_RESERVE_ANON; grain 1 MiB when it covers
 * the whole region in 1 MiB groups (RAM32: same UTLB reach as the old DIRECT block), else 64 KiB.
 * DC_PSMEM_PHYS=1 builds the previous layout (window + heap as one physical block). */
#define ANON_LO 0x00700000u
/* KOS heap left for growth after psmem init: the cold frames (DC_COLD_FRAMES x 64 KiB, dc_cold_init), the EE and KOS
 * thread stacks, IOP/SNDFI, ADXF. Measured (b34 + heap release + 8 KiB EE stack floor, release profile, 16 MiB;
 * docs/MEMORY_FIT.md section 16.5): with 896 KiB the KOS free low is 220 KiB through SELECT FILE; stage loads take
 * about 130 KiB more than the title (RAM32 stage 0x18). The overlay images are carved from the pool, not from here.
 * The SNDFI IOP work block (AllocSysMemory 200 KiB) was budgeted here too; it is a demand-backed ANON region now
 * (src/aica/iop_env.c), so both profiles are 200 KiB smaller and the KOS free low-water stays where it was
 * (dc_psmem_kos_sample prints it). i14: three platform thread stacks cut from the KOS default 32 KiB (cold-rate 12,
 * pad 12, mcserv 16 KiB; dc_thd_create, canary-guarded) leave 56 KiB more of the reserve unused, so both profiles are
 * 56 KiB smaller again (docs/MEMORY_FIT.md section 21). i21: an allocation that finds the KOS heap full is served from
 * a spill arena carved out of the ANON pool (src/mem/dc_kosspill.c, "kosspill:" line), so the reserve no longer has to
 * cover the run's worst low point (stage loads, about 90 KiB above empty): both profiles are 256 KiB smaller, the pool
 * 4 frames larger, and a shortfall borrows pool frames only while it lasts. i23: five more stacks cut from the g57
 * stk: census (intc 32 -> 8, iop x3 16 -> 8, adxf and aica-adxt 16 -> 8, pad 12 -> 8 KiB: 68 KiB), both profiles
 * 64 KiB smaller. i15: EE thread stacks 2 x the PS2 size (8 KiB floor; g57 stk: high water <= 1748 B on tids 17-21):
 * tid 20 32 -> 16 KiB, tids 18/19 16 -> 8 KiB, both profiles 32 KiB smaller. i24: g62 (reserve 320) printed 4.6 k /
 * 14 k "Out of memory. Requested sbrk_base" lines in DR / night: the heap reached its top at boot (EE thread starts,
 * "arena free 1 KiB") and every later allocation that did not fit a free fragment spilled (~100/s at night). Two
 * errors: the free count included the 64 KiB kernel stack below _arch_mem_top that sbrk never hands out
 * (dc_psmem_kos_free now excludes it: the real reserve was 256, then 224 KiB), and the demand after psmem init is
 * ~450 KiB (g57: 551 KiB usable peak at 640, minus the i23 / i15 stack cuts). 512 KiB then.
 * hw-pin (2026-12-24): the pool takes whole 64 KiB frames, so the low-water is reserve - demand + (free before mod 64): any
 * change of the image size moved it by up to 63 KiB, and c18q (remainder 0) was left with 18 KiB in story_pause, a demand of
 * 494. Release 560 KiB: 66 KiB at worst; what the image loses or gains goes to or from the pool (Makefile END_LIMIT keeps its
 * 11,456 KiB). dev 1152; kosspill still covers peaks. -D overrides it for budget experiments. */
#ifndef PSHEAP_RESERVE_ANON
#ifdef DC_RELEASE
#define PSHEAP_RESERVE_ANON (560u << 10)
#else   /* dev profile: showcase, self-tests, profiler and diagnostics take KOS heap too. 896 KiB starved the IOP sound
         * buffer (192 KiB SDR VoiceTrans staging, "is not IOP memory"), so stage loads waited forever (b37-b38). */
#define PSHEAP_RESERVE_ANON (1152u << 10)
#endif
#endif
/* KOS heap free (arena free + untouched top) low-water after psmem init: what PSHEAP_RESERVE_ANON has to cover.
 * Sampled every 100 ms by the iop-timer thread and right after the large transient KOS allocations (DCZ1 read
 * buffers); a new low at least 8 KiB below the last one printed is printed, so a run's serial ends with its low-water
 * ("psmem: KOS low-water"). Thread context only (mallinfo takes the malloc lock). */
static uint32_t kos_low = 0xFFFFFFFFu, kos_low_said = 0xFFFFFFFFu;
/* Usable KOS heap free: malloc free bytes + the sbrk room. KOS mm_sbrk stops THD_KERNEL_STACK_SIZE (64 KiB, the main
 * thread's stack) below _arch_mem_top; before i24 that 64 KiB was counted as free here and in the pool sizing, so every
 * reserve was 64 KiB smaller than its number and every low-water 64 KiB too optimistic. */
uint32_t dc_psmem_kos_free(void) {
    struct mallinfo mi = mallinfo();
    uintptr_t brk = (uintptr_t)sbrk(0) | 0x80000000u, lim = (uintptr_t)_arch_mem_top - THD_KERNEL_STACK_SIZE;
    return (uint32_t)(lim > brk ? lim - brk : 0) + (uint32_t)mi.fordblks;
}
uint32_t dc_psmem_kos_sample(const char *where) {
    if (!dc_psheap_mem) return 0;
    uint32_t kf = dc_psmem_kos_free();
    if (kf < kos_low) {
        kos_low = kf;
        if (kf + (8u << 10) <= kos_low_said) {
            kos_low_said = kf;
            printf("psmem: KOS low-water %lu KiB free (reserve %lu KiB, at %s)\n", (unsigned long)(kf >> 10),
                   (unsigned long)(PSHEAP_RESERVE_ANON >> 10), where);
        }
    }
    return kf;
}
/* The overlay loader's SH-4 images come out of the pool too (dc_vm_anon_carve, src/platform/dc_overlay.c), not out of
 * the reserve: the largest pair resident at once is ENM_NIGH 1,401,632 B + MORAY 283,232 B (tools/overlays.py image)
 * = 27 frames of 64 KiB. Grain 1 MiB is picked only when the pool covers the whole range AND that room. */
#define PSMEM_OVL_ROOM (2u << 20)
volatile uint32_t dc_psmem_anon_grain = 0xFF;   /* 0xFF = pick; 16 / 20 force 64 KiB / 1 MiB (.data: tests patch the ELF) */
/* grain 64 KiB only: 4 KiB pages (dc_vm_add_anon4k) for 1 = the window bss [0x870000,0x8D0000) (sparse, section 14
 * item 8); 2 = the whole ANON range (measurement: the 4 KiB lower bound of touched memory and its UTLB miss cost) */
volatile uint32_t dc_psmem_anon_4k __attribute__((section(".data"))) = 0;   /* .data: tests patch the ELF */
static int psmem_anon(const dc_disc_file *f) {
    const uint32_t mb = 1u << 20, win = DC_PSMEM_HI - DC_PSMEM_LO, need = PS2_HEAP_END - ANON_LO;
    const uint32_t need_g = (need + mb - 1) & ~(mb - 1);
    static const uint32_t views[3] = { 0, 0x20000000u, 0x30000000u };
    uint8_t *pool = NULL, *img;
    uint32_t bytes, v, lo4 = 0, hi4 = 0, seg[3][2], sva[3], n4;
    int grain, id[3], nid = 0, k;
    {   /* COLD=1: the dc_cold frame pool is taken first (src/mem/dc_cold.c) */
        extern int dc_cold_prealloc(unsigned nframes) __attribute__((weak));
        if (dc_cold_prealloc && dc_cold_prealloc(DC_COLD_FRAMES) != 0) printf("psmem: no memory for the dc_cold frame pool\n");
    }
    uint32_t freeb = dc_psmem_kos_free();
    uint32_t avail = freeb > PSHEAP_RESERVE_ANON ? freeb - PSHEAP_RESERVE_ANON : 0;
    grain = dc_psmem_anon_grain == 16 ? DC_VM_64K : dc_psmem_anon_grain == 20 ? DC_VM_1M
          : avail >= need_g + PSMEM_OVL_ROOM ? DC_VM_1M : DC_VM_64K;   /* memalign slack: the loop below drops groups that do not fit */
    if (grain == DC_VM_1M)
        for (bytes = need_g + PSMEM_OVL_ROOM; bytes >= win + mb && !(pool = memalign(mb, bytes)); bytes -= mb) ;
    else
        for (bytes = avail < need + PSMEM_OVL_ROOM ? avail & ~0xFFFFu : need + PSMEM_OVL_ROOM; bytes >= win + 0x10000u && !(pool = memalign(0x10000u, bytes)); bytes -= 0x10000u) ;
    if (!pool) { printf("psmem: no memory for the ANON pool (%u KiB available)\n", (unsigned)(avail >> 10)); return -1; }
    dc_psheap_mem = pool; dc_psheap_phys_end = (uintptr_t)pool + bytes;
    dc_psheap_mb = (PS2_HEAP_END - DC_PSMEM_HI) >> 20; dc_psheap_tail = ((PS2_HEAP_END - DC_PSMEM_HI) & (mb - 1)) >> 16;
    /* the image is inflated into the END of the pool: frames are handed out from the start, and zero-filled then */
    img = pool + bytes - win;
    long got = dc_disc_read_file_z(f, img, win);
    if (got < 0) { printf("psmem: read failed\n"); return -1; }
    mmu_init_basic();
    if (grain == DC_VM_64K && dc_psmem_anon_4k == 1) { lo4 = 0x00870000u; hi4 = 0x008D0000u; }
    if (grain == DC_VM_64K && dc_psmem_anon_4k == 2) { lo4 = ANON_LO; hi4 = PS2_HEAP_END; }
    seg[0][0] = ANON_LO; seg[0][1] = lo4 ? lo4 : PS2_HEAP_END;   /* 64 KiB | 4 KiB | 64 KiB, empty ones skipped */
    seg[1][0] = lo4; seg[1][1] = hi4; seg[2][0] = hi4 ? hi4 : PS2_HEAP_END; seg[2][1] = PS2_HEAP_END;
    if (dc_vm_init(NULL, 0) != 0 || dc_vm_anon_pool(pool, bytes, grain) != 0) { printf("psmem: ANON pool setup failed\n"); return -1; }
    for (k = 0; k < 3; k++) {
        if (seg[k][1] <= seg[k][0]) continue;
        sva[nid] = seg[k][0];
        if ((id[nid++] = k == 1 ? dc_vm_add_anon4k(seg[k][0], seg[k][1] - seg[k][0]) : dc_vm_add_anon(seg[k][0], seg[k][1] - seg[k][0])) < 0) {
            printf("psmem: ANON region setup failed\n"); return -1;
        }
    }
    n4 = hi4 - lo4;
    memcpy(text_page_data, img + (TEXT_PAGE_DATA - DC_PSMEM_LO), sizeof text_page_data);
    dc_dcache_purge_range((uintptr_t)text_page_data, sizeof text_page_data);   /* P1 copy: cache synonym of the P0 view, below */
    {   /* image data from ANON_LO (window page included): back exactly the pages that hold non-zero bytes (per 4 KiB) */
        uint32_t a, nimg = 0, end = DC_PSMEM_LO + (uint32_t)got;
        for (a = ANON_LO; a < end; a += 0x1000u) {
            const uint32_t *s = (const uint32_t *)(img + (a - DC_PSMEM_LO)), n = end - a < 0x1000u ? end - a : 0x1000u;
            uint32_t w, run;
            for (w = 0; w < n / 4 && !s[w]; w++) ;
            if (w == n / 4) continue;
            uint8_t *d = (uint8_t *)(uintptr_t)(dc_vm_phys(a, &run) | 0x80000000u);
            memcpy(d, s, n);
            dcache_wback_range((uintptr_t)d, n);   /* cache-ok: n <= 4 KiB */
            nimg++;
        }
        for (v = 0; v < 3; v++) {
            int bad = dc_vm_add_direct(views[v] | TEXT_PAGE_DATA, (uintptr_t)text_page_data & 0x1FFFFFFFu, 0x1000, DC_VM_4K, DC_VM_RW, 1) != 0;
            for (k = 0; v && k < nid; k++) bad |= dc_vm_add_alias(views[v] | sva[k], id[k]) < 0;
            if (bad) { printf("psmem: TLB region setup failed\n"); return -1; }
        }
        printf("psmem: ANON [%#x,%#x) %u KiB virtual, pool %u KiB (grain %u KiB, 4 KiB pages [%#x,%#x) %u KiB, image %u KiB),"
               " text page DIRECT; free before %u KiB, reserve %u KiB\n", (unsigned)ANON_LO, (unsigned)PS2_HEAP_END,
               (unsigned)(need >> 10), (unsigned)(bytes >> 10), grain == DC_VM_1M ? 1024u : 64u, (unsigned)lo4, (unsigned)hi4,
               (unsigned)(n4 >> 10), (unsigned)(nimg * 4), (unsigned)(freeb >> 10), (unsigned)(PSHEAP_RESERVE_ANON >> 10));
    }
    /* the DIRECT parts (tools/input addressing); ANON pages: "vmem: anon table" lines (dc_vmem.c) */
    printf("psmem: mapped %u KiB at %#x (phys %p)\n", 4u, (unsigned)TEXT_PAGE_DATA, (void *)text_page_data);
    return 0;
}
#endif

int dc_psmem_init(const char *disc_path) {
    const uint32_t size = DC_PSMEM_HI - DC_PSMEM_LO, mb = 1u << 20;
    dc_disc_file f;
    uint8_t *mem;
    uint32_t i;
    if (dc_disc_open(disc_path, &f) != 0 || f.size > size) {
        printf("psmem: %s missing or too large\n", disc_path);
        return -1;
    }
    /* One 1 MiB-aligned block: data window, then the original malloc heap (n x 1 MiB + t x 64 KiB pages).
     * A single allocation pays the 1 MiB alignment slack once. The game's own sbrk (0x658960) grows the pointer
     * at 0x77BF64 from _end (0x9A6980) up to EndOfHeap(); heap pointers stay original PS2 addresses. */
#if !defined(DC_WATCH_ADDR) && !defined(DC_PSMEM_PHYS)
    if (psmem_anon(&f) != 0) return -1;
    mem = dc_psheap_mem; (void)mb;   /* final line: the ANON pool */
    {   /* EE scratchpad RAM (16 KiB at 0x70000000, CPU- and DMA-addressable): game packet code may build in it */
        static uint8_t spr[0x4000] __attribute__((aligned(0x4000)));
        if (dc_vm_add_direct(0x70000000u, (uintptr_t)spr & 0x1FFFFFFFu, 0x4000, DC_VM_4K, DC_VM_RW, 1) != 0) {
            printf("psmem: scratchpad map failed\n"); return -1;
        }
    }
#else
    {
#ifndef DC_WATCH_ADDR
        {   /* COLD=1: the dc_cold frame pool is taken first, the PS2 heap gets what is left (src/mem/dc_cold.c) */
            extern int dc_cold_prealloc(unsigned nframes) __attribute__((weak));
            if (dc_cold_prealloc && dc_cold_prealloc(DC_COLD_FRAMES) != 0) printf("psmem: no memory for the dc_cold frame pool\n");
        }
#endif
        struct mallinfo mi = mallinfo();
        uintptr_t brk = (uintptr_t)sbrk(0);
        uint32_t freeb = (uint32_t)(_arch_mem_top - (brk | 0x80000000u)) + (uint32_t)mi.fordblks;   /* 16 or 32 MiB (KOS detects) */
        uint32_t avail = freeb > PSHEAP_RESERVE + size ? freeb - PSHEAP_RESERVE - size : 0;
#ifndef DC_WATCH_ADDR
        /* dc_vmem DIRECT regions wire no UTLB entries: the heap is bounded by RAM and by the ORIGINAL EndOfHeap.
         * crt0 (0x000D0198) calls SetupThread(gp, stack -1, size 0xD0000) and SetupHeap(_end, -1): the EE kernel puts
         * the main stack at the top of the 32 MiB RAM and ends the heap below it, at 0x02000000 - 0xD0000. */
#define PSHEAP_TMAX(n) 15u
        if (avail > PS2_HEAP_END - DC_PSMEM_HI - mb) avail = PS2_HEAP_END - DC_PSMEM_HI - mb;   /* - mb: reclaimed page */
        uint32_t n = avail / mb, t, tmax;
#else
        /* per view: 3 window 1 MiB pages + 1 4 KiB page (= size / mb) + n + 1 heap pages (+1 = reclaimed text page) */
#define PSHEAP_TMAX(n) ((UTLB_STATIC_MAX - 4 - 3 * (size / mb + (n) + 1)) / 3)
        uint32_t n = avail / mb, t, tmax;
        /* UTLB bound: 3 views x (window pages + n + 1 heap pages) + 4 scratchpad pages <= UTLB_STATIC_MAX */
        if (n > (UTLB_STATIC_MAX - 4) / 3 - size / mb - 1) n = (UTLB_STATIC_MAX - 4) / 3 - size / mb - 1;
#endif
        tmax = PSHEAP_TMAX(n);
        t = (avail - n * mb) >> 16;
        if (t > tmax) t = tmax;
        for (;;) {
            if ((mem = memalign(mb, size + n * mb + (t << 16)))) break;
            if (t) t--; else if (n) { n--; t = PSHEAP_TMAX(n); if (t > 15) t = 15; } else break;
        }
        if (!mem) { printf("psmem: no memory for %u bytes\n", (unsigned)size); return -1; }
        dc_psheap_mem = mem + size; dc_psheap_mb = n + 1; dc_psheap_tail = t;
        dc_psheap_phys_end = (uintptr_t)mem + size + n * mb + (t << 16);
        printf("psmem: heap %u MiB (1 reclaimed from the text page) + %u x 64 KiB at PS2 %#x (free before %u KiB, reserve %u KiB)\n", (unsigned)(n + 1), (unsigned)t,
               (unsigned)DC_PSMEM_HI, (unsigned)(freeb >> 10), (unsigned)(PSHEAP_RESERVE >> 10));
    }
    {   /* DCZ1 (tools/make_psdata.py) is inflated while it is read; a stored image reads as before */
        long got = dc_disc_read_file_z(&f, mem, size);
        if (got < 0) { printf("psmem: read failed\n"); return -1; }
        memset(mem + got, 0, size - (uint32_t)got);
    }
    memcpy(text_page_data, mem + (TEXT_PAGE_DATA - DC_PSMEM_LO), sizeof text_page_data);
    dc_dcache_purge_range((uintptr_t)text_page_data, sizeof text_page_data);   /* P1 copy: cache synonym of the P0 view, below */
    memset(mem, 0, mb);   /* now heap page 0 */
    mmu_init_basic();
#ifndef DC_WATCH_ADDR   /* dynamic UTLB (dc_vmem) */
    /* Window + heap at the original addresses, plus the EE uncached (0x20000000|a) and uncached-accelerated
     * (0x30000000|a) views of the same pages: game code ORs those into pointers for DMA-coherent writes.
     * SH-4 operand cache index bits lie inside the 1 MiB page offset, so the aliases stay coherent.
     * dc_vmem DIRECT regions (src/mem/dc_vmem.c): the UTLB is refilled on demand instead of wiring ~58 static
     * entries, so the heap size is no longer bounded by the UTLB and dc_cold has replaceable entries. */
    {
        static const uint32_t views[3] = { 0, 0x20000000u, 0x30000000u };
        uint32_t v;
        if (dc_vm_init(NULL, 0) != 0) goto fail;   /* DIRECT regions only; dc_cold_init adds the frame pool */
        for (v = 0; v < 3; v++) {
            if (dc_vm_add_direct(views[v] | (DC_PSMEM_LO + mb), ((uintptr_t)mem + mb) & 0x1FFFFFFFu, size - mb, DC_VM_1M, DC_VM_RW, 1) != 0)
                goto fail;   /* window pages 1..3 (page 0 = text, reclaimed) */
            if (dc_vm_add_direct(views[v] | TEXT_PAGE_DATA, (uintptr_t)text_page_data & 0x1FFFFFFFu, 0x1000, DC_VM_4K, DC_VM_RW, 1) != 0)
                goto fail;
            if (dc_vm_add_direct(views[v] | DC_PSMEM_HI, (uintptr_t)mem & 0x1FFFFFFFu, mb, DC_VM_1M, DC_VM_RW, 1) != 0)
                goto fail;   /* heap page 0 = reclaimed text-page RAM */
            if (dc_psheap_mb > 1 && dc_vm_add_direct(views[v] | (DC_PSMEM_HI + mb), (uintptr_t)dc_psheap_mem & 0x1FFFFFFFu,
                                                     (dc_psheap_mb - 1) * mb, DC_VM_1M, DC_VM_RW, 1) != 0)
                goto fail;
            if (dc_psheap_tail && dc_vm_add_direct(views[v] | (DC_PSMEM_HI + dc_psheap_mb * mb),
                                                   ((uintptr_t)dc_psheap_mem + (dc_psheap_mb - 1) * mb) & 0x1FFFFFFFu,
                                                   dc_psheap_tail << 16, DC_VM_64K, DC_VM_RW, 1) != 0)
                goto fail;
        }
        if (0) { fail: printf("psmem: TLB region setup failed\n"); return -1; }
    }
    {   /* EE scratchpad RAM (16 KiB at 0x70000000, CPU- and DMA-addressable): game packet code may build in it */
        static uint8_t spr[0x4000] __attribute__((aligned(0x4000)));
        if (dc_vm_add_direct(0x70000000u, (uintptr_t)spr & 0x1FFFFFFFu, 0x4000, DC_VM_4K, DC_VM_RW, 1) != 0) {
            printf("psmem: scratchpad map failed\n"); return -1;
        }
    }
#else   /* dev write watch needs the per-page static map below */
    /* Window + heap at the original addresses, plus the EE uncached (0x20000000|a) and uncached-accelerated
     * (0x30000000|a) views of the same pages: game code ORs those into pointers for DMA-coherent writes.
     * SH-4 operand cache index bits lie inside the 1 MiB page offset, so the aliases stay coherent. */
    {
        static const uint32_t views[3] = { 0, 0x20000000u, 0x30000000u };
        uint32_t v;
        for (v = 0; v < 3; v++) {
            for (i = 1; i < size / mb; i++)   /* window pages 1..3 (page 0 = text, reclaimed) */
                if (mmu_page_map_static(views[v] | (DC_PSMEM_LO + i * mb), ((uintptr_t)mem + i * mb) & 0x1FFFFFFFu, PAGE_SIZE_1M, MMU_ALL_RDWR, true) != 0)
                    goto fail;
            if (mmu_page_map_static(views[v] | TEXT_PAGE_DATA, (uintptr_t)text_page_data & 0x1FFFFFFFu, PAGE_SIZE_4K, MMU_ALL_RDWR, true) != 0)
                goto fail;
            for (i = 0; i < dc_psheap_mb; i++) {   /* heap page 0 = reclaimed text-page RAM, then the allocated pages */
                uintptr_t base = i == 0 ? (uintptr_t)mem : (uintptr_t)dc_psheap_mem + (i - 1) * mb;
                page_prot_t prot = MMU_ALL_RDWR;
#ifdef DC_WATCH_ADDR   /* dev write watch (dc_mips_rt.c wp_ls): view-0 page of the watched word read-only */
                { extern uint32_t dc_wp_lo, dc_wp_hi, dc_wp_phys;
                  if (v == 0 && (uint32_t)DC_WATCH_ADDR - (DC_PSMEM_HI + i * mb) < mb) {
                      prot = MMU_KERNEL_RDONLY; dc_wp_lo = DC_PSMEM_HI + i * mb; dc_wp_hi = dc_wp_lo + mb; dc_wp_phys = base & 0x1FFFFFFFu;
                      printf("psmem: write watch page %#lx read-only\n", (unsigned long)dc_wp_lo); } }
#endif
                if (mmu_page_map_static(views[v] | (DC_PSMEM_HI + i * mb), base & 0x1FFFFFFFu, PAGE_SIZE_1M, prot, true) != 0)
                    goto fail;
            }
            for (i = 0; i < dc_psheap_tail; i++) {
                uintptr_t base = (uintptr_t)dc_psheap_mem + (dc_psheap_mb - 1) * mb + (i << 16);
                if (mmu_page_map_static(views[v] | (DC_PSMEM_HI + dc_psheap_mb * mb + (i << 16)), base & 0x1FFFFFFFu, PAGE_SIZE_64K, MMU_ALL_RDWR, true) != 0)
                    goto fail;
            }
        }
        if (0) { fail: printf("psmem: static TLB map failed\n"); return -1; }
    }
    {   /* EE scratchpad RAM (16 KiB at 0x70000000, CPU- and DMA-addressable): game packet code may build in it */
        static uint8_t spr[0x4000] __attribute__((aligned(0x4000)));
        for (i = 0; i < 4; i++)
            if (mmu_page_map_static(0x70000000u + i * 0x1000u, ((uintptr_t)spr & 0x1FFFFFFFu) + i * 0x1000u, PAGE_SIZE_4K, MMU_ALL_RDWR, true) != 0) {
                printf("psmem: scratchpad map failed\n"); return -1;
            }
    }
#endif
#endif
    /* PS2 code pointers in the data (vtables etc., gamelink's fnptr.c list) already hold the SH-4 function addresses:
     * tools/make_psdata.py patches PSDATA.BIN at build time from the linked ELF (non-loaded section .fnptr_build), so
     * the 167 KB table and its boot loop are gone. */
    (void)i;
#if defined(DC_WATCH_ADDR) || defined(DC_PSMEM_PHYS)   /* ANON: psmem_anon printed the DIRECT parts */
    printf("psmem: mapped %u KiB at %#x (phys %p)\n", (unsigned)(size >> 10), (unsigned)DC_PSMEM_LO, mem);
#else
    (void)mem; (void)size;
#endif
    return 0;
}
