/* Host unit test of the NN mesh registry (src/platform/dc_nnmesh.c): tests/vu1/nntest.sh. TEST ONLY.
 * Synthetic packets of prelit batches (absolute TOP 0x200 / 0x000 alternately, as the game's). dc_sd_table is a
 * checking stub, so what is checked is the registry itself:
 *  - every table entry the runner hands out equals an independent parse (offsets, counts, TOP, format), and its
 *    sphere, decoded from the grid as dc_sd_table decodes it, holds every position of the batch;
 *  - a free over the packet (dc_nnmesh_drop, hook D) drops exactly the packets it touches; other frees none;
 *  - changed content at the same address is stale (signature) and parsed again;
 *  - more packets than the 32 KiB hold: recently used ones stay and still decode right (compaction), new ones are
 *    refused, and after NM_HOT registrations the least recently used make room. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "dc_nnmesh.h"
#include "dc_sd.h"

static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (uint32_t)(rs >> 16); }
static long fails;
#define FAIL(...) do { if (fails++ < 10) { printf("FAIL: " __VA_ARGS__); printf("\n"); } } while (0)

typedef struct { uint32_t off, n, lead, nz, top, col, uv, k, pw, fmt; } ref_t;
#define NPK 400
static struct { uint32_t *w, nwords, nb; ref_t b[40]; } pk[NPK];

static void build(int i, float spread) {
    static uint32_t buf[4096];
    uint32_t p = 0, nb = 1 + rnd() % 30;
    const float cx = (float)(int)(rnd() % 20000) - 10000.0f, cy = (float)(int)(rnd() % 2000) - 1000.0f, cz = (float)(int)(rnd() % 20000) - 10000.0f;
    pk[i].nb = nb;
    for (uint32_t b = 0; b < nb; b++) {
        ref_t *r = &pk[i].b[b];
        const uint32_t n = 3 + rnd() % 24, top = (b & 1) ? 0 : 0x200, uv16 = rnd() % 2;
        r->lead = b ? rnd() % 3 : 0; r->nz = rnd() % 3 == 0 ? rnd() % 4 : 0;
        for (uint32_t k = 0; k < r->lead; k++) buf[p++] = 0;
        r->off = p; r->n = n; r->top = top;
        buf[p++] = 0x01000404u; buf[p++] = 0x6C020000u | top;
        buf[p++] = n; buf[p++] = 0; buf[p++] = 0; buf[p++] = n * 208;
        buf[p++] = 0x8000u | n; buf[p++] = 0x30004000u; buf[p++] = 0x412; buf[p++] = 0;
        buf[p++] = 0x01000103u; buf[p++] = 0x68000000u | n << 16 | (top + 2);
        const float bx = cx + spread * ((float)(rnd() % 2001) - 1000.0f), bz = cz + spread * ((float)(rnd() % 2001) - 1000.0f);
        for (uint32_t v = 0; v < n; v++) {
            float f[3] = { bx + (float)(rnd() % 4000) * 0.01f, cy + (float)(rnd() % 4000) * 0.01f, bz + (float)(rnd() % 4000) * 0.01f };
            memcpy(&buf[p], f, 12); p += 3;
        }
        r->col = p + 1 - r->off;
        buf[p++] = 0x6E004000u | n << 16 | (top + 3);
        for (uint32_t v = 0; v < n; v++) buf[p++] = rnd();
        r->uv = p + 1 - r->off;
        if (uv16) { buf[p++] = 0x65000000u | n << 16 | (top + 4); for (uint32_t v = 0; v < n; v++) buf[p++] = rnd(); }
        else { buf[p++] = 0x64000000u | n << 16 | (top + 4); for (uint32_t v = 0; v < 2 * n; v++) buf[p++] = rnd(); }
        r->fmt = DC_SD_COL_USN | (uv16 ? DC_SD_UV16 : 0);
        r->pw = p - r->off - 6;
        for (uint32_t k = 0; k < r->nz; k++) buf[p++] = 0;
        buf[p++] = 0x17000000u;
        r->k = p - r->off;
    }
    while (p & 3) buf[p++] = 0;
    if (rnd() % 4 == 0) { buf[p++] = 0x11000000u; buf[p++] = 0; buf[p++] = 0; buf[p++] = 0; }   /* a FLUSH after the batches */
    if (!pk[i].w) pk[i].w = aligned_alloc(16, sizeof buf);
    memcpy(pk[i].w, buf, p * 4); pk[i].nwords = p;
}

