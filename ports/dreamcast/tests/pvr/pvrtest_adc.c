/* ADC equivalence test for the GS -> PVR backend (src/pvr): random triangle strips with random ADC patterns (single
 * ADC vertices, runs, ADC among a strip's first vertices), every fast-path register layout (untextured, STQ, STQ + FOG,
 * UV, XYZF2, untextured with ST registers, a generic layout), strips continued across GIF tags, GIF packets cut at
 * random quadwords, state changes while a strip restart is pending. Per frame the TA lists (OP / PT / TR, every
 * 32-byte entry in list order) are hashed before the flip and printed as "PVRADC: frame ...". Sprites too: runs of
 * pairs in every layout with ADC (the sprite fast path against emit_sprite). Every build must print
 * the same lines:
 *   pvrtest_adc.elf       the shipping vertex paths
 *   pvrtest_adc_c8.elf    same with 8-entry pool chunks (room ends inside strips and restart prefixes)
 * The reference, tests/pvr/adc_ref.txt, is the generic path's output (vertex_kick only), recorded when the fast path
 * could still be compiled out. The one texture comes from a build-time pack (dump_xfers adc -> pvrtex.py). */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"
#include "pvrtex.h"

KOS_INIT_FLAGS(INIT_DEFAULT);

#define PK_QW 32768
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void giftag(uint32_t nloop, int pre, uint32_t prim, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | ((uint64_t)pre << 46) | ((uint64_t)(prim & 0x7FF) << 47) | ((uint64_t)flg << 58) |
       ((uint64_t)(nreg & 15) << 60), regs);
}
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }

static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t rn(uint32_t n) { return rnd() % n; }

/* send the packet in random pieces (a piece may end anywhere inside a tag) */
static void flush_cut(void) {
    uint32_t o = 0;
    while (o < pq) {
        uint32_t n = rn(4) ? pq - o : 1 + rn(pq - o);
        dc_gs_gif_stream(&pk[2 * o], n); o += n;
    }
    pq = 0;
}

enum { PRIM = 0x00, TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14, XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40,
       ALPHA_1 = 0x42, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E, BITBLTBUF = 0x50, TRXPOS = 0x51, TRXREG = 0x52, TRXDIR = 0x53 };
static uint64_t gspriv[0x400];
#define FBP_A 0
#define FBP_B 140
#define ZBP 280
#define TBP 14336
static uint32_t tex[16 * 16];
static void upload_tex(void) {
    for (int i = 0; i < 256; i++) tex[i] = 0x80000000u | (i * 0x010203u);
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)TBP << 32) | (1ull << 48)); ad(TRXPOS, 0); ad(TRXREG, 16 | (16ull << 32)); ad(TRXDIR, 0);
    ad_end();
    giftag(64, 0, 0, 2, 0, 0);
    memcpy(&pk[2 * pq], tex, sizeof tex); pq += 64;
    flush_cut();
}
static void ctx(uint32_t fbp) {
    ad_begin();
    ad(FRAME_1, fbp | (10ull << 16));
    ad(ZBUF_1, ZBP | (1ull << 24));
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32));
    ad(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad(PRMODECONT, 1); ad(TEX1_1, 0); ad(CLAMP_1, 0);
    ad(TEX0_1, TBP | (1ull << 14) | (4ull << 26) | (4ull << 30) | (1ull << 34));
    ad(TEST_1, (1ull << 16) | (2ull << 17));   /* ZTE, GEQUAL */
    ad(ALPHA_1, 0x44);
    ad_end();
}

/* register layouts: regs nibbles (first register lowest), nreg, textured, fst */
static const struct { uint64_t regs; int nreg, tme, fst; } lay[] = {
    { 0x51, 2, 0, 0 },      /* RGBAQ, XYZ2 */
    { 0x41, 2, 0, 0 },      /* RGBAQ, XYZF2 */
    { 0x521, 3, 1, 0 },     /* RGBAQ, ST, XYZ2 */
    { 0x512, 3, 1, 0 },     /* ST, RGBAQ, XYZ2 */
    { 0x412, 3, 1, 0 },     /* ST, RGBAQ, XYZF2 */
    { 0x531, 3, 1, 1 },     /* RGBAQ, UV, XYZ2 */
    { 0x5A12, 4, 1, 0 },    /* ST, RGBAQ, FOG, XYZ2 */
    { 0x4A13, 4, 1, 1 },    /* UV, RGBAQ, FOG, XYZF2: generic layout function */
    { 0x412, 3, 0, 0 },     /* ST, RGBAQ, XYZF2 untextured (TME 0: mode 0 with ST registers, the VU1 mesh layout) */
    { 0x521, 3, 0, 0 },     /* RGBAQ, ST, XYZ2 untextured */
    { 0x5A12, 4, 0, 0 },    /* ST, RGBAQ, FOG, XYZ2 untextured (generic layout function) */
};
#define NLAY (sizeof lay / sizeof lay[0])
static uint64_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

/* STQ vertices: Z = 1000 + 4e6 * Q (one perspective mapping, as real data), so the per-frame depth fit is the same
 * whether it is updated per vertex (generic path) or per batch (fast path); otherwise Z is random */
