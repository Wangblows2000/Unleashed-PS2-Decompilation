/* Standalone test ELF for the GS -> PVR backend (src/pvr). Feeds GIF packets through dc_gs_gif_stream():
 *  1. benchmark: N textured STQ Gouraud strip triangles per frame, DMA vs store-queue submission, plus a raw
 *     vertex-write microbenchmark (arena vs direct store queue);
 *  2. test scene (12 cells, GS 640x448 -> PVR 640x480), see docs/PVR.md "Test scene" and tests/pvr/check.py.
 * Serial lines prefixed "PVRTEST:" carry the measurements. */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <arch/timer.h>
#include <dc/sq.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "dc_vu1_ta.h"
#include "pvr_ta.h"
#include "pvrtex.h"
#ifdef HAVE_SVR
#include "svr_data.h"
#endif

KOS_INIT_FLAGS(INIT_DEFAULT);

/* ---------------- GIF packet builder ---------------- */
#define PK_QW 65536
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void giftag(uint32_t nloop, int eop, int pre, uint32_t prim, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | ((uint64_t)eop << 15) | ((uint64_t)pre << 46) | ((uint64_t)(prim & 0x7FF) << 47) |
       ((uint64_t)flg << 58) | ((uint64_t)(nreg & 15) << 60), regs);
}
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }

static uint64_t fb(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static void v_rgba(uint32_t r, uint32_t g, uint32_t b, uint32_t a) { qw(r | ((uint64_t)g << 32), b | ((uint64_t)a << 32)); }
static void v_st(float s, float t, float q) { qw(fb(s) | (fb(t) << 32), fb(q)); }
static void v_uv(float u, float v) { qw((uint32_t)(u * 16) | ((uint64_t)(uint32_t)(v * 16) << 32), 0); }
static void v_xyz(float x, float y, uint32_t z) { qw((uint32_t)((x + 2048) * 16) | ((uint64_t)(uint32_t)((y + 2048) * 16) << 32), z); }

/* GS register values */
enum { PRIM = 0x00, TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14, XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, PRMODE = 0x1B, SCISSOR_1 = 0x40,
       ALPHA_1 = 0x42, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E, BITBLTBUF = 0x50, TRXPOS = 0x51, TRXREG = 0x52, TRXDIR = 0x53 };
#define P_POINT 0
#define P_TRI 3
#define P_STRIP 4
#define P_SPRITE 6
static uint64_t prim(int type, int iip, int tme, int abe, int fst) { return type | iip << 3 | tme << 4 | abe << 6 | fst << 8; }
static uint64_t tex0(uint32_t tbp0, uint32_t tbw, uint32_t psm, uint32_t tw, uint32_t th, uint32_t tcc, uint32_t tfx, uint32_t cbp, uint32_t csa) {
    return tbp0 | (uint64_t)tbw << 14 | (uint64_t)psm << 20 | (uint64_t)tw << 26 | (uint64_t)th << 30 | (uint64_t)tcc << 34 |
           (uint64_t)tfx << 35 | (uint64_t)cbp << 37 | (uint64_t)csa << 56;   /* CPSM CT32, CSM1 */
}
static uint64_t test(int ate, int atst, int aref, int ztst) { return ate | atst << 1 | aref << 4 | 1 << 16 | (uint64_t)ztst << 17; }
static uint64_t alpha(int a, int b, int c, int d, int fix) { return a | b << 2 | c << 4 | d << 6 | (uint64_t)fix << 32; }
#define ZT_ALWAYS 1
#define ZT_GEQUAL 2

/* GS memory map (pages of 8 KiB for FBP/ZBP, 256-byte blocks for TBP/CBP) */
#define FBP_A 0
#define FBP_B 140
#define ZBP 280
#define FBP_OFF 432          /* offscreen 128x128 target: blocks 0x3600.. */
#define TT_UP(dbp, dbw, dpsm, w, h, data, bytes, is_clut, vpsm, vtw, vth, crel) upload(dbp, dbw, dpsm, w, h, data, bytes)
static void upload(uint32_t dbp, uint32_t dbw, uint32_t dpsm, uint32_t w, uint32_t h, const void *data, uint32_t bytes) {
    ad_begin();
    ad(BITBLTBUF, ((uint64_t)dbp << 32) | ((uint64_t)dbw << 48) | ((uint64_t)dpsm << 56));
    ad(TRXPOS, 0); ad(TRXREG, w | ((uint64_t)h << 32)); ad(TRXDIR, 0);
    ad_end();
    uint32_t nq = (bytes + 15) / 16;
    giftag(nq, 1, 0, 0, 2, 0, 0);
    memset(&pk[2 * pq], 0, nq * 16); memcpy(&pk[2 * pq], data, bytes); pq += nq;
    flush();
}
#include "testtex.h"
static void upload_textures(void) { gen_textures(); }

/* ---------------- display ---------------- */
static uint64_t gspriv[0x400];
static void display_init(void) {
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);   /* DISPLAY1: 2560 VCK / 4 = 640 x 448 */
    dc_gs_pvr_priv_write(0x12000080, gspriv);
}
static int cur_buf;
static void present(void) {   /* DISPFB1 = the buffer just drawn: GS double-buffer flip */
    gspriv[0x70 >> 3] = cur_buf ? FBP_B : FBP_A;
    dc_gs_pvr_priv_write(0x12000070, gspriv);
    cur_buf ^= 1;
}
static uint32_t back_fbp(void) { return cur_buf ? FBP_B : FBP_A; }

