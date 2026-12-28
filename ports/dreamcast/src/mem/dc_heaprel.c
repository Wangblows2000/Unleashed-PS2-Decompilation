/* Game heap -> ANON frames back to the pool (docs/MEMORY_FIT.md section 16.4 item 1; stock 16 MiB).
 *
 * ANON (src/mem/dc_vmem.c) backs a PS2 page on its first touch. Without this file a frame is never given back, so
 * the frames in use are the union of every page the game ever wrote. This file gives back the frames of 64 KiB
 * pages that the game's own allocator (docs/MEMORY_HEAPS.md section 2) holds as free and that no allocated block
 * covers. It never decides liveness itself: a page is kept while any block the allocator reports as allocated
 * touches it, including blocks of an old layout that the original code may still free after a switch.
 *
 * 1. Mode switch: func_000D61D0(cfg) re-lays heaps 2..11 out as empty (src/platform/dc_heapcfg.c calls
 *    dc_heaprel_switch first). Before that, the old layout is scanned:
 *    - every allocated block of heaps 2..11 (physical chain from the first block, header +0x10 = (size << 1) | used)
 *      becomes a "stale" entry: its own range plus the headers the original free would touch (next block, previous
 *      block, and the one after a free next block: func_000D57A0 / D56E0 coalescing through D5860 / D5900);
 *    - every allocated item of the TEMP_SMALL pool (heap 10 tail, 0x40-byte items; free ones are on the list at
 *      desc + 0x20, linked at +0x34) is marked in a stale-pool bitmap.
 *    Section 11.1: these objects can outlive the switch and the original code frees them afterwards, so their pages
 *    keep their contents until that free. Then every page of [heap 2 base, block end) that no stale entry, stale
 *    pool item or kept entry from an earlier switch touches is given back.
 * 2. Free: func_000D57A0 (heaps 0-9, 11), func_000D56E0 (heap 10 blocks), func_000D5680 (heap 10 pool) are wrapped.
 *    - The free of a stale block or pool item drops its entry (its pages are released at the next switch, when the
 *      layout that now covers them says they are free).
 *    - The free of a current block runs the original free first; then the 64 KiB pages wholly inside the payload of
 *      the merged free block (the block, joined with free neighbours) that no stale entry touches go back. Only a
 *      block inside its descriptor's current region qualifies.
 * 3. A heap is emptied: the game's mode change (func_000D8640) empties heaps 2..11 with one call each, before the new
 *    mode lays them out; dc_heapshadow.c calls dc_heaprel_empty first. An object there is dead for the allocator, so 1.
 *    gives its pages back. The file loader (func_000D4810) outlives the mode, and the game's cancel (func_000D4F80) does
 *    nothing between a request's open and its read (states 2, 3): the file object of such a request then lies in a page
 *    that reads as zero. The open never ends, the loader closes it after 151 polls and frees a block without an owner
 *    (fault in func_000D57A0). The PS2 kept the old bytes and finished the read. So the file is finished first here.
 * Any inconsistency in a scan (chain break, size out of range) or an allocation failure turns the release off for
 * good and logs "heaprel: off". dc_heaprel_on (.data) = 0 turns it off from the start (tests patch the ELF). */
#include <stdint.h>
#include <malloc.h>
#include <unistd.h>
#ifdef _arch_dreamcast
#include <arch/arch.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "dc_vmem.h"

#define DESC     0x00877280u   /* 12 x 0x30 heap descriptors */
#define BLK_BASE 0x00872C7Cu   /* gp-0x52F4: heap block base */
#define BLK_SIZE 0x00872C80u   /* gp-0x52F0 */
#define A_LO     0x00800000u   /* ANON range (src/platform/dc_psmem.c) */
#define A_HI     0x01F30000u
#define NPG      ((A_HI - A_LO) >> 16)
#define RD(a)    (*(volatile uint32_t *)(uintptr_t)(a))

volatile uint32_t dc_heaprel_on __attribute__((section(".data"))) = 1;
static uint16_t pc[NPG];   /* per 64 KiB page: stale entries / stale pool items touching it */

typedef struct { uint32_t lo, hi, x0, x1; } ent_t;   /* stale block [lo, hi) + header addresses x0, x1 (0 = none) */
static ent_t *st;
static uint32_t nst, cst;
typedef struct { uint32_t a, n, *bits; } spool_t;    /* stale pool: items a + 0x40 k, k < n; bit = allocated */
#define NSP 4
static spool_t sp[NSP];
static int nsp;

static struct { uint32_t switches, sw_pages, fr_pages, frees, st_frees, sp_frees, skipped; } hs;

/* Heap t (descriptor) is about to be emptied: the file being read is finished first when its file object or its buffer
 * lies in that heap. Only the loader's first request can be open; the others hold nothing but their name. */
