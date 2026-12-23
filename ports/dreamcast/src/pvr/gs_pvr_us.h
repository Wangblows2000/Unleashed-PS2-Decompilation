/* gs_pvr_us.h: the live-upload index of src/pvr/gs_pvr.c (us[] by first GS block, uu used-slot bits), included there
 * after its tables and by the host test tests/pvr/us_shift_eq.c. The includer defines UPL_MAX and
 *   uint16_t ub0[UPL_MAX], ub1[UPL_MAX], us[UPL_MAX]; int nus, upl_hi; uint32_t uu[UPL_MAX / 32], uz[UPL_MAX / 32], us_gen; int us_keep;
 * (static in gs_pvr.c). Invariant: us[0..nus) = the live slots in ascending ub0, live ranges disjoint. */
#ifndef GS_PVR_US_H
#define GS_PVR_US_H
static int us_le(uint32_t b) {                 /* entries with ub0 <= b */
    int lo = 0, hi = nus;
    while (lo < hi) { const int m = (lo + hi) >> 1; if (ub0[us[m]] <= b) lo = m + 1; else hi = m; }
    return lo;
}
static int us_lt(uint32_t b) { return b ? us_le(b - 1) : 0; }                                    /* entries with ub0 < b */
static int us_at(uint32_t blk) { const int k = us_le(blk) - 1; return k >= 0 && blk < ub1[us[k]] ? us[k] : -1; }   /* holds blk */
static int us_start(uint32_t blk) { const int k = us_le(blk) - 1; return k >= 0 && ub0[us[k]] == blk ? us[k] : -1; }
/* the shifts by one entry: halfword loops (newlib's memmove copies an overlapping move to a higher address, and any
 * move not 4-byte aligned on both sides, byte by byte: g67 2.2 ms per frame in DR, 5.0 at night); kept loops (no
 * conversion back into a memmove call), unrolled 4x (b196p DR: us_add_at + us_run_replace 1.2 ms/frame, ~2 SH-4
 * instructions per entry instead of ~5) */
static __attribute__((optimize("no-tree-loop-distribute-patterns"))) void us_add_at(int i, int k) {   /* k = us_le(ub0[i]) */
    uint16_t *p = &us[nus];
    _Pragma("GCC unroll 4")
    for (int j = nus - k; j > 0; j--, p--) p[0] = p[-1];
    us[k] = (uint16_t)i; nus++; us_gen++;
    uu[i / 32] |= 1u << (i % 32);
}
static __attribute__((unused)) void us_add(int i) { us_add_at(i, us_le(ub0[i])); }
static __attribute__((optimize("no-tree-loop-distribute-patterns"))) void us_del(int i) {
    if (us_keep) return;                       /* xfer_start's releases: us_run_replace updates us[] / uu */
    const int k = us_le(ub0[i]) - 1;           /* us[k] == i: ub0 is unique among live uploads */
    if (k < 0 || us[k] != i) return;
    uint16_t *p = &us[k];
    _Pragma("GCC unroll 4")
    for (int j = nus - k - 1; j > 0; j--, p++) p[0] = p[1];
    nus--; us_gen++;
    uu[i / 32] &= ~(1u << (i % 32));
}
static int us_put(uint16_t *o, int n, int i) {   /* insert slot i into o[0..n) kept ascending */
    int j = n;
    while (j > 0 && o[j - 1] > i) { o[j] = o[j - 1]; j--; }
    o[j] = (uint16_t)i;
    return n + 1;
}
/* uploads overlapping [b0, b1), ascending slot; kl = us_lt(b1).  An IMAGE upload makes that search once (xfer_begin)
 * for its candidate test, the overlap run and its place in us[]: with nothing overlapped every entry below b1 ends at
 * or before b0, so kl = us_le(b0), the new upload's us_add position. */
static int us_overlap_k(int kl, uint32_t b0, uint16_t *o) {
    int n = 0;
    for (int k = kl - 1; k >= 0 && ub1[us[k]] > b0; k--) n = us_put(o, n, us[k]);
    return n;
}
static __attribute__((unused)) int us_overlap(uint32_t b0, uint32_t b1, uint16_t *o) { return us_overlap_k(us_lt(b1), b0, o); }
static int upl_free_lo(void) {                 /* lowest slot below upl_hi neither live nor asleep (uz), -1: none */
    for (int w = 0; w * 32 < upl_hi; w++)
        if (~(uu[w] | uz[w])) { const int i = w * 32 + __builtin_ctz(~(uu[w] | uz[w])); return i < upl_hi ? i : -1; }
    return -1;
}
/* us[k0 .. k0 + n): the n uploads (slots o[0..n)) a new upload's range overlapped, released by xfer_start with
 * us_keep set -> new slot i in their place. Same us[] / uu / nus as us_del of each and us_add(i): the run is the
 * entries overlapping [dbp, n1), so i (ub0 = dbp) sorts at k0. One shift of the tail by n - 1 (none for the usual one
 * overlapped upload: a same-DBP re-upload) instead of n + 1 shifts of everything above. */
static __attribute__((optimize("no-tree-loop-distribute-patterns"))) void us_run_replace(int k0, int n, const uint16_t *o, int i) {
    for (int k = 0; k < n; k++) uu[o[k] / 32] &= ~(1u << (o[k] % 32));
    us[k0] = (uint16_t)i; us_gen++;
    if (n > 1) {
        uint16_t *p = &us[k0 + 1];
        _Pragma("GCC unroll 4")
        for (int j = nus - (k0 + n); j > 0; j--, p++) p[0] = p[n - 1];
        nus -= n - 1;
    }
    uu[i / 32] |= 1u << (i % 32);
}
/* the same run out of us[] with nothing in its place (table full: upl_take) */
static __attribute__((unused)) void us_run_drop(int k0, int n, const uint16_t *o) {
    for (int k = 0; k < n; k++) uu[o[k] / 32] &= ~(1u << (o[k] % 32));
    for (int k = k0 + n; k < nus; k++) us[k - n] = us[k];
    nus -= n; us_gen++;
}
#endif