static void ctx(uint32_t fbp, uint32_t fbw, uint32_t w, uint32_t h) {
    ad(FRAME_1, fbp | ((uint64_t)fbw << 16));
    ad(ZBUF_1, ZBP | (1ull << 24));                                         /* Z24 */
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32));
    ad(SCISSOR_1, ((uint64_t)(w - 1) << 16) | ((uint64_t)(h - 1) << 48));
    ad(PRMODECONT, 1);
    ad(TEX1_1, 0); ad(CLAMP_1, 0);
}
static void sprite_col(float x0, float y0, float x1, float y1, uint32_t r, uint32_t g, uint32_t b, uint32_t a, uint32_t z) {
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 0, 0), 0, 4, 0x5151);
    v_rgba(r, g, b, a); v_xyz(x0, y0, z); v_rgba(r, g, b, a); v_xyz(x1, y1, z);
}
static uint32_t uv_z;                      /* Z of sprite_uv */
static void sprite_uv(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, int abe, uint32_t a) {
    giftag(1, 0, 1, prim(P_SPRITE, 0, 1, abe, 1), 0, 6, 0x531531);
    v_rgba(128, 128, 128, a); v_uv(u0, v0); v_xyz(x0, y0, uv_z);
    v_rgba(128, 128, 128, a); v_uv(u1, v1); v_xyz(x1, y1, uv_z);
}

/* ---------------- test scene ---------------- */
#define CW 160.0f
#define CH (448.0f / 3)
static void cell_xy(int cx, int cy, float *x, float *y) { *x = cx * CW; *y = cy * CH; }

static void draw_offscreen(int pass) {
    ad_begin();
    ctx(FBP_OFF, 2, 128, 128);
    ad(TEST_1, test(0, 0, 0, ZT_ALWAYS));
    ad_end();
    if (pass == 0) {
        sprite_col(0, 0, 128, 128, 20, 20, 90, 128, 0);                    /* clear: dark blue */
        giftag(3, 0, 1, prim(P_TRI, 1, 0, 0, 0), 0, 2, 0x51);              /* gouraud triangle */
        v_rgba(255, 0, 0, 128); v_xyz(8, 120, 0); v_rgba(0, 255, 0, 128); v_xyz(64, 8, 0); v_rgba(255, 255, 255, 128); v_xyz(120, 120, 0);
    } else {
        sprite_col(80, 8, 120, 48, 255, 255, 0, 128, 0);                   /* second pass: yellow square (needs copy of pass 0) */
    }
    flush();
}

