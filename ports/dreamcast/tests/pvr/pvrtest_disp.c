/* Present rule test for the GS -> PVR backend (src/pvr): games that rewrite DISPFB with the SAME FBP every frame
 * (Sonic Unleashed b12 boot: 2644 DISPFB writes, 1 FBP change). Every DISPFB write is a complete 64-bit value (low
 * word, then high word, as dc_hw_w64 does). 100 frames:
 *   0..29  front buffer: a full-screen sprite into FBP 0 (the displayed buffer), colour changes per frame
 *   30..59 offscreen + copy: two sprites into FBP 140 (green left, blue right), then a textured sprite copies FBP 140
 *          into FBP 0 (DECAL), DISPFB1 = FBP 0
 *   60..89 the game's pattern (b14 boot, func_004FF820): FBP 140 as a 512-pixel target (FBW 8, scissor 0-511) under
 *          the 640-pixel DISPLAY: content (green, left half), copy into FBP 0 (512 -> 640), then the clear for the next
 *          frame in 16 columns of 32 pixels (red). The clear-only scene is not rendered: the next frame's scene starts
 *          with a flat red quad (1 RTT, 0 capture copies, 1 flat background per frame)
 *   90..99 as 60..89, plus a 64x64 target (FBP 420) cleared yellow in 2 columns and sampled at once (copied into the
 *          top 100 rows): a flat target sampled before anything else is drawn into it gets a capture of its colour
 * Prints "PVRDISP: frame <n> scenes <s> rtt <r> bgcopy <b> flat <f> clear-only <c> pvr frames <k>" per frame (s =
 * scenes the backend submitted for it, >= 1; r / b / f / c = RTT scenes, capture copies, flat backgrounds, clear-only
 * scenes not rendered; k = on-screen renders KOS completed, must keep rising) and "PVRDISP: done".
 * last.png: top band yellow, below it green | red halves (tests/pvr/check_disp.py). */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"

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
#define FBP_DISP 0
#define FBP_OFF 140
#define ZBP 280
#define FBP_SMALL 420

/* FRAME fbp (fbw * 64 pixels wide), scissor 0..sw-1 x 0..sh-1 */
static void target_w(uint32_t fbp, uint32_t fbw, uint32_t sw, uint32_t sh) {
    ad_begin();
    ad(FRAME_1, fbp | ((uint64_t)fbw << 16)); ad(ZBUF_1, ZBP | (1ull << 24) | (1ull << 32));
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(SCISSOR_1, ((uint64_t)(sw - 1) << 16) | ((uint64_t)(sh - 1) << 48));
    ad(PRMODECONT, 1); ad(TEX1_1, 0); ad(CLAMP_1, 1 | (1 << 2)); ad(TEST_1, 1ull << 16 | 1ull << 17); ad(ALPHA_1, 0x44);
    ad_end();
}
static void target(uint32_t fbp) { target_w(fbp, 10, 640, 448); }
static void sprite(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t r, uint32_t g, uint32_t b) {
    giftag(1, 1, 6, 0, 3, 0x551);   /* SPRITE: RGBAQ, XYZ2, XYZ2 */
    qw(r | ((uint64_t)g << 32), b | (128ull << 32));
    qw(((2048 + x0) * 16) | ((uint64_t)((2048 + y0) * 16) << 32), 0);
    qw(((2048 + x1) * 16) | ((uint64_t)((2048 + y1) * 16) << 32), 0);
}
/* texture fbp (tbw * 64 wide, 2^tw x 2^th), texels 0..uw x 0..vh -> rows y0..y1 of the current FRAME, DECAL, FST */
static void copy_rect(uint32_t fbp, uint32_t tbw, uint32_t tw, uint32_t th, uint32_t uw, uint32_t vh, uint32_t y0, uint32_t y1) {
    ad_begin();
    ad(TEX0_1, (uint64_t)(fbp * 32) | ((uint64_t)tbw << 14) | ((uint64_t)tw << 26) | ((uint64_t)th << 30) | (1ull << 35));
    ad_end();
    giftag(1, 1, 6 | 0x10 | 0x100, 0, 5, 0x53531);   /* SPRITE TME FST: RGBAQ, UV, XYZ2, UV, XYZ2 */
    qw(128 | (128ull << 32), 128 | (128ull << 32));
    qw(0, 0); qw((2048 * 16) | ((uint64_t)((2048 + y0) * 16) << 32), 0);
    qw((uw * 16) | ((uint64_t)(vh * 16) << 32), 0); qw(((2048 + 640) * 16) | ((uint64_t)((2048 + y1) * 16) << 32), 0);
}
static void copy_sprite(void) { copy_rect(FBP_OFF, 10, 10, 9, 640, 448, 0, 448); }   /* FBP_OFF 640x448 -> FRAME */
static void dispfb(uint32_t fbp) {   /* complete 64-bit DISPFB1 write: low word, then high word */
    gspriv[0x70 >> 3] = fbp | (10ull << 9);
    dc_gs_pvr_priv_write(0x12000070, gspriv);
    dc_gs_pvr_priv_write(0x12000074, gspriv);
}

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv); dc_gs_pvr_priv_write(0x12000084, gspriv);
    for (int f = 0; f < 100; f++) {
        if (f < 30) {
            target(FBP_DISP);
            sprite(0, 0, 640, 448, 255, (uint32_t)f * 8, 0);
            flush();
        } else if (f < 60) {
            target(FBP_OFF);
            sprite(0, 0, 320, 448, 0, 200, 0); sprite(320, 0, 640, 448, 0, 0, 200);
            target(FBP_DISP);
            copy_sprite();
            flush();
        } else {
            target_w(FBP_OFF, 8, 512, 448);                       /* content: left half only, over last frame's clear */
            sprite(0, 0, 256, 448, 0, 200, 0);
            target(FBP_DISP);
            copy_rect(FBP_OFF, 8, 9, 9, 512, 448, 0, 448);
            if (f >= 90) {                                        /* small target: clear, then sampled at once */
                target_w(FBP_SMALL, 1, 64, 64);
                sprite(0, 0, 32, 64, 200, 200, 0); sprite(32, 0, 64, 64, 200, 200, 0);
                target(FBP_DISP);
                copy_rect(FBP_SMALL, 1, 6, 6, 64, 64, 0, 100);
            }
            target_w(FBP_OFF, 8, 512, 448);                       /* the clear for the next frame, in columns */
            for (uint32_t c = 0; c < 16; c++) sprite(c * 32, 0, c * 32 + 32, 448, 200, 0, 0);
            flush();
        }
        dispfb(FBP_DISP);
        pvr_stats_t st; pvr_get_stats(&st);
#ifdef GS_PVR_STATS_RTT
        unsigned rtt = gs_pvr_stats.rtt, bgc = gs_pvr_stats.bgcopy, flat = gs_pvr_stats.flat_bg, clr = gs_pvr_stats.clear_only;
#else   /* backend without the per-frame scene counters: 99 = unknown */
        unsigned rtt = 99, bgc = 99, flat = 99, clr = 99;
#endif
        printf("PVRDISP: frame %d scenes %u rtt %u bgcopy %u flat %u clear-only %u pvr frames %u\n", f, (unsigned)gs_pvr_stats.scenes,
               rtt, bgc, flat, clr, (unsigned)st.frame_count);
    }
    dc_gs_pvr_report();
    printf("PVRDISP: done\n");
    for (;;) thd_sleep(100);
    return 0;
}