#define FILEIO   0x00872C6Cu   /* the loader: +0x20 first request; request: +0 state, +0x10 buffer, +0xA4 file object */
extern void func_000D4810(uint32_t loader);
void dc_heaprel_empty(uint32_t t) {
    uint32_t m = RD(FILEIO), lo = RD(t), n = RD(t + 4), r, k = 0;
    if (!m || !n) return;
    while ((r = RD(m + 0x20)) && RD(r) - 2u <= 2u && (RD(r + 0xA4) - lo < n || RD(r + 0x10) - lo < n)) {
        if (!k++) printf("heaprel: heap %u emptied with a file open (state %u): finished first\n", (unsigned)((t - DESC) / 0x30), (unsigned)RD(r));
        func_000D4810(m);          /* 2 open, 3 start, 4 wait (its status poll lets the reader run), then closed */
    }
}

static void off(const char *why) {
    if (!dc_heaprel_on) return;
    dc_heaprel_on = 0;
    printf("heaprel: off (%s)\n", why);
}
static void pin(uint32_t lo, uint32_t hi, int d) {   /* pages overlapping [lo, hi) */
    if (lo < A_LO) lo = A_LO;
    if (hi > A_HI) hi = A_HI;
    if (hi <= lo) return;
    for (uint32_t p = (lo - A_LO) >> 16; p <= (hi - 1 - A_LO) >> 16; p++) pc[p] += d;
}
static void ent_pin(const ent_t *e, int d) {
    pin(e->lo, e->hi, d);
    if (e->x0) pin(e->x0, e->x0 + 0x40, d);
    if (e->x1) pin(e->x1, e->x1 + 0x40, d);
}
static uint32_t release(uint32_t lo, uint32_t hi) {   /* whole pages of [lo, hi) that nothing pins */
    uint32_t n = 0;
    lo = (lo + 0xFFFFu) & ~0xFFFFu; hi &= ~0xFFFFu;
    if (lo < A_LO) lo = A_LO;
    if (hi > A_HI) hi = A_HI;
    for (uint32_t a = lo; a < hi; a += 0x10000u) {
        if (pc[(a - A_LO) >> 16]) continue;
        uint32_t b = a + 0x10000u;
        while (b < hi && !pc[(b - A_LO) >> 16]) b += 0x10000u;
        n += (uint32_t)dc_vm_anon_release(a, b - a);
        a = b - 0x10000u;
    }
    return n;
}
static int ent_add(uint32_t lo, uint32_t hi, uint32_t x0, uint32_t x1) {
    if (nst == cst) {
        uint32_t c = cst ? cst * 2 : 256;
        ent_t *t = realloc(st, c * sizeof *t);
        if (!t) return -1;
        st = t; cst = c;
    }
    st[nst] = (ent_t){lo, hi, x0, x1};
    ent_pin(&st[nst], 1);
    nst++;
    return 0;
}
static int ent_cmp(const void *a, const void *b) {
    uint32_t x = ((const ent_t *)a)->lo, y = ((const ent_t *)b)->lo;
    return x < y ? -1 : x > y;
}
static int ent_find(uint32_t lo) {   /* index of the entry starting at lo, -1 if none (st sorted by lo) */
    uint32_t l = 0, h = nst;
    while (l < h) { uint32_t m = (l + h) / 2; if (st[m].lo < lo) l = m + 1; else h = m; }
    return l < nst && st[l].lo == lo ? (int)l : -1;
}