static void draw_scene(int frame) {
    uint32_t fbp = back_fbp();
    float x, y;
    ad_begin();
    ctx(fbp, 10, 640, 448);
    ad(TEST_1, test(0, 0, 0, ZT_ALWAYS));
    ad_end();
    sprite_col(0, 0, 640, 448, 40, 40, 40, 128, 0);                       /* clear (Z = 0) */
    flush();
    /* (0,0) Gouraud strip */
    cell_xy(0, 0, &x, &y);
    giftag(4, 0, 1, prim(P_STRIP, 1, 0, 0, 0), 0, 2, 0x51);
    v_rgba(255, 0, 0, 128); v_xyz(x + 10, y + 10, 0); v_rgba(0, 255, 0, 128); v_xyz(x + 150, y + 10, 0);
    v_rgba(0, 0, 255, 128); v_xyz(x + 10, y + CH - 10, 0); v_rgba(255, 255, 0, 128); v_xyz(x + 150, y + CH - 10, 0);
    flush();
    /* (1,0) CT32 texture, UV sprite */
    cell_xy(1, 0, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad_end();
    sprite_uv(x + 16, y + 10, x + 144, y + CH - 10, 0, 0, 64, 64, 0, 128);
#ifdef PVRTEST_PRESSURE
    /* one of 6 extra copies per frame on top (identical image): each is idle 5 frames out of 6 -> evicted and
     * re-converted under the texture budget; the cell must still show the checker */
    ad_begin(); ad(TEX0_1, tex0(T_EV(frame % 6), 1, 0, 6, 6, 1, 0, 0, 0)); ad_end();
    sprite_uv(x + 16, y + 10, x + 144, y + CH - 10, 0, 0, 64, 64, 0, 128);
#endif
    flush();
    /* (2,0) STQ perspective quad (ztest ALWAYS) */
    cell_xy(2, 0, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad_end();
    giftag(4, 0, 1, prim(P_STRIP, 1, 1, 0, 0), 0, 3, 0x521);
    { float qf = 0.25f, qn = 1.0f;   /* far top edge (narrow), near bottom edge (wide); s,t in texture units / 1 */
      v_rgba(128, 128, 128, 128); v_st(0 * qf, 0 * qf, qf); v_xyz(x + 60, y + 10, 0);
      v_rgba(128, 128, 128, 128); v_st(4 * qf, 0 * qf, qf); v_xyz(x + 100, y + 10, 0);
      v_rgba(128, 128, 128, 128); v_st(0 * qn, 4 * qn, qn); v_xyz(x + 5, y + CH - 5, 0);
      v_rgba(128, 128, 128, 128); v_st(4 * qn, 4 * qn, qn); v_xyz(x + 155, y + CH - 5, 0); }
    flush();
    /* (3,0) T8 + 256 CLUT (PSMT8 upload) */
    cell_xy(3, 0, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(T_T8, 1, 0x13, 6, 6, 1, 0, C_T8, 0)); ad_end();
    sprite_uv(x + 16, y + 10, x + 144, y + CH - 10, 0, 0, 64, 64, 0, 128);
#ifdef PVRTEST_PALS
    /* 4 more 256-colour CLUTs in the same frame (6 PAL8 CLUTs with SVR0 > 4 palette banks): later ones are baked */
    for (int k = 0; k < 4; k++) {
        ad_begin(); ad(TEX0_1, tex0(T_T8, 1, 0x13, 6, 6, 1, 0, C_X(k), 0)); ad_end();
        sprite_uv(x + 16, y + 10, x + 144, y + CH - 10, 0, 0, 64, 64, 0, 128);
    }
#endif
    flush();
    /* offscreen pass 0 in the middle of the screen draws (interleaved targets) */
    draw_offscreen(0);
    ad_begin(); ctx(fbp, 10, 640, 448); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad_end(); flush();
    /* (0,1) T4 + 16 CLUT */
    cell_xy(0, 1, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(T_T4, 1, 0x14, 6, 6, 1, 0, C_T4, 0)); ad_end();
    sprite_uv(x + 16, y + 10, x + 144, y + CH - 10, 0, 0, 64, 64, 0, 128);
    flush();
    /* (1,1) blends: opaque grey bar, then 50% red (Cs-Cd)*As+Cd and additive green Cs*FIX+Cd */
    cell_xy(1, 1, &x, &y);
    sprite_col(x + 10, y + 50, x + 150, y + 100, 128, 128, 128, 128, 0);
    ad_begin(); ad(ALPHA_1, alpha(0, 1, 0, 1, 0)); ad_end();
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
    v_rgba(255, 0, 0, 64); v_xyz(x + 20, y + 10, 0); v_rgba(255, 0, 0, 64); v_xyz(x + 75, y + CH - 10, 0);
    ad_begin(); ad(ALPHA_1, alpha(0, 2, 2, 1, 64)); ad_end();
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
    v_rgba(0, 255, 0, 128); v_xyz(x + 85, y + 10, 0); v_rgba(0, 255, 0, 128); v_xyz(x + 140, y + CH - 10, 0);
    flush();
    /* (1,1) right edge: two layers, each with the registers of its context (CTXT from PRMODE, PRMODECONT 0; the tags' PRIM says context 1).
     * Layer 1: the disc texture, Cs * FIX 0x80, whose alpha (1 in the disc, 0 around it) goes to the frame buffer. Layer 2: red, Cs (1 - Ad) + Cd Ad:
     * a green disc in red. Drawn at x + 142 with the game's depth state (GEQUAL, Z written, both layers at one Z), at x + 142, y + 104 without a depth
     * test over a translucent white sprite (its alpha must not count). Between them, y + 56, as the first but layer 2 is red by its own alpha
     * (Cs - Cd) As + Cd, As 0x40: no Ad, so layer 1 goes to the opaque list, magenta corners and all: half red over it. */
    ad_begin(); ad(PRMODECONT, 0); ad(TEX0_1, tex0(T_ALPHA, 1, 0, 5, 5, 1, 0, 0, 0)); ad(ALPHA_1, alpha(0, 2, 2, 2, 128));
    ad(FRAME_1 + 1, fbp | (10ull << 16)); ad(ZBUF_1 + 1, ZBP | (1ull << 24)); ad(XYOFFSET_1 + 1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32));
    ad(SCISSOR_1 + 1, (639ull << 16) | (447ull << 48)); ad(TEST_1 + 1, test(0, 0, 0, ZT_ALWAYS)); ad(ALPHA_1 + 1, alpha(1, 0, 1, 0, 0)); ad_end();
    for (int k = 0; k < 3; k++) {
        const float y0 = y + 8 + 48 * k, y1 = y0 + 40; const uint32_t z = k < 2 ? 4000000 : 0; const uint64_t te = test(0, 0, 0, k < 2 ? ZT_GEQUAL : ZT_ALWAYS);
        uv_z = z;
        ad_begin(); ad(TEST_1, te); ad(TEST_1 + 1, te); ad(ALPHA_1 + 1, k == 1 ? alpha(0, 1, 0, 1, 0) : alpha(1, 0, 1, 0, 0)); ad_end();
        if (k == 2) {
            ad_begin(); ad(ALPHA_1, alpha(0, 1, 0, 1, 0)); ad(PRMODE, prim(0, 0, 0, 1, 0)); ad_end();
            giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
            v_rgba(255, 255, 255, 64); v_xyz(x + 142, y0, 0); v_rgba(255, 255, 255, 64); v_xyz(x + 158, y1, 0);
            ad_begin(); ad(ALPHA_1, alpha(0, 2, 2, 2, 128)); ad_end();
        }
        ad_begin(); ad(PRMODE, prim(0, 0, 1, 1, 1)); ad_end();
        sprite_uv(x + 142, y0, x + 158, y1, 0, 0, 32, 32, 1, 128);
        ad_begin(); ad(PRMODE, prim(0, 0, 0, 1, 0) | 1 << 9); ad_end();
        giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
        v_rgba(255, 0, 0, k == 1 ? 64 : 128); v_xyz(x + 142, y0, z); v_rgba(255, 0, 0, k == 1 ? 64 : 128); v_xyz(x + 158, y1, z);
    }
    uv_z = 0;
    ad_begin(); ad(PRMODECONT, 1); ad_end();
    flush();
    /* (2,1) alpha test GEQUAL 0x40 (punch-through) over a blue background */
    cell_xy(2, 1, &x, &y);
    sprite_col(x + 5, y + 5, x + 155, y + CH - 5, 0, 0, 200, 128, 0);
    ad_begin(); ad(TEX0_1, tex0(T_ALPHA, 1, 0, 5, 5, 1, 0, 0, 0)); ad(TEST_1, test(1, 6, 0x40, ZT_ALWAYS)); ad_end();
    sprite_uv(x + 20, y + 10, x + 140, y + CH - 10, 0, 0, 32, 32, 0, 128);
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad_end();
    flush();
    /* on the blue left of it, red in states that can write no pixel: depth test NEVER, alpha test NEVER with AFAIL KEEP, colour and depth masked, empty scissor.  The
     * VU1 paths' two questions must refuse each (else red with the test back on) */
    for (int k = 0; k < 4; k++) {
        static const uint32_t tag[4] __attribute__((aligned(16))) = { 0x8000u | 32, 0x300E4000u, 0x412u, 0 };
        const float y0 = y + 10 + 32 * k;
        ad_begin(); ad(TEST_1, k == 0 ? test(0, 0, 0, 0) : k == 1 ? test(1, 0, 0, ZT_ALWAYS) : test(0, 0, 0, ZT_ALWAYS));
        if (k == 2) { ad(FRAME_1, fbp | (10ull << 16) | 0xFFFFFFFFull << 32); ad(ZBUF_1, ZBP | (1ull << 24) | 1ull << 32); }
        if (k == 3) ad(SCISSOR_1, 400ull | (300ull << 16) | (447ull << 48));
        ad_end();
        sprite_col(x + 6, y0, x + 18, y0 + 20, 255, 0, 0, 128, 0);
        flush();
        const int off = gs_pvr_vu_off(tag) == 1 && gs_pvr_vu_state(tag) == -1;
        ad_begin(); ctx(fbp, 10, 640, 448); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad_end();
        if (!off) sprite_col(x + 6, y0, x + 18, y0 + 20, 255, 0, 0, 128, 0);
        flush();
    }
    /* (3,1) depth calibration: STQ plane A (Q 1 -> 0.25 left to right) vs non-STQ plane B (Q 0.25 -> 1), GEQUAL.
     * GS Z = 1000 + 8e6 * Q (projective). Correct result: A on the left half, B (orange) on the right half. */
    cell_xy(3, 1, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad_end();
    { float qa0 = 1.0f, qa1 = 0.25f;
      giftag(4, 0, 1, prim(P_STRIP, 1, 1, 0, 0), 0, 3, 0x521);
      v_rgba(128, 128, 128, 128); v_st(0, 0, qa0); v_xyz(x + 5, y + 5, (uint32_t)(1000 + 8e6f * qa0));
      v_rgba(128, 128, 128, 128); v_st(2 * qa1, 0, qa1); v_xyz(x + 155, y + 5, (uint32_t)(1000 + 8e6f * qa1));
      v_rgba(128, 128, 128, 128); v_st(0, 2 * qa0, qa0); v_xyz(x + 5, y + CH - 5, (uint32_t)(1000 + 8e6f * qa0));
      v_rgba(128, 128, 128, 128); v_st(2 * qa1, 2 * qa1, qa1); v_xyz(x + 155, y + CH - 5, (uint32_t)(1000 + 8e6f * qa1));
      giftag(4, 0, 1, prim(P_STRIP, 1, 0, 0, 0), 0, 2, 0x51);
      v_rgba(128, 64, 0, 128); v_xyz(x + 5, y + 5, (uint32_t)(1000 + 8e6f * qa1));
      v_rgba(128, 64, 0, 128); v_xyz(x + 155, y + 5, (uint32_t)(1000 + 8e6f * qa0));
      v_rgba(128, 64, 0, 128); v_xyz(x + 5, y + CH - 5, (uint32_t)(1000 + 8e6f * qa1));
      v_rgba(128, 64, 0, 128); v_xyz(x + 155, y + CH - 5, (uint32_t)(1000 + 8e6f * qa0)); }
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad_end();
    flush();
    /* (0,2) original SVR textures: T8 (left) and T4 (right), CT32-swizzled uploads + CLUT */
    cell_xy(0, 2, &x, &y);
#ifdef HAVE_SVR
    for (int i = 0; i < SVR_COUNT && i < 2; i++) {
        const svr_tex_t *s = &svr_tex[i];
        int tw = 0, th = 0; while ((1 << tw) < s->w) tw++; while ((1 << th) < s->h) th++;
        ad_begin(); ad(TEX0_1, tex0(i ? T_SVR1 : T_SVR0, s->w / 64, s->bits == 8 ? 0x13 : 0x14, tw, th, 1, 0, i ? C_SVR1 : C_SVR0, 0));
        ad(ALPHA_1, alpha(0, 1, 0, 1, 0)); ad_end();
        sprite_uv(x + 2 + 78 * i, y + 30, x + 78 + 78 * i, y + 30 + 76.0f * s->h / s->w, 0, 0, s->w, s->h, 1, 128);
    }
    flush();
#endif
    /* (1,2) offscreen target sampled (left: pass 0), then pass 1 drawn into it (copy + yellow square), sampled (right) */
    cell_xy(1, 2, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(FBP_OFF * 32, 2, 0, 7, 7, 1, 0, 0, 0)); ad_end();
    sprite_uv(x + 4, y + 10, x + 78, y + 84, 0, 0, 128, 128, 0, 128);
    flush();
    draw_offscreen(1);
    ad_begin(); ctx(fbp, 10, 640, 448); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad(TEX0_1, tex0(FBP_OFF * 32, 2, 0, 7, 7, 1, 0, 0, 0)); ad_end();
    sprite_uv(x + 82, y + 10, x + 156, y + 84, 0, 0, 128, 128, 0, 128);
    flush();
    /* (2,2) framebuffer-sourced texture: copy of cell (0,0) (GS pixels 0..160 x 0..149) from the current back buffer */
    cell_xy(2, 2, &x, &y);
    ad_begin(); ad(TEX0_1, tex0(fbp * 32, 10, 0, 8, 8, 1, 0, 0, 0)); ad_end();
    sprite_uv(x, y, x + CW, y + CH, 0, 0, CW, CH, 0, 128);
    flush();
    /* (3,2) 2D layering order: opaque red, translucent blue 50%, opaque green on top (no depth test), yellow on top
     * (depth test, no depth write) */
    cell_xy(3, 2, &x, &y);
    sprite_col(x + 10, y + 10, x + 110, y + 110, 255, 0, 0, 128, 0);
    ad_begin(); ad(ALPHA_1, alpha(0, 1, 0, 1, 0)); ad_end();
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
    v_rgba(0, 0, 255, 64); v_xyz(x + 30, y + 30, 0); v_rgba(0, 0, 255, 64); v_xyz(x + 150, y + 140, 0);
    sprite_col(x + 50, y + 50, x + 130, y + 130, 0, 255, 0, 128, 0);
    /* depth-tested (GEQUAL) opaque yellow without depth write (ZBUF.ZMSK) after the translucent blue: the GS draws it
     * over the blue, so it goes to TR in submission order (order preservation), not to OP under the blue */
    ad_begin(); ad(ZBUF_1, ZBP | (1ull << 24) | (1ull << 32)); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad_end();
    sprite_col(x + 134, y + 118, x + 158, y + 146, 255, 255, 0, 128, (uint32_t)(1000 + 8e6f * 0.5f));
    ad_begin(); ad(ZBUF_1, ZBP | (1ull << 24)); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad_end();
    /* 2D STQ sprite (Q 1, GS Z above everything on the (3,1) calibration line) over a nearer blue plane (Z of Q 1.8,
     * depth write), GEQUAL: the GS draws the green sprite on top (z = Q = 1 put it behind the plane) */
    sprite_col(x + 112, y + 2, x + 158, y + 26, 0, 0, 255, 128, (uint32_t)(1000 + 8e6f * 1.8f));
    ad_begin(); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad_end();
    giftag(2, 0, 1, prim(P_SPRITE, 0, 1, 0, 0), 0, 3, 0x521);
    v_rgba(0, 128, 0, 128); v_st(0, 0, 1.0f); v_xyz(x + 120, y + 6, (uint32_t)(1000 + 8e6f * 2.06f));
    v_rgba(0, 128, 0, 128); v_st(1, 1, 1.0f); v_xyz(x + 150, y + 22, (uint32_t)(1000 + 8e6f * 2.06f));
    /* (1,2) bottom: GS depth state, opaque TR sprites (ABE, alpha 0x80) so both lists keep GS order.
     * Left (the DR HUD case): a blue sprite, ZTST ALWAYS + depth write, at Z 0xFFFFFFFF: the GS stores it clamped to
     * the Z24 maximum 0xFFFFFF; then a green 2D STQ sprite (Q 1) at Z 0xFFFFFF, GEQUAL: equal, the GS draws it.
     * Right: a red sprite with TEST.ZTE 0 (the GS neither tests nor writes Z) at Z 0xFFFFFF, then a green sprite
     * at the Z of Q 0.5, GEQUAL: the Z buffer still holds the clear, the GS draws it. */
    cell_xy(1, 2, &x, &y);
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad_end();
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
    v_rgba(0, 0, 255, 128); v_xyz(x + 4, y + 92, 0xFFFFFFFFu); v_rgba(0, 0, 255, 128); v_xyz(x + 76, y + 144, 0xFFFFFFFFu);
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad_end();
    giftag(2, 0, 1, prim(P_SPRITE, 0, 1, 1, 0), 0, 3, 0x521);
    v_rgba(0, 128, 0, 128); v_st(0, 0, 1.0f); v_xyz(x + 14, y + 100, 0xFFFFFFu);
    v_rgba(0, 128, 0, 128); v_st(1, 1, 1.0f); v_xyz(x + 66, y + 136, 0xFFFFFFu);
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS) & ~(1ull << 16)); ad_end();   /* ZTE 0 */
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
    v_rgba(255, 0, 0, 128); v_xyz(x + 84, y + 92, 0xFFFFFFu); v_rgba(255, 0, 0, 128); v_xyz(x + 156, y + 144, 0xFFFFFFu);
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad_end();
    giftag(1, 0, 1, prim(P_SPRITE, 0, 0, 1, 0), 0, 4, 0x5151);
    v_rgba(0, 255, 0, 128); v_xyz(x + 94, y + 100, (uint32_t)(1000 + 8e6f * 0.5f)); v_rgba(0, 255, 0, 128); v_xyz(x + 146, y + 136, (uint32_t)(1000 + 8e6f * 0.5f));
    ad_begin(); ad(TEST_1, test(0, 0, 0, ZT_ALWAYS)); ad_end();
    flush();
    (void)frame;
}

