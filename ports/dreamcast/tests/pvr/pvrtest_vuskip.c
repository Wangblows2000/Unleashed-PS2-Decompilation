/* gs_pvr_vu_skip equivalence (src/platform/dc_vu1_ta.h): a triangle-strip packet whose every triangle is ADC, with
 * every Q inside the depth-fit extremes, sent through the GS parser (even frames) and handed to gs_pvr_vu_skip (odd
 * frames, same random sequence), each followed by a probe sprite that takes colour, ST / Q and fog from the GS vertex
 * registers the packet leaves. The TA pool words of the frame (every 32-byte entry, list order) are hashed before the
 * flip: "PVRSKIP: pair N ... equal" for every pair, and the report lines after each frame give the counters (the
 * parser's frame and the skip's frame add the same prims / verts / off-target / zfit; "fast" is a path statistic
 * and differs: skip counts every vertex, as the direct path does).
 *   OUT=build-pvr/run_vuskip WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_vuskip.elf 200 'PVRSKIP: done' */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"
#include "pvrtex.h"
#include "dc_vu1_ta.h"

KOS_INIT_FLAGS(INIT_DEFAULT);
#define PK_QW 4096
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void giftag(uint32_t nloop, int eop, int pre, uint32_t prim, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | ((uint64_t)eop << 15) | ((uint64_t)pre << 46) | ((uint64_t)(prim & 0x7FF) << 47) | ((uint64_t)flg << 58) |
       ((uint64_t)(nreg & 15) << 60), regs);
}
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }
static uint32_t rs;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t rn(uint32_t n) { return rnd() % n; }
enum { TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14, XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, ALPHA_1 = 0x42,
       TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E, BITBLTBUF = 0x50, TRXPOS = 0x51, TRXREG = 0x52, TRXDIR = 0x53 };