/* Allocated blocks of heap i (current descriptor = the layout being left) -> stale entries. */
static int scan_blocks(int i, uint32_t *nb, uint32_t *bytes) {
    uint32_t d = DESC + i * 0x30u, base = RD(d), size = RD(d + 4), rem = RD(d + 8);
    uint32_t h = i == 10 ? 0x20u : 0x40u, first = (base + h - 1) & ~(h - 1), end = first + rem, prev = 0, n = first;
    if (!size) return 0;
    if (end < first || end > base + size) return -1;
    for (uint32_t k = 0; k < 0x100000u; k++) {
        uint32_t w = RD(n + 0x10), sz = w >> 1, nx = RD(n + 4);
        if (sz < h || n + sz > end || RD(n) != prev || (nx && nx != n + sz)) return -1;
        if (w & 1) {
            uint32_t x1 = nx && !(RD(nx + 0x10) & 1) ? RD(nx + 4) : 0;
            if (ent_add(n, nx ? n + sz + h : n + sz, prev, x1)) return -1;
            (*nb)++; *bytes += sz;
        }
        if (!nx) return n + sz == end ? 0 : -1;
        prev = n; n = nx;
    }
    return -1;
}
/* Allocated TEMP_SMALL pool items -> stale pool bitmap. */
static int scan_pool(uint32_t *ni) {
    uint32_t d = DESC + 10 * 0x30u, a = RD(d + 0x18), b = RD(d + 0x1C), cap = RD(d + 0x24), cur = RD(d + 0x28);
    if (!cap || !cur) return 0;
    if (b != a + cap * 0x40u || cur > cap || nsp == NSP) return -1;
    uint32_t *bits = malloc(((cap + 31) / 32) * 4);
    if (!bits) return -1;
    memset(bits, 0xFF, ((cap + 31) / 32) * 4);
    uint32_t nfree = 0;
    for (uint32_t x = RD(d + 0x20); x; x = RD(x + 0x34)) {
        if (x < a || x >= b || (x - a) & 0x3F || ++nfree > cap - cur) { free(bits); return -1; }
        bits[((x - a) >> 6) / 32] &= ~(1u << (((x - a) >> 6) & 31));
    }
    if (nfree != cap - cur) { free(bits); return -1; }
    for (uint32_t k = 0; k < cap; k++)
        if (bits[k / 32] >> (k & 31) & 1) { pin(a + k * 0x40u - 0x10u, a + k * 0x40u + 0x40u, 1); (*ni)++; }
    sp[nsp++] = (spool_t){a, cap, bits};
    return 0;
}

/* Called by __wrap_func_000D61D0 (src/platform/dc_heapcfg.c) before the original lays the new config out. */
void dc_heaprel_switch(uint32_t cfg) {
    uint32_t base = RD(BLK_BASE), bend = base + RD(BLK_SIZE), lo = RD(DESC + 2 * 0x30u);
    if (!dc_heaprel_on || !RD(DESC + 11 * 0x30u + 4)) return;   /* first call (MemInit): no layout yet */
    uint32_t nb = 0, bytes = 0, ni = 0, old = nst;
    for (int i = 2; i < 12; i++)
        if (scan_blocks(i, &nb, &bytes)) { printf("heaprel: heap %d chain inconsistent\n", i); off("scan"); return; }
    if (scan_pool(&ni)) { off("pool scan"); return; }
    if (nst > old) qsort(st, nst, sizeof *st, ent_cmp);
    if (lo < base || lo > bend) { off("layout"); return; }
    uint32_t n = release(lo, bend), pinned = 0;
    for (uint32_t p = (lo - A_LO) >> 16; p < NPG && A_LO + (p << 16) < bend; p++) pinned += pc[p] != 0;
    hs.switches++; hs.sw_pages += n;
    printf("heaprel: cfg %lu: %lu allocated blocks (%lu KiB) + %lu pool items kept (%lu stale entries in all), "
           "%lu pages pinned, %lu frames given back\n", (unsigned long)cfg, (unsigned long)nb,
           (unsigned long)(bytes >> 10), (unsigned long)ni, (unsigned long)nst, (unsigned long)pinned, (unsigned long)n);
}

static int stale_block_free(uint32_t n) {
    int k = nst ? ent_find(n) : -1;
    if (k < 0) return 0;
    ent_pin(&st[k], -1);
    memmove(&st[k], &st[k + 1], (nst - k - 1) * sizeof *st);
    nst--; hs.st_frees++;
    return 1;
}
/* The free itself: src/mem/dc_heapshadow.c (native, the free-list shadow: no neighbour header reads; *m / *msz = the
 * merged free block), else the original. Stale blocks always take the original (their old-layout neighbours are not
 * the current list's); the shadow sees the change through the descriptor and rebuilds. */
extern int dc_heapshadow_free(uint32_t p, uint32_t h, uint32_t doff, uint32_t *m, uint32_t *msz) __attribute__((weak));
static uint32_t do_free(uint32_t p, uint32_t h, uint32_t doff, uint32_t (*real)(uint32_t), uint32_t *m, uint32_t *msz) {
    return dc_heapshadow_free && dc_heapshadow_free(p, h, doff, m, msz) ? 1u : real(p);
}
/* Free of a block of the current layout: after the free (which merges it with free neighbours), the whole 64 KiB pages
 * of the merged free block's payload that no stale entry touches go back. Headers stay: the block's own (below the
 * payload) and the next block's (at its end) are outside the whole pages. */