/* ---------------- benchmark ---------------- */
static int bench_kind;   /* 0 STQ textured + GEQUAL, 1 STQ textured no z test, 2 Gouraud untextured no z test, 3 short STQ strips + per-strip A+D, 4 short STQ strips */
static void build_bench(int ntris) {
    pq = 0;
    ad_begin();
    ctx(back_fbp(), 10, 640, 448);
    ad(TEST_1, test(0, 0, 0, ZT_ALWAYS));
    ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0));
    ad_end();
    sprite_col(0, 0, 640, 448, 0, 0, 0, 128, 0);
    ad_begin(); ad(TEST_1, test(0, 0, 0, bench_kind ? ZT_ALWAYS : ZT_GEQUAL)); ad_end();
    /* kind 3: short strips (8 tris) each preceded by an A+D block re-sending TEX0/TEST (typical game packet shape) */
    int per = bench_kind >= 3 ? 8 : 100, nstrips = (ntris + per - 1) / per;   /* kind 4: short strips without the A+D block */
    float rowh = 448.0f / nstrips;
    for (int s = 0; s < nstrips; s++) {
        int nv = per + 2;
        if (bench_kind == 3) { ad_begin(); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad_end(); }
        if (bench_kind == 2) giftag(nv, 0, 1, prim(P_STRIP, 1, 0, 0, 0), 0, 2, 0x51);
        else giftag(nv, 0, 1, prim(P_STRIP, 1, 1, 0, 0), 0, 3, 0x521);
        float y0 = s * rowh, y1 = y0 + rowh;
        for (int i = 0; i < nv; i++) {
            float xx = (i / 2) * (640.0f / (per / 2 + 1)), yy = (i & 1) ? y1 : y0, q = 0.5f + 0.5f * (float)i / nv;
            v_rgba(64 + (i & 63), 128, 255 - (s & 127), 128);
            if (bench_kind != 2) v_st((i / 2) * 0.25f * q, (i & 1) * q, q);
            v_xyz(xx, yy, (uint32_t)(1000 + 8e6f * q));
        }
    }
}

