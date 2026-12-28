/* dc_pvrmem: the port's PVR texture-VRAM allocator, replacing KOS's weak pvr_mem_* (see dc_pvrmem.h). */
#define DC_PVRMEM_IMPL
#include "dc_pvrmem.h"
#include <kos.h>
#include <stdio.h>
#include <string.h>

#define PM_AL   32u                 /* alignment and size granule (KOS dlmalloc returned 32-byte aligned blocks) */
#define PM_NF   512u                /* free extents (holes); one more than the blocks between them at most */
#define PM_NA   1024u               /* allocated-block table (open addressing, power of 2; kept <= 3/4 full) */
#define PM_HI   1u                  /* hn[] bit 0: block placed by dc_pvrmem_alloc_top (sizes are 32-byte multiples) */
#define PM_CODE 2u                  /* bit 1: a victim slot of the code cache (dc_pvrmem_alloc_code) */
#define PM_FL   3u

static uint32_t pm_base, pm_top;                  /* [pm_base, pm_top): texture VRAM (pvr_mem_initialize) */
static uint32_t fxa[PM_NF], fxn[PM_NF];           /* holes by ascending address: start, bytes */
static unsigned nfx;
static uint32_t ha[PM_NA], hn[PM_NA];             /* block address -> bytes | PM_HI (address 0: empty slot) */
static struct {
    uint32_t used, used_hi, nblk;                 /* now: bytes held (all / top-placed tenants), blocks */
    uint32_t used_code, opeak;                    /* bytes of the code cache's victim slots; most bytes everything else held at once
                                                   * since dc_pvrmem_other_peak last looked */
    uint32_t peak, peak_lo, wpeak, wpeak_lo;      /* all-time and report-window peaks (all / textures+targets) */
    uint32_t nblk_peak, nfx_peak;
    uint32_t refused, refused_bytes, probe_miss, bad_free, lost, table_full;
} pm;

