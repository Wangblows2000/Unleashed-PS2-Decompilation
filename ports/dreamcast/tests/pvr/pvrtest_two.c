/* gs_pvr_vu_mark / vu_two / vu_two_grow / vu_two_end (src/platform/dc_vu1_ta.h): two states' strips written in turn, batch by batch (odd frames), against the same strips one
 * state after the other (even frames, same random sequence).  Both in the translucent list, or opaque and translucent; runs of 1..1400 entries, a third of them ended early.
 * Compared before the flip: every entry of the lists, their counts, the chunks in use, ta_less and the far ranges: "PVRTWO: pair N ... equal".
 *   OUT=build-pvr/run_two WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_two.elf 200 'PVRTWO: done' */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"
#include "dc_vu1_ta.h"

KOS_INIT_FLAGS(INIT_DEFAULT);
static uint64_t pk[2 * 64] __attribute__((aligned(32)));
static uint32_t pq, ad_n;
static void ad_begin(void) { pq = 1; ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { pk[2 * pq] = v; pk[2 * pq + 1] = reg; pq++; ad_n++; }
static void ad_end(void) { pk[0] = ad_n | (1ull << 60); pk[1] = 0xE; dc_gs_gif_stream(pk, pq); }
enum { XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, ALPHA_1 = 0x42, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E };
static uint32_t rs;
static uint32_t rn(uint32_t n) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs % n; }
static dc_vu1_ta_t k;
static const float lastv[12];
/* the entries of batch b of state s: n vertices */
static void batch(uint32_t *d, uint32_t n, uint32_t s, uint32_t b) {
    for (uint32_t i = 0; i < n; i++, d += 8) {
        d[0] = i == n - 1 ? 0xF0000000u : 0xE0000000u;
        for (int j = 1; j < 3; j++) { const float f = 10.0f + (float)((b * 37 + i * 11 * (uint32_t)j) % 400); memcpy(&d[j], &f, 4); }
        { const float f = 0.25f; memcpy(&d[3], &f, 4); }
        d[4] = d[5] = 0; d[6] = 0xFF000000u | s << 20 | b << 8 | i; d[7] = 0;
    }
}
static uint32_t tmp[8 * 32];
static void put(uint32_t n, uint32_t s, uint32_t b) {
    if (k.d + 8 * n <= k.dend) { batch(k.d, n, s, b); k.d += 8 * n; return; }
    batch(tmp, n, s, b);
    const uint32_t m = (uint32_t)(k.dend - k.d);
    memcpy(k.d, tmp, 4 * m); k.d = k.dend; gs_pvr_vu_grow(&k); memcpy(k.d, tmp + m, 4 * (8 * n - m)); k.d += 8 * n - m;
}
static void state(uint32_t s, uint32_t same, uint32_t *tag, uint32_t clip) {
    ad_begin(); ad(ALPHA_1, s ? 0x48 : 0x44); ad(SCISSOR_1, clip ? (400ull << 16) | (300ull << 48) : (639ull << 16) | (447ull << 48)); ad_end();
    tag[0] = 0x8000u | 26; tag[1] = 0x30000000u | 1u << 14 | (4u | 1u << 3 | (uint32_t)(s || same) << 6) << 15; tag[2] = 0x412; tag[3] = 0;
}
static uint32_t lost;
static int open_(const uint32_t *tag) {
    const int st = gs_pvr_vu_state(tag);
    if (st <= 0 || !gs_pvr_vu_open(tag, &k, st)) { lost++; return 0; }
    k.pre = 0; k.last = NULL; k.ntri = 0;
    return 1;
}
static void close_(uint32_t ne) {
    k.pre = 3; k.last = k.d - 8; k.nput = ne; if (ne) ta_far(k.less, k.d, ne, 1);
    gs_pvr_vu_end(&k, (const uint32_t *)lastv, 1);
}
/* the words of an entry that the chip reads: a polygon header with packed colours has four, the rest is whatever lay there */
static int words(const uint32_t *e) { return e[0] >> 29 == 4 && !(e[0] >> 4 & 3) ? 4 : 8; }
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    static uint8_t ns[1500];
    uint32_t hA = 0, uA = 0, nA[3] = { 0 }, bad = 0, early = 0, runs[2] = { 0, 0 }, cut = 0;
    for (int frame = 0; frame < 80; frame++) {
        const int two = frame & 1;
        rs = 4242u + (uint32_t)(frame / 2) * 7919u;
        ad_begin();
        ad(FRAME_1, 0 | (10ull << 16)); ad(ZBUF_1, 280 | (1ull << 24)); ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32));
        ad(PRMODECONT, 1); ad(TEST_1, (1ull << 16) | (2ull << 17));
        ad_end();
        uint32_t left = 3300;
        while (left > 60) {
            const uint32_t same = rn(2), clip = rn(4) == 0; uint32_t nv = 0, nb = 0, tag[4], want = 1 + rn(rn(3) ? 300 : 1400);
            if (2 * want > left - 40) want = (left - 40) / 2;
            while (nv < want) { ns[nb] = (uint8_t)(3 + rn(24)); nv += ns[nb++]; }
            const uint32_t to = rn(3) ? nb : rn(nb + 1);
            uint32_t ne = 0;
            left = left > 2 * nv + 40 ? left - 2 * nv - 40 : 0;
            early += to < nb; runs[same]++;
            for (uint32_t i = 0; i < to; i++) ne += ns[i];
            if (!two) {
                for (uint32_t s = 0; s < 2; s++) {
                    state(s, same, tag, clip);
                    if (!open_(tag)) continue;
                    for (uint32_t i = 0; i < to; i++) put(ns[i], s, i);
                    if (ne) close_(ne); else gs_pvr_vu_cancel();
                }
                continue;
            }
            dc_vu1_mark_t m; dc_vu1_out_t o;
            for (int t = 0; t < 2; t++) {
                state(0, same, tag, clip);
                if (!open_(tag)) break;
                if (!gs_pvr_vu_mark(&m, 128)) { lost++; break; }
                gs_pvr_vu_cancel();
                state(1, same, tag, clip);
                if (!open_(tag)) break;
                if (!gs_pvr_vu_two(&o, &m, &k, 128, nv)) { cut++; gs_pvr_vu_cancel(); continue; }
                for (uint32_t i = 0; i < to; i++) {
                    const uint32_t n = ns[i];
                    if (o.d + 8 * n <= o.dend) { batch(o.d, n, 0, i); o.d += 8 * n; }
                    else {
                        const uint32_t x = (uint32_t)(o.dend - o.d);
                        batch(tmp, n, 0, i); memcpy(o.d, tmp, 4 * x); o.d = o.dend; gs_pvr_vu_two_grow(&o); memcpy(o.d, tmp + x, 4 * (8 * n - x)); o.d += 8 * n - x;
                    }
                    put(n, 1, i);
                }
                gs_pvr_vu_two_end(&o, &k, 3);
                if (ne) close_(ne); else gs_pvr_vu_cancel();
                break;
            }
        }
        uint32_t h = 2166136261u;
        for (int l = 0; l < TA_NLISTS; l++) {
            for (uint32_t i = 0; i < ta_cnt[l]; i++) { const uint32_t *e = ta_entry(l, i); const int w = words(e); for (int j = 0; j < w; j++) h = (h ^ e[j]) * 16777619u; }
            for (uint32_t i = 0; i < ta_farn[l]; i++) h = ((h ^ ta_farr[l][i][0]) * 16777619u ^ ta_farr[l][i][1]) * 16777619u;
            h = (h ^ ta_less[l]) * 16777619u;
        }
        static uint32_t was[TA_NLISTS][3400][8]; static uint32_t wf[TA_NLISTS][3];
        for (int l = 0; l < TA_NLISTS; l++) {                     /* where they differ first */
            uint32_t said = 0;
            const uint32_t t[3] = { ta_farn[l], ta_less[l], ta_farn[l] ? (uint32_t)ta_farr[l][0][0] << 16 | ta_farr[l][0][1] : 0 };
            for (int j = 0; j < 3; j++) { if (two && wf[l][j] != t[j]) printf("PVRTWO: list %d far n / less / first: %lx, was %lx\n", l, (unsigned long)t[j], (unsigned long)wf[l][j]); wf[l][j] = t[j]; }
            for (uint32_t i = 0; i < ta_cnt[l] && i < 3400; i++) for (int j = 0; j < words(ta_entry(l, i)); j++) {
                const uint32_t x = ta_entry(l, i)[j];
                if (two && was[l][i][j] != x && said++ < 4) printf("PVRTWO: list %d entry %lu word %d: %08lx, was %08lx\n", l, (unsigned long)i, j, (unsigned long)x, (unsigned long)was[l][i][j]);
                was[l][i][j] = x;
            }
        }
        const uint32_t u = ta_used - ta_nfree;
        if (!two) { hA = h; uA = u; memcpy(nA, ta_cnt, sizeof nA); }
        else {
            const int eq = h == hA && u == uA && !memcmp(nA, ta_cnt, sizeof nA);
            bad += !eq;
            printf("PVRTWO: pair %d op %u tr %u chunks %u / %u hash %08x / %08x: %s\n", frame / 2, (unsigned)ta_cnt[0], (unsigned)ta_cnt[TA_TR], (unsigned)u, (unsigned)uA, (unsigned)h, (unsigned)hA, eq ? "equal" : "DIFF");
        }
        dc_gs_pvr_flip();
    }
    printf("PVRTWO: done: runs of two lists %u, of one %u, ended early %u, refused %u, lost %u: %s\n", (unsigned)runs[0], (unsigned)runs[1], (unsigned)early, (unsigned)cut, (unsigned)lost,
           bad || lost || cut || !runs[0] || !runs[1] || !early ? "FAIL" : "PASS");
    for (;;) thd_sleep(100);
    return 0;
}