static uint32_t bench_buf[12288 * 8] __attribute__((aligned(32)));
static void microbench(int n) {
    /* write n 32-byte vertices: (a) RAM arena (MOVCA + 7 stores) + cache write-back, (b) straight into the TA by SQ */
    float x = 0, y = 0;
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < n; i++) {
        uint32_t *d = bench_buf + 8 * i;
        ta_movca(d, PVR_CMD_VERTEX);
        ((float *)d)[1] = x; ((float *)d)[2] = y; ((float *)d)[3] = 0.5f; ((float *)d)[4] = 0; ((float *)d)[5] = 0; d[6] = 0xFFFFFFFF; d[7] = 0;
        x += 1.0f; if (x > 600) { x = 0; y += 1; }
    }
    uint64_t t1 = timer_ns_gettime64();
    dcache_wback_range((uintptr_t)bench_buf, n * 32);
    uint64_t t2 = timer_ns_gettime64();
    /* (b) inside a real scene: OP list opened, vertices pushed by SQ (degenerate 1-pixel strips) */
    pvr_wait_ready();
    pvr_scene_begin();
    pvr_list_begin(PVR_LIST_OP_POLY);
    pvr_poly_cxt_t cx; pvr_poly_hdr_t h; pvr_poly_cxt_col(&cx, PVR_LIST_OP_POLY); pvr_poly_compile(&h, &cx);
    pvr_prim(&h, sizeof h);
    x = 0; y = 0;
    uint64_t t3 = timer_ns_gettime64();
    for (int i = 0; i < n; i++) {
        uint32_t *d = pvr_dr_target();
        d[0] = (i % 3 == 2) ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        ((float *)d)[1] = x; ((float *)d)[2] = y; ((float *)d)[3] = 0.5f; ((float *)d)[4] = 0; ((float *)d)[5] = 0; d[6] = 0xFF202020; d[7] = 0;
        pvr_dr_commit(d);
        x += 1.0f; if (x > 600) { x = 0; y += 1; }
    }
    uint64_t t4 = timer_ns_gettime64();
    pvr_list_finish();
    pvr_scene_finish();
    printf("PVRTEST: micro n=%d arena-write %u us + wback %u us (%.1f ns/vtx) | direct-SQ %u us (%.1f ns/vtx)\n", n,
           (unsigned)((t1 - t0) / 1000), (unsigned)((t2 - t1) / 1000), (double)(t2 - t0) / n,
           (unsigned)((t4 - t3) / 1000), (double)(t4 - t3) / n);
}

