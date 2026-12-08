/* Present rule test for the GS -> PVR backend (src/pvr): games that rewrite DISPFB with the SAME FBP every frame
 * (Sonic Unleashed b12 boot: 2644 DISPFB writes, 1 FBP change). Every DISPFB write is a complete 64-bit value (low
 * word, then high word, as dc_hw_w64 does). 60 frames:
 *   0..29  front buffer: a full-screen sprite into FBP 0 (the displayed buffer), colour changes per frame
 *   30..59 offscreen + copy: two sprites into FBP 140 (green left, blue right), then a textured sprite copies FBP 140
 *          into FBP 0 (DECAL), DISPFB1 = FBP 0
 * Prints "PVRDISP: frame <n> scenes <s> pvr frames <k>" per frame (s = scenes the backend submitted for it, >= 1; k =
 * on-screen renders KOS completed, must keep rising) and
 * "PVRDISP: done". last.png must show green | blue halves (tests/pvr/check_disp.py). */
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

static void target(uint32_t fbp) {
    ad_begin();
    ad(FRAME_1, fbp | (10ull << 16)); ad(ZBUF_1, ZBP | (1ull << 24) | (1ull << 32));
    ad(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad(PRMODECONT, 1); ad(TEX1_1, 0); ad(CLAMP_1, 1 | (1 << 2)); ad(TEST_1, 1ull << 16 | 1ull << 17); ad(ALPHA_1, 0x44);
    ad_end();
}
static void sprite(uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t r, uint32_t g, uint32_t b) {
    giftag(1, 1, 6, 0, 3, 0x551);   /* SPRITE: RGBAQ, XYZ2, XYZ2 */
    qw(r | ((uint64_t)g << 32), b | (128ull << 32));
    qw(((2048 + x0) * 16) | ((uint64_t)((2048 + y0) * 16) << 32), 0);
    qw(((2048 + x1) * 16) | ((uint64_t)((2048 + y1) * 16) << 32), 0);
}
static void copy_sprite(void) {   /* FBP_OFF (640x448 CT32) -> current FRAME, DECAL, UV in texels */
    ad_begin();
    ad(TEX0_1, (uint64_t)(FBP_OFF * 32) | (10ull << 14) | (10ull << 26) | (9ull << 30) | (1ull << 35));
    ad_end();
    giftag(1, 1, 6 | 0x10 | 0x100, 0, 5, 0x53531);   /* SPRITE TME FST: RGBAQ, UV, XYZ2, UV, XYZ2 */
    qw(128 | (128ull << 32), 128 | (128ull << 32));
    qw(0, 0); qw((2048 * 16) | ((uint64_t)(2048 * 16) << 32), 0);
    qw((640 * 16) | ((uint64_t)(448 * 16) << 32), 0); qw(((2048 + 640) * 16) | ((uint64_t)((2048 + 448) * 16) << 32), 0);
}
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
    for (int f = 0; f < 60; f++) {
        if (f < 30) {
            target(FBP_DISP);
            sprite(0, 0, 640, 448, 255, (uint32_t)f * 8, 0);
            flush();
        } else {
            target(FBP_OFF);
            sprite(0, 0, 320, 448, 0, 200, 0); sprite(320, 0, 640, 448, 0, 0, 200);
            target(FBP_DISP);
            copy_sprite();
            flush();
        }
        dispfb(FBP_DISP);
        pvr_stats_t st; pvr_get_stats(&st);
        printf("PVRDISP: frame %d scenes %u pvr frames %u\n", f, (unsigned)gs_pvr_stats.scenes, (unsigned)st.frame_count);
    }
    dc_gs_pvr_report();
    printf("PVRDISP: done\n");
    for (;;) thd_sleep(100);
    return 0;
}