static inline unsigned h_slot(uint32_t a) { return (unsigned)(((a >> 5) * 2654435761u) >> 22) & (PM_NA - 1); }   /* 10 bits */
static int h_put(uint32_t a, uint32_t v) {
    if (pm.nblk >= PM_NA * 3 / 4) { pm.table_full++; return 0; }
    unsigned i = h_slot(a);
    while (ha[i]) i = (i + 1) & (PM_NA - 1);
    ha[i] = a; hn[i] = v; pm.nblk++;
    if (pm.nblk > pm.nblk_peak) pm.nblk_peak = pm.nblk;
    return 1;
}
static uint32_t h_take(uint32_t a) {               /* bytes | flags of block a, removed; 0: not a block */
    unsigned i = h_slot(a);
    while (ha[i] && ha[i] != a) i = (i + 1) & (PM_NA - 1);
    if (!ha[i]) return 0;
    const uint32_t v = hn[i];
    ha[i] = 0; pm.nblk--;
    for (unsigned j = (i + 1) & (PM_NA - 1); ha[j]; j = (j + 1) & (PM_NA - 1)) {   /* backward-shift deletion */
        const unsigned k = h_slot(ha[j]);
        if (((j - k) & (PM_NA - 1)) >= ((j - i) & (PM_NA - 1))) { ha[i] = ha[j]; hn[i] = hn[j]; ha[j] = 0; i = j; }
    }
    return v;
}
static void fx_del(unsigned i) { memmove(&fxa[i], &fxa[i + 1], (nfx - i - 1) * 4); memmove(&fxn[i], &fxn[i + 1], (nfx - i - 1) * 4); nfx--; }
static uint32_t largest_(void) {
    uint32_t b = 0;
    for (unsigned i = 0; i < nfx; i++) if (fxn[i] > b) b = fxn[i];
    return b;
}
static void note_use(void) {
    const uint32_t lo = pm.used - pm.used_hi;
    if (pm.used > pm.peak) pm.peak = pm.used;
    if (pm.used > pm.wpeak) pm.wpeak = pm.used;
    if (lo > pm.peak_lo) pm.peak_lo = lo;
    if (lo > pm.wpeak_lo) pm.wpeak_lo = lo;
    if (pm.used - pm.used_code > pm.opeak) pm.opeak = pm.used - pm.used_code;
}
/* one block of n bytes (32-byte multiple): fl 0 lowest fitting address, PM_HI (| PM_CODE) highest; 0 = no hole fits */
static uint32_t take(uint32_t n, uint32_t fl) {
    const uint32_t hi = fl & PM_HI;
    if (!pm_base || !n) return 0;
    unsigned i;
    if (!hi) { for (i = 0; i < nfx && fxn[i] < n; i++) ; if (i == nfx) return 0; }
    else { for (i = nfx; i-- > 0 && fxn[i] < n; ) ; if (i >= nfx) return 0; }
    const uint32_t a = hi ? fxa[i] + fxn[i] - n : fxa[i];
    if (!h_put(a, n | fl)) return 0;
    if (!hi) fxa[i] += n;
    fxn[i] -= n;
    if (!fxn[i]) fx_del(i);
    pm.used += n; if (hi) pm.used_hi += n;
    if (fl & PM_CODE) pm.used_code += n;
    note_use();
    return a;
}
static void give(uint32_t a, uint32_t n) {         /* [a, a + n) back as a hole, joined with its neighbours */
    unsigned lo = 0, hi = nfx;
    while (lo < hi) { const unsigned m = (lo + hi) >> 1; if (fxa[m] < a) lo = m + 1; else hi = m; }
    const int jp = lo > 0 && fxa[lo - 1] + fxn[lo - 1] == a, jn = lo < nfx && a + n == fxa[lo];
    if (jp && jn) { fxn[lo - 1] += n + fxn[lo]; fx_del(lo); }
    else if (jp) fxn[lo - 1] += n;
    else if (jn) { fxa[lo] = a; fxn[lo] += n; }
    else {
        if (nfx == PM_NF) { pm.lost += n; return; }   /* table full: the hole is lost until a reset (reported) */
        memmove(&fxa[lo + 1], &fxa[lo], (nfx - lo) * 4); memmove(&fxn[lo + 1], &fxn[lo], (nfx - lo) * 4);
        fxa[lo] = a; fxn[lo] = n; nfx++;
        if (nfx > pm.nfx_peak) pm.nfx_peak = nfx;
    }
}