/* flycast cost model calibration: ns per instruction for ALU / load / FPU-convert / FDIV / FSRRA loops */
static uint32_t cal_buf[16384] __attribute__((aligned(32)));
static void calibrate(void) {
    const int N = 100000;
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < N; i++) __asm__ __volatile__("add #1,r1\n add #1,r2\n add #1,r3\n add #1,r4\n add #1,r5\n add #1,r6\n add #1,r7\n add #1,r0" ::: "r0","r1","r2","r3","r4","r5","r6","r7");
    uint64_t t1 = timer_ns_gettime64();
    volatile uint32_t acc = 0; const uint32_t *pp = cal_buf;
    for (int i = 0; i < N; i++) { const uint32_t *q = pp + ((i * 8) & 16383); acc += q[0] + q[1] + q[2] + q[3] + q[4] + q[5] + q[6] + q[7]; }
    uint64_t t2 = timer_ns_gettime64();
    float f = 1.5f; volatile float fo;
    for (int i = 0; i < N; i++) { f = f * 1.0001f + 0.5f; f = f * 0.9999f - 0.5f; f = f * 1.0001f + 0.5f; f = f * 0.9999f - 0.5f; }
    fo = f;
    uint64_t t3 = timer_ns_gettime64();
    float g = 3.0f;
    for (int i = 0; i < N; i++) { __asm__ __volatile__("fdiv %0,%0" : "+f"(g)); }
    uint64_t t4 = timer_ns_gettime64();
    for (int i = 0; i < N; i++) { __asm__ __volatile__("fsrra %0" : "+f"(g)); }
    uint64_t t5 = timer_ns_gettime64();
    for (int i = 0; i < 1000; i++) (void)timer_ns_gettime64();
    uint64_t t6 = timer_ns_gettime64();
    fo = g; (void)fo;
    printf("PVRTEST: calib timer_ns_gettime64 %u ns/call\n", (unsigned)((t6 - t5) / 1000));
    printf("PVRTEST: calib per loop iteration (N=%d): 8 ALU %u ns, 8 loads+adds %u ns, 8 FP mul/add %u ns, 1 FDIV %u ns, 1 FSRRA %u ns\n", N,
           (unsigned)((t1 - t0) / N), (unsigned)((t2 - t1) / N), (unsigned)((t3 - t2) / N), (unsigned)((t4 - t3) / N), (unsigned)((t5 - t4) / N));
}