static float last_q;
static void vertex(int L, int adc) {
    int stq = lay[L].tme && !lay[L].fst;
    for (int k = 0; k < lay[L].nreg; k++) {
        unsigned r = (lay[L].regs >> (4 * k)) & 15;
        switch (r) {
        case 1: qw(rn(256) | ((uint64_t)rn(256) << 32), rn(256) | ((uint64_t)rn(256) << 32)); break;
        case 2: { float q = 0.25f + rn(1000) * 0.002f; last_q = q; qw(fbits(rn(1000) * 0.001f * q) | (fbits(rn(1000) * 0.001f * q) << 32), fbits(q)); } break;
        case 3: qw(rn(256) | ((uint64_t)rn(256) << 32), 0); break;
        case 0xA: qw(0, (uint64_t)rn(256) << 36); break;
        case 4: case 5: {
            uint64_t lo = ((2048 * 16 + rn(640 * 16)) & 0xFFFF) | ((uint64_t)((2048 * 16 + rn(448 * 16)) & 0xFFFF) << 32);
            uint32_t z = stq ? (uint32_t)(1000.0f + 4.0e6f * last_q) : rn(1u << 24);
            uint64_t hi = r == 5 ? z : ((uint64_t)z << 4) | ((uint64_t)rn(256) << 36);
            qw(lo, hi | ((uint64_t)adc << 47));
        } break;
        }
    }
}
/* ADC pattern modes: 0 none, 1 sparse, 2 dense, 3 runs, 4 ADC allowed on the first vertices too */
static int adc_of(int mode, int i, int *run) {
    if (*run) { (*run)--; return 1; }
    switch (mode) {
    case 1: return i >= 3 && rn(10) == 0;
    case 2: return i >= 3 && rn(2) == 0;
    case 3: if (i >= 3 && rn(12) == 0) { *run = rn(6); return 1; } return 0;
    case 4: return rn(3) == 0;
    }
    return 0;
}
static uint32_t hash_lists(uint32_t *n) {
    uint32_t h = 2166136261u;
    for (int l = 0; l < TA_NLISTS; l++) {
        n[l] = ta_cnt[l];
        for (uint32_t i = 0; i < ta_cnt[l]; i++) { const uint32_t *e = ta_entry(l, i); for (int k = 0; k < (e[0] >> 29 == 4 ? 4 : 8); k++) h = (h ^ e[k]) * 16777619u; }   /* a header's words 4-7: not written, not read by the TA */
    }
    return h;
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    extern const uint8_t adc_pack[], adc_pack_end[];
    if (gs_pvr_attach_pack(adc_pack, (uint32_t)(adc_pack_end - adc_pack))) printf("PVRADC: pack rejected\n");
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    upload_tex();
    int cur_buf = 0;
    for (int frame = 0; frame < 24; frame++) {
        ctx(cur_buf ? FBP_B : FBP_A);
        flush_cut();
        uint32_t nv = 0;
        for (int s = 0; s < 48 && nv < 2400; s++) {
            int L = rn(NLAY), mode = frame < 4 ? frame : (int)rn(5), len = 3 + rn(rn(4) ? 40 : 300), run = 0;
            nv += len;
            if (rn(6) == 0) {   /* state change: alpha blend (TR list) or a different ZTST */
                ad_begin();
                if (rn(2)) ad(ALPHA_1, rn(2) ? 0x44 : 0x48); else ad(TEST_1, (1ull << 16) | ((uint64_t)(2 + rn(2)) << 17));
                ad_end();
            }
            uint64_t pr = 4 | 1 << 3 | lay[L].tme << 4 | lay[L].fst << 8 | (uint64_t)rn(2) << 6;   /* strip, IIP, TME, ABE */
            /* the strip in 1..3 tags; tags after the first keep the GS vertex queue (no PRE, no PRIM write) */
            int left = len, first = 1;
            while (left) {
                int n = rn(3) ? left : 1 + (int)rn(left);
                giftag(n, first, pr, 0, lay[L].nreg, lay[L].regs);
                for (int i = 0; i < n; i++) vertex(L, adc_of(mode, len - left + i, &run));
                left -= n; first = 0;
                if (left && rn(4) == 0) {   /* a register write between the tags (a changed value ends the PVR strip) */
                    ad_begin(); ad(ALPHA_1, rn(2) ? 0x44 : 0x48); ad_end();
                }
            }
            flush_cut();
        }
        for (int s = 0; s < 16; s++) {   /* sprites: runs of pairs in 1..3 tags (a tag may end between a pair's vertices),
                                          * every layout, ADC on random vertices, depth test ALWAYS (clear-piece candidates
                                          * when untextured and opaque) / GEQUAL / GREATER */
            int L = rn(NLAY), ns = 1 + (int)rn(rn(4) ? 8 : 40);
            if (rn(3) == 0) { ad_begin(); ad(TEST_1, (1ull << 16) | ((uint64_t)(1 + rn(3)) << 17)); ad_end(); }
            uint64_t pr = 6 | lay[L].tme << 4 | lay[L].fst << 8 | (uint64_t)rn(2) << 6;   /* sprite, TME, ABE */
            int left = 2 * ns, first = 1;
            while (left) {
                int n = rn(3) ? left : 1 + (int)rn(left);
                giftag(n, first, pr, 0, lay[L].nreg, lay[L].regs);
                for (int i = 0; i < n; i++) vertex(L, rn(8) == 0);
                left -= n; first = 0;
            }
            flush_cut();
        }
        uint32_t n[3], h = hash_lists(n);
        printf("PVRADC: frame %d op %u pt %u tr %u hash %08x flushes %u ovf %u\n", frame, (unsigned)n[0], (unsigned)n[1],
               (unsigned)n[2], (unsigned)h, (unsigned)ta_cur.flushes, (unsigned)ta_ovf);
        gspriv[0x70 >> 3] = cur_buf ? FBP_B : FBP_A;
        dc_gs_pvr_priv_write(0x12000070, gspriv);
        cur_buf ^= 1;
    }
    dc_gs_pvr_report();
    printf("PVRADC: done\n");
    for (;;) thd_sleep(100);
    return 0;
}