void pvr_mem_initialize(pvr_ptr_t base, size_t avail) {
    const uint32_t b = (uint32_t)(uintptr_t)base;
    pm_base = b ? (b + PM_AL - 1) & ~(PM_AL - 1) : 0;
    pm_top = b ? (b + (uint32_t)avail) & ~(PM_AL - 1) : 0;
    if (pm_top <= pm_base) pm_base = pm_top = 0;
}
void pvr_mem_reset(void) {
    const int o = irq_disable();
    memset(ha, 0, sizeof ha); nfx = 0;
    pm.used = pm.used_hi = pm.used_code = pm.opeak = pm.nblk = 0;
    if (pm_base) { fxa[0] = pm_base; fxn[0] = pm_top - pm_base; nfx = 1; }
    irq_restore(o);
}
pvr_ptr_t pvr_mem_malloc(size_t size) {
    const uint32_t n = ((uint32_t)size + PM_AL - 1) & ~(PM_AL - 1);
    const int o = irq_disable();
    const uint32_t a = take(n ? n : PM_AL, 0);
    uint32_t big = 0, nr = 0;
    if (!a && pm_base) { nr = ++pm.refused; pm.refused_bytes += n; big = largest_(); }
    irq_restore(o);
    if (nr && (nr <= 8 || !(nr & 63)))
        printf("pvrmem: %lu B refused (#%lu; free %lu B, largest hole %lu B, %lu blocks, %u holes)\n", (unsigned long)n,
               (unsigned long)nr, (unsigned long)(pm_top - pm_base - pm.used), (unsigned long)big, (unsigned long)pm.nblk, nfx);
    return (pvr_ptr_t)(uintptr_t)a;
}
static void *alloc_top(uint32_t bytes, uint32_t fl) {
    const uint32_t n = (bytes + PM_AL - 1) & ~(PM_AL - 1);
    const int o = irq_disable();
    const uint32_t a = take(n ? n : PM_AL, fl);
    if (!a) pm.probe_miss++;
    irq_restore(o);
    return (void *)(uintptr_t)a;
}
void *dc_pvrmem_alloc_top(uint32_t bytes) { return alloc_top(bytes, PM_HI); }
void *dc_pvrmem_alloc_code(uint32_t bytes) { return alloc_top(bytes, PM_HI | PM_CODE); }
void dc_pvrmem_not_code(void *p) {                /* a code slot changes hands (dc_cold_l2_yield): it counts as "everything else" from now on */
    const uint32_t a = (uint32_t)(uintptr_t)p;
    const int o = irq_disable();
    unsigned i = h_slot(a);
    while (ha[i] && ha[i] != a) i = (i + 1) & (PM_NA - 1);
    if (a && ha[i] && (hn[i] & PM_CODE)) { hn[i] &= ~PM_CODE; pm.used_code -= hn[i] & ~PM_FL; note_use(); }
    irq_restore(o);
}
void dc_pvrmem_is_code(void *p) {                 /* the other way: a raw slot's block becomes a code slot (dc_cold_l2_take) */
    const uint32_t a = (uint32_t)(uintptr_t)p;
    const int o = irq_disable();
    unsigned i = h_slot(a);
    while (ha[i] && ha[i] != a) i = (i + 1) & (PM_NA - 1);
    if (a && ha[i] && !(hn[i] & PM_CODE)) { pm.used_code += hn[i] & ~PM_FL; hn[i] |= PM_CODE; note_use(); }
    irq_restore(o);
}
uint32_t dc_pvrmem_other_peak(uint32_t *now) {
    const int o = irq_disable();
    const uint32_t u = pm.used - pm.used_code, p = pm.opeak > u ? pm.opeak : u;
    pm.opeak = u;
    irq_restore(o);
    *now = u;
    return p;
}
#ifndef DC_NOSTATS
extern void dc_texchk_free(uint32_t blk) __attribute__((weak));   /* src/pvr/ta_texchk.h */
#endif
/* block p keeps its first bytes, the rest becomes a hole; 1: done, 0: not a block, or no larger than that */
int dc_pvrmem_trim(void *p, uint32_t bytes) {
    const uint32_t a = (uint32_t)(uintptr_t)p, n = (bytes + PM_AL - 1) & ~(PM_AL - 1);
    const int o = irq_disable();
    unsigned i = h_slot(a);
    while (ha[i] && ha[i] != a) i = (i + 1) & (PM_NA - 1);
    const uint32_t v = a && n && ha[i] ? hn[i] : 0, was = v & ~PM_FL;
    if (was > n) {
        const uint32_t d = was - n;
        hn[i] = n | (v & PM_FL);
        pm.used -= d; if (v & PM_HI) pm.used_hi -= d;
        if (v & PM_CODE) pm.used_code -= d;
        give(a + n, d);
    }
    irq_restore(o);
    return was > n;
}
void pvr_mem_free(pvr_ptr_t p) {
    const uint32_t a = (uint32_t)(uintptr_t)p;
    if (!a) return;
    const int o = irq_disable();
    const uint32_t v = h_take(a);
#ifndef DC_NOSTATS
    if (dc_texchk_free) dc_texchk_free(a);
#endif
    if (v) {
        const uint32_t n = v & ~PM_FL;
        pm.used -= n; if (v & PM_HI) pm.used_hi -= n;
        if (v & PM_CODE) pm.used_code -= n;
        give(a, n);
    }
    const uint32_t nb = v ? 0 : ++pm.bad_free;
    irq_restore(o);
    if (nb && nb <= 8) printf("pvrmem: free of %08lx, not a block (#%lu, caller %p): ignored\n", (unsigned long)a,
                              (unsigned long)nb, __builtin_return_address(0));
}
size_t pvr_mem_available(void) { return pm_base ? pm_top - pm_base - pm.used - pm.lost : 0; }
uint32_t dc_pvrmem_largest(void) {
    const int o = irq_disable();
    const uint32_t b = largest_();
    irq_restore(o);
    return b;
}
/* The run of blocks among blk[0..n) (addresses ascending, all of size bytes) whose release leaves one hole of at least `bytes`, free
 * holes before, between and behind them counted: the run with the fewest blocks of use != 0, then the one whose highest use is lowest.
 * use ~0: a block that must stay. Returns the number of blocks (0: no such run), *first = the first one. */