#define TBP 14336
static uint32_t tex[16 * 16];
static uint64_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
/* one ST RGBAQ XYZF2 vertex; Z = 1000 + 4e6 Q (one perspective mapping) */
static void vertex(float q, int adc) {
    qw(fbits(rn(1000) * 0.001f * q) | (fbits(rn(1000) * 0.001f * q) << 32), fbits(q));
    qw(rn(256) | ((uint64_t)rn(256) << 32), rn(256) | ((uint64_t)rn(256) << 32));
    uint64_t lo = ((2048 * 16 + rn(640 * 16)) & 0xFFFF) | ((uint64_t)((2048 * 16 + rn(448 * 16)) & 0xFFFF) << 32);
    qw(lo, ((uint64_t)(uint32_t)(1000.0f + 4.0e6f * q) << 4) | ((uint64_t)rn(256) << 36) | ((uint64_t)adc << 47));
}
static uint32_t hash_lists(uint32_t *n) {
    uint32_t h = 2166136261u;
    for (int l = 0; l < TA_NLISTS; l++) {
        n[l] = ta_cnt[l];
        for (uint32_t i = 0; i < ta_cnt[l]; i++) { const uint32_t *e = ta_entry(l, i); for (int k = 0; k < 8; k++) h = (h ^ e[k]) * 16777619u; }
    }
    return h;
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    extern const uint8_t adc_pack[], adc_pack_end[];
    if (gs_pvr_attach_pack(adc_pack, (uint32_t)(adc_pack_end - adc_pack))) printf("PVRSKIP: pack rejected\n");
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    for (int i = 0; i < 256; i++) tex[i] = 0x80000000u | (i * 0x010203u);
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)TBP << 32) | (1ull << 48)); ad(TRXPOS, 0); ad(TRXREG, 16 | (16ull << 32)); ad(TRXDIR, 0);
    ad_end();
    giftag(64, 1, 0, 0, 2, 0, 0);
    memcpy(&pk[2 * pq], tex, sizeof tex); pq += 64;
    flush();
    uint32_t hA = 0, nA[3] = { 0, 0, 0 }, bad = 0, skips = 0;
    for (int frame = 0; frame < 24; frame++) {
        const int skip = frame & 1;
        rs = 777u + (uint32_t)(frame / 2) * 7919u;
        ad_begin();
        ad(FRAME_1, 0 | (10ull << 16)); ad(ZBUF_1, 280 | (1ull << 24));
        ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(SCISSOR_1, (639ull << 16) | (447ull << 48));
        ad(PRMODECONT, 1); ad(TEX1_1, 0); ad(CLAMP_1, 0);
        ad(TEX0_1, TBP | (1ull << 14) | (4ull << 26) | (4ull << 30) | (1ull << 34));
        ad(TEST_1, (1ull << 16) | (2ull << 17)); ad(ALPHA_1, 0x44);
        ad_end();
        flush();
        /* the fit's extremes: a drawn strip with Q from 0.25 to 2.25 */
        giftag(12, 1, 1, 4 | 1 << 3 | 1 << 4, 0, 3, 0x412);
        for (int i = 0; i < 12; i++) vertex(i == 3 ? 0.25f : i == 7 ? 2.25f : 0.5f + rn(1000) * 0.001f, 0);
        flush();
        for (int s = 0; s < 40; s++) {
            if (rn(3) == 0) {   /* a state change before the packet (the state is then built at the packet) */
                ad_begin();
                if (rn(2)) ad(ALPHA_1, rn(2) ? 0x44 : 0x48); else ad(TEST_1, (1ull << 16) | ((uint64_t)(2 + rn(2)) << 17));
                ad_end();
                flush();
            }
            const int tme = rn(4) != 0;
            const uint64_t pr = 4 | 1 << 3 | tme << 4 | (uint64_t)rn(2) << 6 | (uint64_t)rn(2) << 5;   /* strip, IIP, TME, ABE, FGE */
            if (rn(3) == 0) {   /* a drawn strip with the same PRIM first: the packet then meets a clean state, its header in */
                giftag(6, 1, 1, pr, 0, 3, 0x412);
                for (int i = 0; i < 6; i++) vertex(0.5f + rn(1000) * 0.001f, 0);
                flush();
            }
            for (int rep = 1 + (int)rn(3); rep; rep--) {   /* 1-3 packets in a row (the later ones: a clean state) */
                const int n = 3 + (int)rn(rn(5) ? 20 : 200);
                giftag(n, 1, 1, pr, 0, 3, 0x412);
                for (int i = 0; i < n; i++) vertex(0.3f + rn(1700) * 0.001f, i >= 2 || rn(2));
                if (!skip) flush();
                else {
                    const uint32_t *t = (const uint32_t *)pk, *v = t + 4 + 12 * (n - 1);
                    const uint32_t rec[8] = { v[1], v[2], v[0], v[10], v[8], v[9],
                                              (v[4] & 255) | (v[5] & 255) << 8 | (v[6] & 255) << 16 | (v[7] & 255) << 24, v[11] };
                    gs_pvr_vu_skip(t, rec, NULL);
                    pq = 0; skips++;
                }
            }
            /* probe: a textured sprite from XYZ2 alone (colour, ST / Q, fog: the registers the packet left) */
            giftag(2, 1, 1, 6 | 1 << 4 | (uint64_t)rn(2) << 5, 0, 1, 0x5);
            for (int k = 0; k < 2; k++)
                qw(((2048 * 16 + rn(640 * 16)) & 0xFFFF) | ((uint64_t)((2048 * 16 + rn(448 * 16)) & 0xFFFF) << 32), rn(1u << 24));
            flush();
        }
        uint32_t n[3], h = hash_lists(n);
        if (!skip) { hA = h; memcpy(nA, n, sizeof nA); }
        else {
            const int eq = h == hA && !memcmp(n, nA, sizeof n);
            bad += !eq;
            printf("PVRSKIP: pair %d op %u pt %u tr %u hash %08x / parser %08x: %s\n", frame / 2, (unsigned)n[0], (unsigned)n[1], (unsigned)n[2],
                   (unsigned)h, (unsigned)hA, eq ? "equal" : "DIFF");
        }
        dc_gs_pvr_flip();
        dc_gs_pvr_report();
    }
    /* orthographic packets (every Q 1) with a depth fit: begin, next and fuse_done leave them to the parser, which takes
     * the depth from Z; the same packet with a second Q value is taken (begin 1, next 1, fuse_done 1) */
    ad_begin(); ad(FRAME_1, 0 | (10ull << 16)); ad(SCISSOR_1, (639ull << 16) | (447ull << 48)); ad_end(); flush();
    giftag(12, 1, 1, 4 | 1 << 3 | 1 << 4, 0, 3, 0x412);
    for (int i = 0; i < 12; i++) vertex(i == 3 ? 0.25f : i == 7 ? 2.25f : 0.5f, 0);
    flush();
    giftag(3, 1, 1, 4 | 1 << 3 | 1 << 4, 0, 3, 0x412); pq = 0;
    uint32_t tag[4]; memcpy(tag, pk, sizeof tag);
    float fa, fb; int fok; gs_pvr_zfit(&fa, &fb, &fok);
    static dc_vu1_ta_t k;
    int r[6];
#define SCAN(q0, q1) (k.npos = 3, k.ndraw = 1, k.amin = 128, k.qlo = (q0), k.qhi = (q1), k.zlo = fa + fb * (q0), k.zhi = fa + fb * (q1), k.pre = 0, k.last = NULL)
    SCAN(1.0f, 1.0f); k.zlo = k.zhi = 1000.0f; r[0] = gs_pvr_vu_begin(tag, &k);
    SCAN(1.0f, 1.5f); r[1] = gs_pvr_vu_begin(tag, &k);                        /* opens a batch (no entries written) */
    SCAN(1.0f, 1.0f); r[2] = gs_pvr_vu_next(tag, &k);
    SCAN(1.0f, 1.0f); r[3] = gs_pvr_vu_fuse_done(&k, 3);
    SCAN(1.0f, 1.5f); r[4] = gs_pvr_vu_fuse_done(&k, 3);
    SCAN(1.0f, 1.5f); r[5] = gs_pvr_vu_next(tag, &k);
    const int ob = !(fok && r[0] == 0 && r[1] == 1 && r[2] == 0 && r[3] == 0 && r[4] == 1 && r[5] == 1);
    bad += ob;
    printf("PVRSKIP: ortho fit %d begin %d (Q spread %d) next %d fuse_done %d (Q spread %d %d): %s\n", fok, r[0], r[1], r[2], r[3], r[4], r[5], ob ? "FAIL" : "ok");
    printf("PVRSKIP: %u packets skipped, %u pairs differ -> %s\n", (unsigned)skips, (unsigned)bad, bad ? "FAIL" : "PASS");
    printf("PVRSKIP: done\n");
    for (;;) thd_sleep(100);
    return 0;
}