/* Per-tag costs inside one frame: (a) A+D blocks re-sending two registers with unchanged values, (b) 3-vertex STQ
 * strips each with its own tag + PRIM (minimum strip: tag/strip overhead dominates). */
static void tagbench(void) {
    const int N = 300;
    uint64_t ta = 0, tb = 0;
    for (int f = 0; f < 4; f++) {
        build_bench(0);   /* context + clear only */
        flush();
        for (int i = 0; i < N; i++) { ad_begin(); ad(TEX0_1, tex0(T_CHECK, 1, 0, 6, 6, 1, 0, 0, 0)); ad(TEST_1, test(0, 0, 0, ZT_GEQUAL)); ad_end(); }
        uint64_t t0 = timer_ns_gettime64(); flush(); uint64_t t1 = timer_ns_gettime64();
        for (int i = 0; i < N; i++) {
            giftag(3, 0, 1, prim(P_STRIP, 1, 1, 0, 0), 0, 3, 0x521);
            float x = (float)(i % 30) * 20.0f, y = (float)(i / 30) * 40.0f;
            for (int k = 0; k < 3; k++) { v_rgba(128, 128, 128, 128); v_st(k & 1, k >> 1, 1.0f); v_xyz(x + (k & 1) * 16, y + (k >> 1) * 16, 1000 + 8000000); }
        }
        uint64_t t2 = timer_ns_gettime64(); flush(); uint64_t t3 = timer_ns_gettime64();
        present();
        if (f >= 1) { ta += t1 - t0; tb += t3 - t2; }
    }
    printf("PVRTEST: tags: A+D block (tag + 2 unchanged regs) %u ns, 3-vertex strip tag (tag+PRIM+3 STQ vertices) %u ns\n",
           (unsigned)(ta / 3 / N), (unsigned)(tb / 3 / N));
}