unsigned dc_pvrmem_span(uint32_t bytes, uint32_t size, const uint32_t *blk, const uint32_t *use, unsigned n, unsigned *first) {
    unsigned bc = 0, bu = ~0u; uint32_t bm = ~0u;
    const int o = irq_disable();
    for (unsigned a = 0, h = 0; a < n; a++) {
        while (h < nfx && fxa[h] + fxn[h] < blk[a]) h++;
        unsigned j = h, u = 0; uint32_t m = 0, from = blk[a], end = blk[a];
        if (j < nfx && fxa[j] + fxn[j] == from) from = fxa[j++];
        for (unsigned k = a; k < n && blk[k] == end && use[k] != ~0u; k++) {
            if (use[k]) { u++; if (use[k] > m) m = use[k]; }
            end += size;
            if (j < nfx && fxa[j] == end) end += fxn[j++];
            if (end - from >= bytes) { if (u < bu || (u == bu && m < bm)) { bu = u; bm = m; bc = k - a + 1; *first = a; } break; }
        }
    }
    irq_restore(o);
    return bc;
}
void dc_pvrmem_report(void) {
    const int o = irq_disable();
    const uint32_t big = largest_(), used = pm.used, hi = pm.used_hi, wp = pm.wpeak, wpl = pm.wpeak_lo;
    const unsigned holes = nfx;
    pm.wpeak = used; pm.wpeak_lo = used - hi;
    irq_restore(o);
    printf("pvrmem: used %lu B (textures/targets %lu, tenants %lu) free %lu largest %lu, %lu blocks %u holes | window peak "
           "%lu (textures/targets %lu), all-time %lu (%lu) | refused %lu (%lu B) top probes missed %lu, bad frees %lu, "
           "lost %lu B, table full %lu (peaks: %lu blocks, %lu holes)\n",
           (unsigned long)used, (unsigned long)(used - hi), (unsigned long)hi, (unsigned long)pvr_mem_available(),
           (unsigned long)big, (unsigned long)pm.nblk, holes, (unsigned long)wp, (unsigned long)wpl, (unsigned long)pm.peak,
           (unsigned long)pm.peak_lo, (unsigned long)pm.refused, (unsigned long)pm.refused_bytes, (unsigned long)pm.probe_miss,
           (unsigned long)pm.bad_free, (unsigned long)pm.lost, (unsigned long)pm.table_full, (unsigned long)pm.nblk_peak,
           (unsigned long)pm.nfx_peak);
}
void pvr_mem_stats(void) { dc_pvrmem_report(); }
void pvr_mem_print_list(void) {
    printf("pvrmem: %u holes:", nfx);
    for (unsigned i = 0; i < nfx; i++) printf(" %08lx+%lu", (unsigned long)fxa[i], (unsigned long)fxn[i]);
    printf("\n");
}
