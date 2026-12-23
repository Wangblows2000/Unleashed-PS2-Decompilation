/* Want sets and line pool of the dc_vm_peek snapshots (dc_vmem.c; docs/MEMORY_FIT.md 19.5). Included by dc_vmem.c and
 * by the host test tests/mem/peekwant_host.c. IRQs off in every call (dc_vmem.c).
 * A page's want set is a chain of 64-byte pieces (xw_t), up to XWR line ranges each: r->xwi[page] is the first piece + 1,
 * nx the next one + 1. All ranges of a piece lie before those of the next. A full piece splits into a set no page uses;
 * only when there is none left the two ranges with the smallest gap become one (the gap is captured too). Until
 * 2026-12-23 a page had one piece: pages with more than 12 ranges (the CLUT and leaf pages of a stage) wanted their gaps
 * too, up to 1353 lines of the 576 in the pool, so they never had a snapshot. Each piece has its own run of pool lines. */
#ifndef DC_VMPEEK_H
#define DC_VMPEEK_H
#include <stdint.h>
#include <string.h>
#define XL 32u                          /* line bytes */
#define NXW 64u                         /* want set pieces */
#define XWR 12u                         /* line ranges per piece */
typedef struct { uint8_t *slot; uint32_t use; uint16_t base, n; uint8_t nr, lk, nx; uint16_t rs[XWR], rn[XWR]; } xw_t;   /* slot:
                                         * &xwi[page] of the owner (NULL = free), the same in all pieces; use: the first piece's
                                         * counts; n: lines in the snapshot (0 = none), from line base; nr ranges [rs, rs + rn),
                                         * ascending, disjoint, not adjacent; lk: the range the last xw_add found or made (a
                                         * hint, checked against rs / rn / nr) */
