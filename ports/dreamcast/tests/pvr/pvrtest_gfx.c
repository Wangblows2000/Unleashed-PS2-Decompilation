/* Graphics policy test for the GS -> PVR backend (src/pvr/gs_pvr.c + src/pvr/dc_gfx_policy.h): the GS shapes of a
 * character shadow pass and a post-processing pass, drawn the way the game presents (main frame in a 512-pixel
 * screen-class target, copied into the displayed buffer). Per frame:
 *   main FBP 0 (FBW 8): clear (blue-grey), ground (green, lower half)
 *   shadow FBP 300 (FBW 2, 128x128, offscreen): clear (black sprite), silhouette (untextured grey triangle)
 *   main: projection = textured sprite sampling FBP 300 at (192,300)-(320,428), alpha blend
 *   postfx FBP 320 (FBW 4, 256x224, offscreen): downsample = sprite sampling the main frame
 *   main: composite = full-screen sprite sampling FBP 320, additive (FIX 0x40)
 *   present: FBP 0 copied into FBP 140 (FBW 10), DISPFB1 = 140
 * 30 frames, 200 ms apart (harness PNG at field 300). Prints "PVRGFX: frame <n> scenes <s> rtt <r> bgcopy <b> |
 * shadow drop <d> blob <k> postfx drop <p>" (counters per frame), a verdict line "PVRGFX: frames <n> expected <m> -> PASS"
 * and "PVRGFX: done" (run 600 fields). Expected per frame (the fixed policy, measured on flycast before the policy
 * modes were removed: build-pvr/gfx/run_pt): scenes 2, rtt 1 (main for the present copy), bgcopy 0, shadow drop 2
 * (clear + silhouette), blob 1, postfx drop 2. PNG: a dark blob centred on the projection quad, no glow, no silhouette.
 */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "dc_gfx_policy.h"

KOS_INIT_FLAGS(INIT_DEFAULT);

#define PK_QW 1024
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void giftag(uint32_t nloop, int pre, uint32_t prim, int flg, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | (1ull << 15) | ((uint64_t)pre << 46) | ((uint64_t)(prim & 0x7FF) << 47) | ((uint64_t)flg << 58) |
       ((uint64_t)(nreg & 15) << 60), regs);
}
static uint32_t ad_pos, ad_n;
static void ad_begin(void) { ad_pos = pq; qw(0, 0); ad_n = 0; }
static void ad(uint32_t reg, uint64_t v) { qw(v, reg); ad_n++; }
static void ad_end(void) { pk[2 * ad_pos] = ad_n | (1ull << 60); pk[2 * ad_pos + 1] = 0xE; }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }

enum { TEX0_1 = 0x06, CLAMP_1 = 0x08, TEX1_1 = 0x14, XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, ALPHA_1 = 0x42,
       TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E };
static uint64_t gspriv[0x400];
#define FBP_MAIN 0
#define FBP_DISP 140
#define ZBP 280
#define FBP_SH 300
#define FBP_PF 320

