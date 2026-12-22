/* List streaming to the end of a frame (src/pvr/gs_pvr.c strm_next): a scene whose OP list streams to the TA and whose
 * translucent list then fills the pool keeps ONE depth buffer. The picture is the Werehog radar's: a depth mask
 * (alpha 0, Z write) leaves a window open, more translucent geometry than the pool holds follows, then a quad behind
 * the mask covers everything: it may show in the window only. A mid-frame flush between them loses the mask.
 * (Both lists together stay under SCN_IN, the vertex buffer budget of one scene: past that a flush is the only way.)
 * Case 1 draws one more opaque quad at the end (the OP list has ended: a new scene, everything still drawn).
 *   OUT=build-pvr/run_strm WALL=60 TMO=100 tools/run_flycast.sh build-pvr/pvrtest_strm.elf 200 'PVRSTRM: done'
 *   grep PVRSTRM: build-pvr/run_strm/serial.txt      (PASS) */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"

KOS_INIT_FLAGS(INIT_DEFAULT);
#define PK_QW 1024
static uint64_t pk[2 * PK_QW] __attribute__((aligned(32)));
static uint32_t pq;
static void qw(uint64_t lo, uint64_t hi) { if (pq < PK_QW) { pk[2 * pq] = lo; pk[2 * pq + 1] = hi; pq++; } }
static void flush(void) { dc_gs_gif_stream(pk, pq); pq = 0; }
static void giftag(uint32_t nloop, uint32_t prim, int nreg, uint64_t regs) {
    qw((nloop & 0x7FFF) | (1ull << 15) | (1ull << 46) | ((uint64_t)prim << 47) | ((uint64_t)nreg << 60), regs);
}
static void ad1(uint32_t reg, uint64_t v) { qw(1 | (1ull << 15) | (1ull << 60), 0xE); qw(v, reg); }
enum { XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, SCISSOR_1 = 0x40, ALPHA_1 = 0x42, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E };
#define ABE (1 << 6)
/* one flat-coloured strip of n vertices zigzagging over (x0, y0) - (x1, y1) */
static void strip(int n, uint32_t rgba, int abe, int x0, int y0, int x1, int y1, uint32_t z) {
    giftag((uint32_t)n, 4 | (abe ? ABE : 0), 2, 0x51);
    for (int i = 0; i < n; i++) {
        const int x = x0 + (x1 - x0) * (i / 2) / ((n - 1) / 2), y = i & 1 ? y1 : y0;
        qw((rgba & 255) | ((uint64_t)(rgba >> 8 & 255) << 32), (rgba >> 16 & 255) | ((uint64_t)(rgba >> 24) << 32));
        qw((uint64_t)(2048 + x) * 16 | ((uint64_t)(2048 + y) * 16 << 32), z);
    }
    flush();
}
static uint32_t px(int x, int y) {   /* the displayed frame, RGB565 */
    const uint32_t so = *(volatile uint32_t *)0xA05F8050 & 0x7FFFFF;
    return *(volatile uint16_t *)(0xA5000000u + so + 2 * (640 * (y & ~1) + x));
}
static void frame(int last_op) {
    ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad1(PRMODECONT, 1); ad1(TEST_1, (1ull << 16) | (2ull << 17)); ad1(ALPHA_1, 0x44); flush();
    for (int i = 0; i < 50; i++) strip(100, 0x80400000, 0, 0, 0, 640, 448, 1000);            /* blue: > the pool, streams */
    for (int i = 0; i < 10; i++) strip(100, 0x00FFFFFF, 1, 0, 0, 640, 448, 2000);            /* some TR below the mask */
    strip(4, 0, 1, 0, 0, 200, 448, 60000); strip(4, 0, 1, 440, 0, 640, 448, 60000);          /* the mask: window x 200-440 */
    for (int i = 0; i < 45; i++) strip(100, 0x00FFFFFF, 1, 0, 0, 640, 448, 2000);            /* > the pool */
    strip(4, 0x80008000, 1, 0, 100, 640, 300, 50000);                                        /* the map: green */
    if (last_op) strip(4, 0x800000FF, 0, 0, 350, 640, 440, 65000);                           /* red, opaque, in front */
    dc_gs_pvr_flip();
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    static uint64_t gspriv[0x400];
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    int bad = 0;
    for (int c = 0; c < 2; c++) {
        for (int i = 0; i < 12; i++) { frame(c); vid_waitvbl(); }
        pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
        const uint32_t in = px(320, 210), out = px(100, 210), out2 = px(540, 210), op = px(320, 420);
        /* in the window green, outside it the blue ground (case 0; a flush mid-frame keeps no depth: case 1 not checked) */
        const int g_in = (in >> 5 & 63) > 20, g_out = (out >> 5 & 63) > 20 || (out2 >> 5 & 63) > 20, red = (op >> 11) > 20;
        const int ok = g_in && !g_out && red == c;
        bad += !ok;
        printf("PVRSTRM: case %d window %04x outside %04x %04x low %04x: %s\n", c, (unsigned)in, (unsigned)out, (unsigned)out2, (unsigned)op, ok ? "ok" : "FAIL");
        dc_gs_pvr_report();
    }
    printf("PVRSTRM: %s\nPVRSTRM: done\n", bad ? "FAIL" : "PASS");
    for (;;) thd_sleep(100);
    return 0;
}