static void bench(int ntris, int mode, int frames) {
    ta_mode = mode;
    uint64_t gif = 0, sub = 0, wait = 0, flip = 0; uint32_t bytes = 0, ent = 0, rnd = 0;
    for (int f = 0; f < frames + 2; f++) {
        build_bench(ntris);
        uint64_t t0 = timer_ns_gettime64();
        dc_gs_gif_stream(pk, pq);
        uint64_t t1 = timer_ns_gettime64();
        present();
        uint64_t t2 = timer_ns_gettime64();
        pq = 0;
        if (f < 2) continue;   /* warm-up (texture conversion, first scenes) */
        pvr_stats_t st; pvr_get_stats(&st);
        gif += t1 - t0; flip += t2 - t1; sub += ta_last.submit_ns; wait += ta_last.wait_ns; bytes = ta_last.bytes;
        ent = gs_pvr_stats.entries[0]; rnd += (uint32_t)(st.rnd_last_time / 1000);
    }
    dc_gs_pvr_report();
    printf("PVRTEST: bench tris=%d mode=%s entries=%u bytes=%u | per frame: gif+convert %u us, flip %u us (TA wait %u us, submit %u us), PVR render %u us\n",
           ntris, mode == TA_SUBMIT_DMA ? "DMA" : "SQ", (unsigned)ent, (unsigned)bytes, (unsigned)(gif / frames / 1000), (unsigned)(flip / frames / 1000),
           (unsigned)(wait / frames / 1000), (unsigned)(sub / frames / 1000), (unsigned)(rnd / frames));
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
#ifdef PVRTEST_PACK   /* build-time texture pack of the test's transfers (tests/pvr/dump_xfers.c -> pvrtex.py) */
    extern const uint8_t pvrtest_pack[], pvrtest_pack_end[];
    if (gs_pvr_attach_pack(pvrtest_pack, (uint32_t)(pvrtest_pack_end - pvrtest_pack))) printf("PVRTEST: pack rejected\n");
#endif
    pvr_set_bg_color(0.0f, 0.0f, 0.0f);
    display_init();
    upload_textures();
    printf("PVRTEST: start, PVR VRAM free %lu\n", (unsigned long)pvr_mem_available());
#ifndef PVRTEST_NOBENCH
    calibrate();
    microbench(4000);
    microbench(12000);
    static const int sizes[] = { 2000, 6000, 10000 };
    for (int i = 0; i < 3; i++) { bench(sizes[i], TA_SUBMIT_SQ, 8); bench(sizes[i], TA_SUBMIT_DMA, 8); }
    tagbench();
    for (bench_kind = 1; bench_kind <= 4; bench_kind++) { printf("PVRTEST: kind %d\n", bench_kind); bench(6000, TA_SUBMIT_DMA, 8); }
    bench_kind = 0;
#endif
    ta_mode = TA_SUBMIT_DMA;
#ifdef PVRTEST_PRESSURE
    gs_pvr_set_tex_budget(PVRTEST_PRESSURE);   /* converted-texture cap below the scene's 40960 B: LRU eviction every frame */
    printf("PVRTEST: pressure run, texture budget %u B\n", (unsigned)PVRTEST_PRESSURE);
#endif
    for (int frame = 0;; frame++) {
        uint64_t t0 = timer_ns_gettime64();
        draw_scene(frame);
        uint64_t t1 = timer_ns_gettime64();
        present();
        uint64_t t2 = timer_ns_gettime64();
        if (frame == 2 || frame == 60) {
            gs_pvr_vram_t u; gs_pvr_vram_usage(&u); float za, zb; int zok; gs_pvr_zfit(&za, &zb, &zok);
            pvr_stats_t st; pvr_get_stats(&st);
            printf("PVRTEST: scene frame %d: gif %u us flip %u us (TA wait %u submit %u) scenes %u entries op %u pt %u tr %u xfers %u | "
                   "VRAM tex %u rtt %u deferred %u free %u pal-units %u | zfit ok=%d a=%.1f b=%.1f | PVR render %u us\n",
                   frame, (unsigned)((t1 - t0) / 1000), (unsigned)((t2 - t1) / 1000), (unsigned)(ta_last.wait_ns / 1000),
                   (unsigned)(ta_last.submit_ns / 1000), (unsigned)gs_pvr_stats.scenes, (unsigned)gs_pvr_stats.entries[0], (unsigned)gs_pvr_stats.entries[1],
                   (unsigned)gs_pvr_stats.entries[2], (unsigned)ta_last.xfers, (unsigned)u.tex, (unsigned)u.rtt, (unsigned)u.deferred, (unsigned)u.free,
                   (unsigned)u.pal_units_used, zok, (double)za, (double)zb,
                   (unsigned)(st.rnd_last_time / 1000));
            dc_gs_pvr_report();
            const gs_pvr_tex_stats_t *T = &gs_pvr_tex_stats;
            printf("PVRTEST: pvrtex frame %d: xfers %u (%u B) hash %u ns/KiB | tex %u clut %u | native upload %u (%u B) %u us avg, dma %u sq %u | "
                   "MISS %u (view %u clut %u) pal steal %u full %u\n",
                   frame, (unsigned)T->xfers, (unsigned)T->xfer_bytes, (unsigned)(T->xfer_bytes ? T->hash_ns * 1024 / T->xfer_bytes : 0),
                   (unsigned)T->tex_hit, (unsigned)T->clut_hit, (unsigned)T->tex_hit, (unsigned)T->upload_bytes,
                   (unsigned)(T->tex_hit ? T->upload_ns / T->tex_hit / 1000 : 0), (unsigned)T->dma, (unsigned)T->sq,
                   (unsigned)T->miss, (unsigned)T->miss_view, (unsigned)T->miss_clut, (unsigned)T->pal_steal, (unsigned)T->pal_full);
        }
        if (frame == 61) printf("PVRTEST: scene ready\n");
    }
    return 0;
}
