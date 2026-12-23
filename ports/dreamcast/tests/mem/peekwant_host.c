/* host: want sets and line pool of the dc_vm_peek snapshots (src/mem/dc_vmpeek.h, the code dc_vmem.c runs) against an
 * exact model: 44 pages, random reads, evictions, returns and releases.
 * Checks: every line read is wanted, and no other one while a free piece was left; a snapshot line holds the page's bytes;
 * the pool and the pieces are accounted for (nothing lost, nothing used twice); a page with 60 separate leaves (the shape
 * that wanted 1353 lines with 12 ranges, gaps included) has a snapshot of exactly its lines. */
#include <stdio.h>
#include <stdlib.h>
#define NXL 576u
#include "dc_vmpeek.h"
#define NP 44u
#define PL 2048u
static uint8_t pool[NXL][XL], page[NP][PL * XL], xwi[NP], want[NP][PL], merged[NP], out[NP];
static uint32_t rs = 2463534242u, bad, hits, split;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
#define CHECK(c, ...) do { if (!(c)) { if (bad++ < 10) { printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } } while (0)
static void reads(unsigned p, unsigned a, unsigned b) {
    static uint32_t use; uint32_t dropped = 0;
    if (!xwi[p]) {
        uint8_t had[NP]; memcpy(had, xwi, sizeof had);
        if (xw_new(&xwi[p], &dropped) < 0) return;
        for (unsigned q = 0; q < NP; q++) if (had[q] && !xwi[q]) { memset(want[q], 0, PL); merged[q] = 0; }
    }
    xw[xwi[p] - 1].use = ++use;
    if (xw_free_piece() < 0) merged[p] = 1;
    xw_put(&xw[xwi[p] - 1], a, b);
    if (xw_free_piece() < 0) merged[p] = 1;
    memset(want[p] + a, 1, b - a + 1);
}
static unsigned evict(unsigned p) {
    unsigned fail = 0;
    out[p] = 1;
    return xwi[p] ? xw_save(&xw[xwi[p] - 1], page[p], &fail) : 0;
}
static void check(void) {
    unsigned np = 0, held = 0, bits = 0, used = 0;
    for (unsigned p = 0; p < NP; p++) if (xwi[p]) {
        int last = -1;
        static uint8_t in[PL]; memset(in, 0, PL);
        for (const xw_t *w = &xw[xwi[p] - 1]; w; w = xw_next(w)) {
            np++; held += w->n;
            CHECK(w->slot == &xwi[p], "slot of page %u", p);
            CHECK(w->nr && w->nr <= XWR, "page %u: %u ranges", p, w->nr);
            for (unsigned k = 0; k < w->nr; k++) {
                CHECK((int)w->rs[k] > last && w->rn[k] && w->rs[k] + w->rn[k] <= PL, "page %u: order", p);
                last = w->rs[k] + w->rn[k] - 1; memset(in + w->rs[k], 1, w->rn[k]);
            }
        }
        for (unsigned l = 0; l < PL; l++) {
            CHECK(!want[p][l] || in[l], "page %u line %u read, not wanted", p, l);
            CHECK(want[p][l] || !in[l] || merged[p], "page %u line %u wanted, never read", p, l);
            int s = xw_line(&xw[xwi[p] - 1], l);
            if (s >= 0) CHECK(out[p] && in[l] && !memcmp(xln[s], page[p] + l * XL, XL), "page %u line %u: snapshot", p, l);
        }
        for (unsigned t = 0; t < 64; t++) {              /* the one-range read against the line by line one */
            unsigned po = rnd() % (PL * XL), n = 1 + rnd() % 160, all = 1;
            if (po + n > PL * XL) n = PL * XL - po;
            for (unsigned l = po / XL; l <= (po + n - 1) / XL; l++) all &= xw_line(&xw[xwi[p] - 1], l) >= 0;
            const uint8_t *s = xw_at(&xw[xwi[p] - 1], po, n);
            if (s) { hits++; CHECK(all && !memcmp(s, page[p] + po, n), "page %u: [%u, +%u) read", p, po, n); }
            else split += all;                           /* all there, not in one range: the slow path reads it */
        }
    }
    for (unsigned k = 0; k < NXW; k++) used += xw[k].slot != NULL;
    for (unsigned k = 0; k < NXL; k++) bits += xused[k >> 5] >> (k & 31) & 1u;
    CHECK(np == used, "%u pieces in chains, %u in use", np, used); CHECK(held == bits, "%u lines held, %u in use", held, bits);
}
int main(void) {
    xln = pool;
    for (unsigned p = 0; p < NP; p++) for (unsigned k = 0; k < PL * XL; k++) page[p][k] = (uint8_t)rnd();
    for (unsigned k = 0; k < 60; k++) { reads(0, k * 34, k * 34 + 5); reads(0, k * 34 + 8 + k % 20, k * 34 + 9 + k % 20); }   /* leaves of one page */
    unsigned n = 0; for (unsigned l = 0; l < PL; l++) n += want[0][l];
    unsigned got = evict(0);
    check(); CHECK(got == n && n == 480, "60 leaves: %u lines wanted, %u in the snapshot", n, got);
    printf("60 leaves in a page: %u lines read, %u in the snapshot\n", n, got);
    xw_unsnap(&xw[xwi[0] - 1]); out[0] = 0;
    uint32_t snaps = 0, evs = 0;
    for (unsigned it = 0; it < 400000; it++) {
        unsigned p = rnd() % (it >> 14 & 1 ? NP : 6u), op = rnd() % 64;   /* few pages: pieces to spare; many: none left */
        if (op < 52) { if (!out[p]) { unsigned a = rnd() % PL, m = rnd() % 8 ? rnd() % 6 : rnd() % 40; if (a + m >= PL) m = PL - 1 - a; if (rnd() & 1) a &= ~63u; reads(p, a, a + m); } }
        else if (op < 57) { if (!out[p]) { evs++; snaps += evict(p) != 0; } }
        else if (op < 62) { if (out[p]) { if (xwi[p]) xw_unsnap(&xw[xwi[p] - 1]); out[p] = 0; page[p][rnd() % (PL * XL)] ^= 0x55; } }
        else if (xwi[p] && rnd() % 2) { xw_unsnap(&xw[xwi[p] - 1]); xw_drop(&xw[xwi[p] - 1]); memset(want[p], 0, PL); merged[p] = 0; }
        if (it % 64 == 0) check();
    }
    check();
    CHECK(hits > 1000 && split < hits / 20, "%u reads in one range, %u not", hits, split);
    printf("%u evictions, %u with a snapshot; %u reads in one range, %u in more\npeekwant_host: %s\n", evs, snaps, hits, split, bad ? "FAIL" : "PASS");
    return bad != 0;
}