static xw_t xw[NXW];
static uint8_t (*xln)[XL];              /* line pool of NXL lines; NULL until the store is set up */
static uint32_t xused[(NXL + 31) / 32];
static xw_t *xw_next(const xw_t *w) { return w->nx ? &xw[w->nx - 1u] : NULL; }
static int xl_alloc(unsigned n) {                       /* first fit: n contiguous free lines, -1 = none */
    if (!xln) return -1;
    for (unsigned s0 = 0; s0 + n <= NXL; ) {
        unsigned k = 0;
        while (k < n && !(xused[(s0 + k) >> 5] & (1u << ((s0 + k) & 31)))) k++;
        if (k == n) { for (k = 0; k < n; k++) xused[(s0 + k) >> 5] |= 1u << ((s0 + k) & 31); return (int)s0; }
        s0 += k + 1;
    }
    return -1;
}
static unsigned xw_held(const xw_t *w) {                /* lines in the snapshot of the chain */
    unsigned n = 0;
    for (; w; w = xw_next(w)) n += w->n;
    return n;
}
static unsigned xw_unsnap(xw_t *w) {                    /* the chain's snapshot goes; its lines */
    unsigned n = 0;
    for (; w; w = xw_next(w)) {
        for (unsigned k = 0; k < w->n; k++) xused[(w->base + k) >> 5] &= ~(1u << ((w->base + k) & 31));
        n += w->n; w->n = 0;
    }
    return n;
}
static void xw_drop(xw_t *w) {                          /* the chain's pieces are free (no snapshot any more) */
    *w->slot = 0;
    for (xw_t *x; w; w = x) { x = xw_next(w); w->slot = NULL; w->nx = 0; }
}
static int xw_free_piece(void) { for (unsigned k = 0; k < NXW; k++) if (!xw[k].slot) return (int)k; return -1; }
/* a set for the page of *slot: a free piece, else the least recently used chain without a snapshot; -1 = none */
static int xw_new(uint8_t *slot, uint32_t *dropped) {
    int best = xw_free_piece();
    if (best < 0) {
        for (unsigned k = 0; k < NXW; k++)
            if (*xw[k].slot == k + 1u && (best < 0 || (int32_t)(xw[k].use - xw[best].use) < 0) && !xw_held(&xw[k])) best = (int)k;
        if (best < 0) return -1;
        xw_drop(&xw[best]); ++*dropped;
    }
    xw_t *w = &xw[best];
    w->nr = w->nx = w->lk = 0; w->n = 0; w->slot = slot; *slot = (uint8_t)(best + 1);
    return best;
}
static int xw_split(xw_t *w) {                          /* full piece: its upper half moves to a free one; 0 = none free */
    int e = xw_free_piece();
    if (e < 0) return 0;
    xw_t *x = &xw[e];
    x->slot = w->slot; x->nx = w->nx; x->n = 0; x->lk = 0; x->nr = XWR - XWR / 2u; w->nx = (uint8_t)(e + 1); w->nr = XWR / 2u; w->lk = 0;
    memcpy(x->rs, w->rs + XWR / 2u, x->nr * sizeof *x->rs); memcpy(x->rn, w->rn + XWR / 2u, x->nr * sizeof *x->rn);
    return 1;
}
static int xw_add(xw_t *w, unsigned a, unsigned b) {    /* lines [a, b] into the piece; 0 = it was split, look again */
    for (;;) {
        unsigned k = 0, nr = w->nr, hi = nr;
        while (k < hi) {                                 /* first range that ends at a - 1 or later (ends ascend) */
            unsigned m = (k + hi) >> 1;
            if ((unsigned)w->rs[m] + w->rn[m] < a) k = m + 1; else hi = m;
        }
        if (k < nr && w->rs[k] <= b + 1) {               /* overlaps or touches [a, b]: grow it, absorb the ranges it reaches */
            unsigned s0 = w->rs[k], e = s0 + w->rn[k], j = k + 1;
            w->lk = (uint8_t)k;
            if (s0 <= a && e > b) return 1;              /* (the usual case: read again) */
            if (a < s0) s0 = a;
            if (b + 1 > e) e = b + 1;
            while (j < nr && w->rs[j] <= e) { unsigned e2 = (unsigned)w->rs[j] + w->rn[j]; if (e2 > e) e = e2; j++; }
            w->rs[k] = (uint16_t)s0; w->rn[k] = (uint16_t)(e - s0);
            for (unsigned q = j; q < nr; q++) { w->rs[q - (j - k - 1)] = w->rs[q]; w->rn[q - (j - k - 1)] = w->rn[q]; }
            w->nr = (uint8_t)(nr - (j - k - 1));
            return 1;
        }
        if (nr < XWR) {                                  /* a new range at k */
            for (unsigned q = nr; q > k; q--) { w->rs[q] = w->rs[q - 1]; w->rn[q] = w->rn[q - 1]; }
            w->rs[k] = (uint16_t)a; w->rn[k] = (uint16_t)(b - a + 1); w->nr = (uint8_t)(nr + 1); w->lk = (uint8_t)k;
            return 1;
        }
        if (xw_split(w)) return 0;
        unsigned m = 0, gap = ~0u;                       /* no piece left: the two neighbours with the smallest gap become one */
        for (unsigned q = 0; q + 1 < nr; q++) { unsigned g = w->rs[q + 1] - ((unsigned)w->rs[q] + w->rn[q]); if (g < gap) { gap = g; m = q; } }
        w->rn[m] = (uint16_t)(w->rs[m + 1] + w->rn[m + 1] - w->rs[m]);
        for (unsigned q = m + 1; q + 1 < nr; q++) { w->rs[q] = w->rs[q + 1]; w->rn[q] = w->rn[q + 1]; }
        w->nr = (uint8_t)(nr - 1);
    }
}
static void xw_put(xw_t *w, unsigned a, unsigned b) {   /* lines [a, b] into the chain that starts at w */
    for (xw_t *x; ; ) {
        while ((x = xw_next(w)) && x->rs[0] <= a) w = x;
        unsigned e = x && x->rs[0] <= b ? x->rs[0] - 1u : b;   /* the rest belongs to the next piece */
        if (!xw_add(w, a, e)) continue;
        if (e == b) return;
        a = e + 1;
    }
}
static unsigned xw_save(xw_t *w, const uint8_t *f, unsigned *fail) {   /* the chain's lines from the page at f to the pool: lines
                                         * copied; *fail: lines of pieces that found no room */
    unsigned got = 0;
    for (; w; w = xw_next(w)) {
        unsigned n = 0;
        for (unsigned k = 0; k < w->nr; k++) n += w->rn[k];
        int b = n ? xl_alloc(n) : -1;
        if (b < 0) { *fail += n; continue; }
        w->base = (uint16_t)b; w->n = (uint16_t)n; got += n;
        for (unsigned k = 0, q = (unsigned)b; k < w->nr; q += w->rn[k], k++) memcpy(xln[q], f + w->rs[k] * XL, w->rn[k] * XL);
    }
    return got;
}
static int xw_line(const xw_t *w, unsigned l) {         /* pool line that holds page line l, -1 = not in the snapshot */
    for (const xw_t *x; (x = xw_next(w)) && x->rs[0] <= l; ) w = x;
    if (!w->n) return -1;
    for (unsigned k = 0, rk = 0; k < w->nr; rk += w->rn[k], k++) {
        if (l < w->rs[k]) return -1;
        if (l < (unsigned)w->rs[k] + w->rn[k]) return w->base + (int)(rk + l - w->rs[k]);
    }
    return -1;
}
/* bytes [po, po + n) of the page in the pool when one range holds them all (nearly every read: its lines were added as
 * one), else NULL: xw_line line by line */
static inline const uint8_t *xw_at(const xw_t *w, unsigned po, unsigned n) {
    const unsigned a = po / XL, b = (po + n - 1u) / XL;
    for (const xw_t *x; (x = xw_next(w)) && x->rs[0] <= a; ) w = x;
    if (!w->n) return NULL;
    const uint16_t *s = w->rs, *l = w->rn;
    for (unsigned q = w->base, k = w->nr; k; k--, s++, l++) {
        if (b < (unsigned)*s + *l) return a >= *s ? xln[q + a - *s] + po % XL : NULL;
        q += *l;
    }
    return NULL;
}
#endif