static void target_w(uint32_t fbp, uint32_t fbw, uint32_t sw, uint32_t sh, uint64_t alpha) {
    ad_begin();
    ad(FRAME_1, fbp | ((uint64_t)fbw << 16)); ad(ZBUF_1, ZBP | (1ull << 24) | (1ull << 32));
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(SCISSOR_1, ((uint64_t)(sw - 1) << 16) | ((uint64_t)(sh - 1) << 48));
    ad(PRMODECONT, 1); ad(TEX1_1, 0); ad(CLAMP_1, 1 | (1 << 2)); ad(TEST_1, 1ull << 16 | 1ull << 17); ad(ALPHA_1, alpha);
    ad_end();
}
static uint64_t xy(uint32_t x, uint32_t y) { return ((2048 + x) * 16) | ((uint64_t)((2048 + y) * 16) << 32); }
static void sprite(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t r, uint32_t g, uint32_t b) {
    giftag(1, 1, 6, 0, 3, 0x551);   /* SPRITE: RGBAQ, XYZ2, XYZ2 */
    qw(r | ((uint64_t)g << 32), b | (128ull << 32)); qw(xy(x0, y0), 0); qw(xy(x1, y1), 0);
}
static void tri(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t x2, uint32_t y2, uint32_t c) {
    giftag(1, 1, 3, 0, 4, 0x5551);  /* TRIANGLE (untextured): RGBAQ, XYZ2 x3 */
    qw(c | ((uint64_t)c << 32), c | (128ull << 32)); qw(xy(x0, y0), 0); qw(xy(x1, y1), 0); qw(xy(x2, y2), 0);
}
/* sprite sampling target fbp (tbw * 64 wide, 2^tw x 2^th), texels 0..uw x 0..vh -> (x0,y0)-(x1,y1), DECAL, FST; abe */
static void tex_sprite(uint32_t fbp, uint32_t tbw, uint32_t tw, uint32_t th, uint32_t uw, uint32_t vh,
                       uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, int abe) {
    ad_begin();
    ad(TEX0_1, (uint64_t)(fbp * 32) | ((uint64_t)tbw << 14) | ((uint64_t)tw << 26) | ((uint64_t)th << 30) | (1ull << 35));
    ad_end();
    giftag(1, 1, 6 | 0x10 | (abe ? 0x40 : 0) | 0x100, 0, 5, 0x53531);   /* SPRITE TME [ABE] FST: RGBAQ, UV, XYZ2, UV, XYZ2 */
    qw(128 | (128ull << 32), 128 | (128ull << 32));
    qw(0, 0); qw(xy(x0, y0), 0);
    qw((uw * 16) | ((uint64_t)(vh * 16) << 32), 0); qw(xy(x1, y1), 0);
}
static void dispfb(uint32_t fbp) {
    gspriv[0x70 >> 3] = fbp | (10ull << 9);
    dc_gs_pvr_priv_write(0x12000070, gspriv);
    dc_gs_pvr_priv_write(0x12000074, gspriv);
}
#define A_BLEND 0x44ull                          /* (Cs - Cd) * As + Cd */
#define A_ADD (0x0 | (2 << 2) | (2 << 4) | (1 << 6) | (0x40ull << 32))   /* (Cs - 0) * FIX + Cd */

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv); dc_gs_pvr_priv_write(0x12000084, gspriv);
    int good = 0;
    for (int f = 0; f < 30; f++) {
        dc_gfx_stats_t g0 = dc_gfx_stats;
        target_w(FBP_MAIN, 8, 512, 448, A_BLEND);
        sprite(0, 0, 512, 448, 60, 70, 110); sprite(0, 224, 512, 448, 40, 140, 40);
        target_w(FBP_SH, 2, 128, 128, A_BLEND);
        sprite(0, 0, 128, 128, 0, 0, 0); tri(40, 16, 88, 16, 64, 112, 128);
        target_w(FBP_MAIN, 8, 512, 448, A_BLEND);
        tex_sprite(FBP_SH, 2, 7, 7, 128, 128, 192, 300, 320, 428, 1);
        target_w(FBP_PF, 4, 256, 224, A_BLEND);
        tex_sprite(FBP_MAIN, 8, 9, 9, 512, 448, 0, 0, 256, 224, 0);
        target_w(FBP_MAIN, 8, 512, 448, A_ADD);
        tex_sprite(FBP_PF, 4, 8, 8, 256, 224, 0, 0, 512, 448, 1);
        target_w(FBP_DISP, 10, 640, 448, A_BLEND);
        tex_sprite(FBP_MAIN, 8, 9, 9, 512, 448, 0, 0, 640, 448, 0);
        flush();
        dispfb(FBP_DISP);
        unsigned sd = dc_gfx_stats.shadow_drop - g0.shadow_drop, sb = dc_gfx_stats.shadow_blob - g0.shadow_blob,
                 pd = dc_gfx_stats.postfx_drop - g0.postfx_drop;
        printf("PVRGFX: frame %d scenes %u rtt %u bgcopy %u | shadow drop %u blob %u postfx drop %u\n", f,
               (unsigned)gs_pvr_stats.scenes, (unsigned)gs_pvr_stats.rtt, (unsigned)gs_pvr_stats.bgcopy, sd, sb, pd);
        good += gs_pvr_stats.scenes == 2 && gs_pvr_stats.rtt == 1 && gs_pvr_stats.bgcopy == 0 && sd == 2 && sb == 1 && pd == 2;
        thd_sleep(200);
    }
    printf("PVRGFX: frames 30 expected %d -> %s\n", good, good >= 29 ? "PASS" : "FAIL");   /* frame 0: first-use setup */
    dc_gs_pvr_report();
    printf("PVRGFX: done\n");
    for (;;) thd_sleep(100);
    return 0;
}
