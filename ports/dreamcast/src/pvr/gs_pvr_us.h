/* gs_pvr_us.h: the live-upload index of src/pvr/gs_pvr.c (us[] by first GS block, uu taken-slot bits), included there
 * after its tables and by the host test tests/pvr/us_shift_eq.c. The includer defines UPL_MAX and
 *   ub_t ub[UPL_MAX] (b0, b1: block range; st: US_FREE, US_LIVE, US_ASLEEP), uint16_t us[UPL_MAX]; int nus, upl_hi;
 *   uint32_t uu[UPL_MAX / 32], us_gen; int us_keep;
 * (static in gs_pvr.c). Invariant: us[0..nus) = the live slots in ascending b0, live ranges disjoint; uu: slots not free. */
#ifndef GS_PVR_US_H
#define GS_PVR_US_H
static int us_le(uint32_t b) {                 /* entries with b0 <= b */
    int lo = 0, hi = nus;
    while (lo < hi) { const int m = (lo + hi) >> 1; if (ub[us[m]].b0 <= b) lo = m + 1; else hi = m; }
    return lo;
}
static int us_lt(uint32_t b) { return b ? us_le(b - 1) : 0; }                                    /* entries with b0 < b */
static int us_at(uint32_t blk) { const int k = us_le(blk) - 1; return k >= 0 && blk < ub[us[k]].b1 ? us[k] : -1; }   /* holds blk */
static int us_start(uint32_t blk) { const int k = us_le(blk) - 1; return k >= 0 && ub[us[k]].b0 == blk ? us[k] : -1; }
/* The live upload that begins at a block: by hash the slot last put there (ubh, set by us_run_put), else the search. */
#define DBH(b) (((b) ^ (b) >> 8) & 255u)
static struct { uint16_t slot, pos; } ubh[256];   /* 1 + the slot last put at a block; the answer of the last us_from for it */
static __attribute__((unused)) int us_base(uint32_t blk) {
    const int i = (int)ubh[DBH(blk)].slot - 1;
    return i >= 0 && ub[i].b0 == blk && ub[i].st == US_LIVE ? i : us_start(blk);
}
/* Entries that end at or before b: the first one an upload at b can overlap, or its place. The answer of the last search
 * for a base is tested first (ubh.pos): the game cycles its textures through a few bases. */
static __attribute__((unused)) int us_from(uint32_t b) {
    uint16_t *const h = &ubh[DBH(b)].pos;
    int k = *h;
    if (k <= nus && (!k || ub[us[k - 1]].b1 <= b) && (k == nus || ub[us[k]].b1 > b)) return k;
    k = us_le(b);
    if (k && ub[us[k - 1]].b1 > b) k--;
    *h = (uint16_t)k;
    return k;
}
/* The run us[k0 .. k0 + n), slots o[0..n) in any order, leaves; the m slots s[] (ascending b0, all between its neighbours) take
 * its place: one shift of the tail by m - n, none for as many as leave. The shifts are halfword loops (newlib's memmove copies
 * an overlapping move to a higher address, and any move not 4-byte aligned on both sides, byte by byte: g67 2.2 ms per frame in
 * DR, 5.0 at night); kept loops (no conversion back into a memmove call), unrolled 4x. */
static __attribute__((noinline, optimize("no-tree-loop-distribute-patterns"))) void us_shift(int k, int d) {   /* us[k ..) moves by d; nus with it */
    if (d > 0) {
        uint16_t *p = &us[nus - 1];
        _Pragma("GCC unroll 4")
        for (int j = nus - k; j > 0; j--, p--) p[d] = p[0];
    } else {
        uint16_t *p = &us[k + d];
        _Pragma("GCC unroll 4")
        for (int j = nus - k; j > 0; j--, p++) p[0] = p[-d];
    }
    nus += d;
}
static void us_run_put(int k0, int n, const uint16_t *o, const uint16_t *s, int m) {
    for (int k = 0; k < n; k++) {               /* released: free now; asleep: only out of us[] */
        const uint32_t i = o[k];
        if (ub[i].st == US_LIVE) { ub[i].st = US_FREE; uu[i / 32] &= ~(1u << (i % 32)); }
    }
    if (m != n) us_shift(k0 + n, m - n);
    us_gen++;
    for (int k = 0; k < m; k++) {
        const uint32_t i = s[k];
        us[k0 + k] = (uint16_t)i; ub[i].st = US_LIVE; uu[i / 32] |= 1u << (i % 32);
        ubh[DBH(ub[i].b0)].slot = (uint16_t)(i + 1);
    }
}
static void us_add_at(int i, int k) { const uint16_t s = (uint16_t)i; us_run_put(k, 0, &s, &s, 1); }   /* k = us_le(ub[i].b0) */
static __attribute__((unused)) void us_add(int i) { us_add_at(i, us_le(ub[i].b0)); }
static void us_del(int i) {
    if (us_keep) return;                       /* the caller takes the whole run out (us_run_put) */
    const int k = us_le(ub[i].b0) - 1;           /* us[k] == i: b0 is unique among live uploads */
    if (k < 0 || us[k] != i) return;
    const uint16_t o = (uint16_t)i;
    us_run_put(k, 1, &o, &o, 0);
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
    for (int k = kl - 1; k >= 0 && ub[us[k]].b1 > b0; k--) n = us_put(o, n, us[k]);
    return n;
}
static __attribute__((unused)) int us_overlap(uint32_t b0, uint32_t b1, uint16_t *o) { return us_overlap_k(us_lt(b1), b0, o); }
static int upl_free_lo(void) {                 /* lowest slot below upl_hi neither live nor asleep, -1: none */
    for (int w = 0; w * 32 < upl_hi; w++)
        if (~uu[w]) { const int i = w * 32 + __builtin_ctz(~uu[w]); return i < upl_hi ? i : -1; }
    return -1;
}
/* us[k0 .. k0 + n): the n uploads (slots o[0..n)) a new upload's range overlapped, released by upl_take with
 * us_keep set -> new slot i in their place (the run is the entries overlapping [dbp, n1), so i, b0 = dbp, sorts at k0) */
static void us_run_replace(int k0, int n, const uint16_t *o, int i) { const uint16_t s = (uint16_t)i; us_run_put(k0, n, o, &s, 1); }
/* the same run out of us[] with nothing in its place (table full: upl_take) */
static __attribute__((unused)) void us_run_drop(int k0, int n, const uint16_t *o) { us_run_put(k0, n, o, o, 0); }
#endif