/* recording stubs */
static int cur; static uint32_t seen, tailw;
uint32_t dc_sd_table(const uint32_t *w, uint32_t nwords, const dc_nnmesh_pk_t *t, uint32_t nb, const float *grid,
                     unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    (void)vifcnt; (void)ubytes; (void)mbytes; (void)cl; (void)wl;
    uint32_t end = 0;
    if (w != pk[cur].w || nwords != pk[cur].nwords || nb != pk[cur].nb) { FAIL("packet %d: table of %u batches, built %u", cur, nb, pk[cur].nb); return nwords; }
    for (uint32_t i = 0; i < nb; i++, t++) {
        const ref_t *r = &pk[cur].b[i];
        const uint32_t n = t->n, fmt = t->fmt & 0x7F, col = 13 + 3 * n, uv = col + n + 1, qe = uv + ((fmt & DC_SD_UV16) ? n : 2 * n);
        if (t->off != r->off || n != r->n || t->lead != r->lead || t->nz != r->nz || t->top != r->top || col != r->col || uv != r->uv
            || qe + t->nz + 1 != r->k || qe - 6 != r->pw || t->fmt != r->fmt)
            FAIL("packet %d batch %u: entry differs (off %u/%u n %u/%u nz %u/%u lead %u/%u top %x/%x fmt %x/%x)", cur, i, t->off, r->off, n, r->n,
                 t->nz, r->nz, t->lead, r->lead, t->top, r->top, t->fmt, r->fmt);
        const float c[3] = { grid[0] + (float)t->q[0] * grid[3], grid[1] + (float)t->q[1] * grid[3], grid[2] + (float)t->q[2] * grid[3] };
        const float rad = t->r == 65535 ? INFINITY : (float)t->r * grid[3];
        const float *P = (const float *)(w + t->off + 12);
        for (uint32_t v = 0; v < n; v++) {
            const double dx = (double)P[3 * v] - c[0], dy = (double)P[3 * v + 1] - c[1], dz = (double)P[3 * v + 2] - c[2];
            if (!(sqrt(dx * dx + dy * dy + dz * dz) <= (double)rad)) { FAIL("packet %d batch %u: vertex %u outside its sphere", cur, i, v); break; }
        }
        if (!(rad < 200.0f)) FAIL("packet %d batch %u: sphere radius %g (positions span 40)", cur, i, (double)rad);
        end = t->off + r->k; seen++;
    }
    tailw += nwords - end;
    return nwords;
}
dc_sd_bound_t dc_sd_bound;
uint32_t dc_vu1_vif1_run(const uint32_t *w, uint32_t nwords, unsigned *vifcnt, unsigned *ubytes, unsigned *mbytes, uint32_t *cl, uint32_t *wl) {
    (void)w; (void)vifcnt; (void)ubytes; (void)mbytes; (void)cl; (void)wl;
    tailw += nwords; return nwords;
}
static int run(int i) {   /* 1: the packet ran from the table and decoded right */
    const dc_nnmesh_t *m = dc_nnmesh_lookup(pk[i].w, pk[i].nwords);
    if (!m) return 0;
    unsigned vc[0x80] = { 0 }, ub = 0, mb = 0; uint32_t cl = 1, wl = 1;
    cur = i; seen = 0;
    const uint32_t k = dc_nnmesh_run(m, pk[i].w, pk[i].nwords, vc, &ub, &mb, &cl, &wl);
    if (k != pk[i].nwords || seen != pk[i].nb) FAIL("packet %d: ran %u of %u words, %u of %u batches", i, k, pk[i].nwords, seen, pk[i].nb);
    return 1;
}