extern void dc_csdmemo_freed(uint32_t lo, uint32_t hi) __attribute__((weak));
static uint32_t free_block(uint32_t p, uint32_t h, uint32_t doff, uint32_t (*real)(uint32_t)) {
    uint32_t m = 0, sz = 0, r;
    if (dc_csdmemo_freed && p >= h) dc_csdmemo_freed(p - h, p - h + (RD(p - h + 0x10) >> 1));   /* CSD lookups (src/mem/dc_csdmemo.c); the free reads this header too */
    if (!dc_heaprel_on || p < A_LO + h || p >= A_HI) return do_free(p, h, doff, real, 0, 0);
    uint32_t n = p - h;
    if (stale_block_free(n)) return real(p);
    uint32_t d = RD(n + doff), pv = RD(n);
    if (d < DESC || d >= DESC + 12 * 0x30u || (d - DESC) % 0x30u || n < RD(d) || n >= RD(d) + RD(d + 4)) {
        hs.skipped++;
        return do_free(p, h, doff, real, 0, 0);
    }
    if (dc_heapshadow_free && dc_heapshadow_free(p, h, doff, &m, &sz)) r = 1;   /* m, sz from the shadow: no reads */
    else {
        m = pv && pv >= RD(d) && pv < n && !(RD(pv + 0x10) & 1) ? pv : n;   /* merged block after the free */
        r = real(p);
        if (RD(m + 0x10) & 1) return r;
        sz = RD(m + 0x10) >> 1;
    }
    uint32_t lo = (m + h + 0xFFFFu) & ~0xFFFFu, hi = (m + sz) & ~0xFFFFu;
    if (m + sz > RD(d) + RD(d + 4) || m + sz < m || hi <= lo) return r;
    hs.frees++;
    hs.fr_pages += release(lo, hi);
    return r;
}

extern uint32_t __real_func_000D57A0(uint32_t p);
extern uint32_t __real_func_000D56E0(uint32_t p);
extern uint32_t __real_func_000D5680(uint32_t p);
uint32_t __wrap_func_000D57A0(uint32_t p) { return free_block(p, 0x40u, 0x3Cu, __real_func_000D57A0); }
uint32_t __wrap_func_000D56E0(uint32_t p) { return free_block(p, 0x20u, 0x1Cu, __real_func_000D56E0); }
uint32_t __wrap_func_000D5680(uint32_t p) {
    uint32_t d = DESC + 10 * 0x30u;
    if (dc_csdmemo_freed) dc_csdmemo_freed(p, p + 0x40u);   /* a TEMP_SMALL pool item (0x40 bytes) */
    int cur = p >= RD(d + 0x18) && p < RD(d + 0x1C);   /* also an item of the current pool: ambiguous, stays pinned */
    for (int i = 0; i < nsp && !cur; i++) {
        uint32_t k = (p - sp[i].a) >> 6;
        if (p < sp[i].a || k >= sp[i].n || (p - sp[i].a) & 0x3F || !(sp[i].bits[k / 32] >> (k & 31) & 1)) continue;
        sp[i].bits[k / 32] &= ~(1u << (k & 31));
        pin(p - 0x10u, p + 0x40u, -1);
        hs.sp_frees++;
        break;
    }
    return __real_func_000D5680(p);
}

void dc_heaprel_report(void) {
    static uint32_t low = 0xFFFFFFFFu;   /* KOS heap free (arena + top), sampled at each report: reserve sizing */
    extern uint32_t dc_psmem_kos_free(void) __attribute__((weak));   /* src/platform/dc_psmem.c (host tests: none) */
    uint32_t kf = dc_psmem_kos_free ? dc_psmem_kos_free() : 0;   /* usable: sbrk stops THD_KERNEL_STACK_SIZE below _arch_mem_top */
    if (kf < low) low = kf;
    printf("heaprel: kos free %lu KiB (low %lu KiB); ", (unsigned long)(kf >> 10), (unsigned long)(low >> 10));
    printf("%s; %lu switches gave back %lu frames, %lu frees gave back %lu (%lu skipped); stale frees: %lu blocks"
           " (%lu still kept), %lu pool items\n", dc_heaprel_on ? "on" : "off", (unsigned long)hs.switches,
           (unsigned long)hs.sw_pages, (unsigned long)hs.frees, (unsigned long)hs.fr_pages, (unsigned long)hs.skipped,
           (unsigned long)hs.st_frees, (unsigned long)nst, (unsigned long)hs.sp_frees);
    extern void dc_heapshadow_report(void) __attribute__((weak)), dc_csdmemo_report(void) __attribute__((weak));
    if (dc_heapshadow_report) dc_heapshadow_report();   /* free-list shadow (src/mem/dc_heapshadow.c) */
    if (dc_csdmemo_report) dc_csdmemo_report();         /* CSD lookup memo (src/mem/dc_csdmemo.c) */
    extern void dc_kosspill_report(void) __attribute__((weak));
    if (dc_kosspill_report) dc_kosspill_report();       /* KOS heap spill into the ANON pool (src/mem/dc_kosspill.c) */
    extern void dc_csdarena_report(void) __attribute__((weak));
    if (dc_csdarena_report) dc_csdarena_report();       /* CSD UI data arena, never paged (src/mem/dc_csdarena.c) */
}