int main(void) {
    for (int i = 0; i < NPK; i++) build(i, i % 3 ? 1.0f : 30.0f);
    /* a few packets: register, run, drop */
    for (int i = 0; i < 20; i++) if (!dc_nnmesh_register(pk[i].w, pk[i].nwords)) FAIL("packet %d not registered", i);
    for (int i = 0; i < 20; i++) if (!run(i)) FAIL("packet %d not found", i);
    dc_nnmesh_drop(pk[3].w + 5, pk[3].w + 6);                              /* a free inside packet 3 */
    dc_nnmesh_drop(pk[7].w - 64, pk[7].w + 1);                             /* a block that ends in packet 7's first word */
    dc_nnmesh_drop(pk[9].w + pk[9].nwords, pk[9].w + pk[9].nwords + 64);   /* just past packet 9: not touched */
    dc_nnmesh_drop(pk[11].w - 64, pk[11].w);                               /* just before packet 11: not touched */
    for (int i = 0; i < 20; i++) if (run(i) != (i != 3 && i != 7)) FAIL("after the frees: packet %d %s", i, i == 3 || i == 7 ? "still there" : "gone");
    if (dc_nnmesh_stats.freed != 2) FAIL("freed %u packets, expected 2", (unsigned)dc_nnmesh_stats.freed);
    /* changed content at the same address */
    build(5, 1.0f);
    if (run(5)) FAIL("stale packet 5 ran from the table");
    if (!dc_nnmesh_register(pk[5].w, pk[5].nwords) || !run(5)) FAIL("packet 5 not parsed again");
    pk[6].w[0] ^= 0x00010000u;                                             /* one sampled word, same size */
    if (run(6) || !dc_nnmesh_stats.stale) FAIL("changed packet 6 not seen as stale");
    pk[6].w[0] ^= 0x00010000u;
    dc_nnmesh_drop((void *)0, (void *)~(uintptr_t)0);
    for (int i = 0; i < 20; i++) if (run(i)) FAIL("after the full drop: packet %d still there", i);
    /* overload: all 400 packets (about 6,000 batches) in turn, three passes like frames over a too large set */
    uint32_t ran[3] = { 0, 0, 0 };
    for (int pass = 0; pass < 3; pass++)
        for (int i = 0; i < NPK; i++) { dc_nnmesh_register(pk[i].w, pk[i].nwords); ran[pass] += run(i); }
    if (ran[0] < 80 || ran[1] < 80 || ran[2] < 80) FAIL("overload: only %u / %u / %u packets ran from the table", ran[0], ran[1], ran[2]);
    /* the same too-large set for 8 more passes: the refused packets are turned away without a parse (one refusal
     * with a parse per packet at most while the table stays full), and the table keeps serving its packets */
    {
        const uint32_t f0 = dc_nnmesh_stats.full, d0 = dc_nnmesh_stats.defer, p0 = dc_nnmesh_stats.parsed;
        uint32_t r = 0;
        for (int pass = 0; pass < 8; pass++) { r = 0; for (int i = 0; i < NPK; i++) { dc_nnmesh_register(pk[i].w, pk[i].nwords); r += run(i); } }
        const uint32_t nf = dc_nnmesh_stats.full - f0, nd = dc_nnmesh_stats.defer - d0, np = dc_nnmesh_stats.parsed - p0;
        printf("nnmesh_reg: 8 steady overload passes (%d registrations): %u parsed, %u refused with a parse, %u without; %u from the table\n",
               8 * NPK, (unsigned)np, (unsigned)nf, (unsigned)nd, (unsigned)r);
        if (nf + np > NPK / 4 || nd < NPK || r < 80) FAIL("steady overload: %u parses for refusals, %u accepted, %u turned away without, %u from the table", (unsigned)nf, (unsigned)np, (unsigned)nd, (unsigned)r);
    }
    /* draw frequency: the last 100 packets are drawn three times per pass, the rest once (600 registrations per
     * pass, all hot). The table must move to the often-drawn ones: draws served from the table rise well above the
     * first-come state, and the steady passes stay free of refusal parses beyond the exchanged packets */
    {
        uint32_t first = 0, last = 0, lastf = 0;
        const uint32_t f0 = dc_nnmesh_stats.full;
        for (int pass = 0; pass < 24; pass++) {
            uint32_t r = 0, rf = 0;
            for (int rep = 0; rep < 3; rep++)
                for (int i = rep ? 300 : 0; i < NPK; i++) { dc_nnmesh_register(pk[i].w, pk[i].nwords); const uint32_t k = run(i); r += k; if (i >= 300) rf += k; }
            if (!pass) first = r;
            last = r; lastf = rf;
        }
        printf("nnmesh_reg: frequency passes: %u of 600 draws from the table in the first pass, %u in the last (%u of the 300 frequent draws); %u refusal parses in 14,400 registrations\n",
               (unsigned)first, (unsigned)last, (unsigned)lastf, (unsigned)(dc_nnmesh_stats.full - f0));
        if (last < first + first / 2 || lastf < 150 || dc_nnmesh_stats.full - f0 > 1500) FAIL("frequency: %u -> %u draws from the table (%u frequent)", (unsigned)first, (unsigned)last, (unsigned)lastf);
    }
    /* the set moves on: the old packets age past NM_HOT and make room (eviction, compaction) */
    uint32_t late = 0;
    for (int pass = 0; pass < 6; pass++) {
        late = 0;
        for (int i = 250; i < NPK; i++) { dc_nnmesh_register(pk[i].w, pk[i].nwords); late += run(i); }
    }
    if (late < 80) FAIL("moved set: only %u of 150 packets from the table in the last pass", late);
    /* a small hot set after the overload: all of it from the table, every pass */
    dc_nnmesh_drop((void *)0, (void *)~(uintptr_t)0);
    for (int pass = 0; pass < 4; pass++) {
        uint32_t r = 0;
        for (int i = 0; i < 60; i++) { dc_nnmesh_register(pk[i].w, pk[i].nwords); r += run(i); }
        if (pass && r != 60) FAIL("hot set pass %d: %u of 60 packets from the table", pass, r);
    }
    if (!dc_nnmesh_stats.full || !dc_nnmesh_stats.evict || !dc_nnmesh_stats.compact) FAIL("overload: refused %u evicted %u compactions %u",
        (unsigned)dc_nnmesh_stats.full, (unsigned)dc_nnmesh_stats.evict, (unsigned)dc_nnmesh_stats.compact);
    dc_nnmesh_report();
    printf("nnmesh_reg: overload passes ran %u / %u / %u of %d packets from the table; tail words %u\n", ran[0], ran[1], ran[2], NPK, tailw);
    if (fails) { printf("nnmesh_reg: FAIL (%ld)\n", fails); return 1; }
    printf("nnmesh_reg: PASS\n");
    return 0;
}
