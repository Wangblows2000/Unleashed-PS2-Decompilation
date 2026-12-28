/* List streaming to the end of a frame (src/pvr/gs_pvr.c strm_next): a scene whose OP list streams to the TA and whose
 * translucent list then fills the pool keeps ONE depth buffer. The picture is the Werehog radar's: a depth mask
 * (alpha 0, Z write) leaves a window open, more translucent geometry than the pool holds follows, then a quad behind
 * the mask covers everything: it may show in the window only. A mid-frame flush between them loses the mask.
 * (Both lists together stay under VB_ROOM, the vertex buffer budget of one scene: past that a flush is the only way.)
 * The strips are bands of a fifth (an eighth) of the screen: the scene stays under the object pointer limit too (17 % of
 * TA_OPB_CAP).
 * Case 1 draws one more opaque quad at the end: the OP list has ended, it goes on in the translucent list, no flush. Case 24 has
 * 2,900 punch-through entries too, which wait in the pool to the end, and opaque quads after the end of the OP list: red as in
 * case 1, with translucent geometry behind it drawn later (hidden); one behind the mask (it shows in the window only); 24 small
 * ones, each with its own state. One scene, no flush.
 * Case 25: a punch-through quad on a late opaque one at its depth shows (the PVR draws it first: gs_pvr.c strm_order), and on it at the
 * same depth a translucent layer, an opaque quad and another punch-through one; not one tested with GREATER, nor one behind. The same
 * with a small pool, but for the opaque quad: in the opaque list it is drawn before the punch-through one and loses to it (GS: it
 * wins; a limit of the PVR's list order, as ever). Case 26: the scene is cut while an opaque state draws in the translucent list: it draws in the opaque list again
 * (late_end), so the punch-through quad on it shows. Case 27: a VU1 packet is the first opaque draw after that list's end.
 * Cases 28 to 30: punch-through draws again and again after their list's end, every list larger than the pool: 1 and 3 further passes,
 * no flush, what lies behind drawn later stays hidden; 30: more passes than there are (TA_PASS_MAX), a flush.
 * Case 2 has strips of the full height: more pointers than one scene may take (over twice the cap in one scene, a console
 * drops the last objects), so the backend must end scenes early: everything still drawn, the mask kept (ta_zkeep).
 * Case 3 sends 407 KiB, the size of a drawn frame of stage 0x3C: one scene, no flush. Case 4 stores more than the vertex
 * buffer holds (fogged strips of 480 vertices, about 1.13 times its size stored; few object pointers): a flush after the mask, the
 * mask kept.
 * Case 5: the same with a full-screen alpha 0 quad (ZTST ALWAYS, nearest Z) after the mask: the map is hidden everywhere (the
 * night stage: the game's fade quad hides the whole radar).
 * Cases 6, 7: a flush, then the pool filled from a small target to its last chunks, then a VU1 packet (gs_pvr_vu_begin, the
 * kernel's part played here) opens the screen's scene again, with the background copy and the kept masks: the entries
 * begin found room for must still be there (6: a fan, 4 chunks; 7: a strip, 2 chunks). begin asks for one chunk more when the
 * scene is not open (the background copy; the OP chunk is full, so it takes one), so 5 and 3 are free: the fewest it takes the
 * packet with. One less and it goes to the parser: the case fails when begin's answer is not 1 in every frame.
 * (Were the masks kept there too, 6 would stop with no entry for a vertex; 7 has room for them.)
 * Case 8: a mask, a flush, a full clear of the screen, a second flush, the map: the mask is gone, the map shows everywhere.
 * Case 9: as 8, but no second flush: the small target samples the cleared screen (the clear's scene is sealed, not sent yet).
 * Case 10: a mask, a flush, then a depth reset drawn as 20 opaque columns (ZTST ALWAYS, no full clear): the
 * map shows everywhere, in the first column too (its state was built before the scene had the mask).
 * Cases 11-14: screen targets open together over two flushes (FBW 8 back buffer + FBW 10 display copy, both orders; two of
 * FBW 10; three): each goes on from its own picture, and the displayed one shows the others' where it samples them.
 * Case 15: a mask, a flush, a full clear of the screen, then an opaque depth-tested quad: it shows (the clear is one in the
 * OP list again; behind the masks in the TR list it would cover the quad). Cases 8, 9 and 15 promote nothing.
 * Cases 16-19: VRAM filled so that only one capture fits (run first): 16: the displayed target samples the back buffer, whose
 * picture is in that capture; flush (it began without a capture). 17: as 16, but the back buffer goes on from the capture
 * itself, opened after the displayed one. 18: the displayed target alone, three parts (goes on from the capture: in place).
 * 19: as 18 with the back buffer open too: that one is lost, not the displayed one.
 * 23: as 16, with a back buffer of FBW 10 and its picture drawn at its own place. In 16 it is drawn 320 lines lower, over VRAM rows the scene
 * has rewritten by then: Flycast's picture is right, a console's is not, so 16 must raise PVR-GUARD "scene samples its own
 * target" and 23 must not.
 * Case 20: the game's present copy cut by a flush: a 512 wide back buffer in eight colour bands is stretched to the 640 wide
 * display target, a flush comes while that target is open, it goes on. The copy must not be rendered into the buffer it
 * reads: a console repeats the picture to the right (PVR-GUARD "scene samples its own target"; Flycast's picture is
 * right either way, so the guard is the test).
 * Case 21: the same with the alpha test on for that copy (a target's alpha is unknown: punch-through list): its header must
 * blend SRCALPHA / INVSRCALPHA (PVR-GUARD "punch-through blend"; the picture is right in Flycast with any pair).
 * Case 22: VRAM for two captures, not for a third: the displayed target samples the back buffer, which is marked again; flush;
 * the same once more (both go on from their captures now); then it samples the last marks. Every mark shows, no scene is lost
 * and none is rendered into a buffer it samples or over another target's picture (Flycast shows that one right, a console
 * does not): the displayed target's scene has to be sealed first here, where 17 has it last.
 * 31, 32: windows that change in every list, over three passes and over a cut: the picture, and no clip change behind a drawn strip.
 * 33: a streamed scene leaves the pool full, 5 to 9 entries of the opaque list's chunk but for: its copy to the display must have its background (no flush: the chunks have gone back),
 * and its depth masks must not reach the next frame (the ground's colour changes every frame). 34: the same room when a target that was only
 * cleared is sampled by an open scene with masks: the sample shows, between the masks only (that scene is cut and keeps them).
 * Case 35, for the console: a picture of 1-pixel lines (left) and a 1-pixel checker (right) in the back buffer is cut 8 times and goes on in its
 * own capture each time, then the displayed target shows 80 x 24 of its pixels 8 x 16 times enlarged: black and white, no grey: not
 * one RGB565 step off after the 8 copies, but for the one step the screen's own dither may add. The dither must not reach the captures; the scaler stays 0x400 on every cable.
 * Case 37: the game's order of an update: the picture (back buffer, streamed) in the first DMA chain after the flip, a second one that
 * samples it. It is closed at the first chain's end (gs_pvr.c dc_gs_pvr_chain_end); a draw into it after that shows, and stops it:
 * from the next picture on such draws have their depth again (one behind the red strip is hidden; in the first such picture it shows).
 * Case 38: behind a depth step every writer of vertices (strip, triangles, fan, sprite, strip with ADC restarts, VU1 packet, VU1 packet with the step in its entries, dc_quad.c's textured quads)
 * draws a column at the punch-through quad's depth, its lower half again by the next writer: all show, so all move by the same factor. Its line has a sum of the picture:
 * the same with another gs_pvr.c = the same picture.
 * Case 43: a picture that was cut, its copy, then its clear in columns (frame43).
 * Case 36: the segment table is full while an opaque state draws in the translucent list (case36).
 * A PVR-GUARD line (pvr_ta.c: what a console would drop or hang on) fails the test.
 *   OUT=build-pvr/run_strm WALL=400 TMO=500 tools/run_flycast.sh build-pvr/pvrtest_strm.elf 9000 'PVRSTRM: done'
 *   grep PVRSTRM: build-pvr/run_strm/serial.txt      (PASS) */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include "dc_gs_pvr.h"
#include "gs_pvr_ext.h"
#include "pvr_ta.h"
#include "dc_vu1_ta.h"
#include "dc_quad.h"
#include "pvrtex.h"
#include "pvr_hash.h"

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
enum { XYOFFSET_1 = 0x18, PRMODECONT = 0x1A, TEX0_1 = 0x06, SCISSOR_1 = 0x40, ALPHA_1 = 0x42, TEST_1 = 0x47, FRAME_1 = 0x4C, ZBUF_1 = 0x4E };
#define ABE (1 << 6)
#define FGE (1 << 5)
/* one flat-coloured strip of n vertices zigzagging over (x0, y0) - (x1, y1) */
static void strip(int n, uint32_t rgba, int abe, int x0, int y0, int x1, int y1, uint32_t z) {
    giftag((uint32_t)n, 4 | (abe ? ABE : 0) | (abe > 1 ? FGE : 0), 2, 0x51);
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
static int band;   /* bands the strips' height is cut into */
static int nv = 100;   /* vertices of a strip after the mask; > 100: fogged (an offset colour each) */
static void layer(int n, int v, uint32_t rgba, int abe, uint32_t z) {
    for (int i = 0; i < n; i++) { const int h = 448 / band, y = i % band * h; strip(v, rgba, abe, 0, y, 640, y + h, z); }
}
static int nlast = 45, cover;   /* layers after the mask; 1: the full-screen depth quad */
static void pstrips(int n) {   /* alpha test GEQUAL 0x40, one vertex below it: the punch-through list; white, lines 440-448 */
    ad1(TEST_1, 1ull | (5ull << 1) | (0x40ull << 4) | (1ull << 16) | (2ull << 17)); flush();
    for (int k = 0; k < n; k++) {
        giftag(100, 4, 2, 0x51);
        for (int i = 0; i < 100; i++) {
            qw(0x80ull | (0x80ull << 32), 0x80ull | ((i ? 0x80ull : 0) << 32));
            qw((uint64_t)(2048 + 640 * (i / 2) / 49) * 16 | ((uint64_t)(2048 + (i & 1 ? 448 : 440)) * 16 << 32), 62000);
        }
        flush();
    }
    ad1(TEST_1, (1ull << 16) | (2ull << 17)); flush();
}
static void frame(int last_op) {
    ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad1(PRMODECONT, 1); ad1(TEST_1, (1ull << 16) | (2ull << 17)); ad1(ALPHA_1, 0x44); flush();
    layer(50, 100, 0x80400000, 0, 1000);                                                          /* blue: > the pool, streams */
    if (last_op > 1) pstrips(29);
    layer(10, 100, 0x00FFFFFF, 1, 2000);                                                          /* some TR below the mask */
    strip(4, 0, 1, 0, 0, 200, 448, 60000); strip(4, 0, 1, 440, 0, 640, 448, 60000);          /* the mask: window x 200-440 */
    if (cover) {   /* ZTST ALWAYS, Z write, alpha 0 */
        ad1(TEST_1, (1ull << 16) | (1ull << 17)); flush();
        strip(4, 0, 1, 0, 0, 640, 448, 65535);
        ad1(TEST_1, (1ull << 16) | (2ull << 17)); flush();
    }
    layer(nlast, nv, 0x00FFFFFF, nv > 100 ? 2 : 1, 2000);                                                       /* > the pool */
    strip(4, 0x80008000, 1, 0, 100, 640, 300, 50000);                                        /* the map: green */
    if (last_op) strip(4, 0x800000FF, 0, 0, 350, 640, 440, 65000);                           /* red, opaque, in front */
    if (last_op > 1) {
        strip(4, 0x80008000, 1, 0, 350, 640, 440, 64000);                                    /* green behind the red */
        strip(4, 0x80008080, 0, 0, 20, 640, 60, 50000);                                      /* yellow behind the mask */
        for (int i = 0; i < 24; i++) { ad1(TEST_1, (1ull << 16) | ((i & 1 ? 2ull : 3ull) << 17)); flush(); strip(4, 0x80800080, 0, 210 + 8 * i, 70, 214 + 8 * i, 90, 61000); }
        ad1(TEST_1, (1ull << 16) | (2ull << 17)); flush();
    }
    dc_gs_pvr_flip();
}
static int vu_took, vu_null, vu_ref;     /* begin's answer; entries the pool had no place for; packets not taken (or not at the chunks wanted) */
static void vu_packet(int fan, uint32_t n, int abe) {   /* green, z behind the mask, over y 100-300 */
    giftag(n, (fan ? 5 : 4) | abe, 3, 0x412);
    for (uint32_t i = 0; i < n; i++) {
        int x = 640 * (int)(i / 2) / (int)((n - 1) / 2), y = i & 1 ? 300 : 100;
        if (fan) { x = i < 2 ? 0 : 640; y = i == 1 ? 100 : 300; if (i > 2) y = 100 + 200 * (int)(i - 2) / (int)(n - 3); if (i == 2) y = 100; }
        const float q = 1.0f; uint32_t w; memcpy(&w, &q, 4);
        qw(0, w); qw(0x80ull << 32, 0x80ull << 32); qw((uint64_t)(2048 + x) * 16 | ((uint64_t)(2048 + y) * 16 << 32), 50000u << 4);
    }
    static dc_vu1_ta_t k; memset(&k, 0, sizeof k);
    k.ndraw = n - 2; k.amin = 128;
    vu_took = gs_pvr_vu_begin((const uint32_t *)pk, &k);
    if (vu_took != 1) { flush(); return; }
    const uint32_t *g = (const uint32_t *)pk + 4;
    const float zv = ((float)((50000u >> 1) * 2) - k.zsub) * k.zmul + k.zadd;
    for (uint32_t t = 0; t < (fan ? n - 2 : 1); t++) for (uint32_t j = 0; j < (fan ? 3 : n); j++) {
        const uint32_t i = fan ? (j ? t + j : 0) : j, *v = g + 12 * i;
        if (k.d == k.dend && !gs_pvr_vu_grow(&k)) { vu_null++; pq = 0; for (;;) { printf("PVRSTRM: no entry for vertex %u of %u: FAIL\nPVRSTRM: FAIL\nPVRSTRM: done\n", (unsigned)i, (unsigned)n); thd_sleep(1000); } }
        float *d = (float *)k.d;
        k.d[0] = j == (fan ? 2 : n - 1) ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        d[1] = ((float)(int)v[8] - k.ofx) * k.kx; d[2] = ((float)(int)v[9] - k.ofy) * k.ky; d[3] = zv; d[4] = d[5] = 0;
        k.d[6] = 0xFF00FF00u; k.d[7] = 0; k.last = k.d; k.d += 8; k.nput++;
    }
    k.ntri = n - 2; if (fan) { k.pre = 0; k.last = NULL; } else k.pre = 3;
    gs_pvr_vu_end(&k, g, n); pq = 0;
}
static void screen_on(int on) { ad1(FRAME_1, on ? 10ull << 16 : 0x8Cull | (4ull << 16)); ad1(SCISSOR_1, on ? (639ull << 16) | (447ull << 48) : (255ull << 16) | (255ull << 48)); flush(); }
static void fill(int l, uint32_t chunks, int to_flush) {   /* visible strips into the small target: until a flush, or until `chunks` are free and list l's chunk is full */
    const uint32_t f0 = ta_cur.flushes;
    screen_on(0);
    /* a textured draw first (the texture does not exist: not drawn), or the graphics policy takes the target for a shadow's */
    ad1(TEX0_1, 0x3000ull | (4ull << 14) | (6ull << 26) | (6ull << 30)); giftag(3, 4 | (1 << 4) | (1 << 8), 2, 0x51);
    for (int i = 0; i < 3; i++) { qw(0x80, 0x80ull << 32); qw((uint64_t)(2048 + i * 8) * 16 | ((uint64_t)(2048 + (i & 1) * 8) * 16 << 32), 1000); }
    flush();
    if (to_flush) { while (ta_cur.flushes == f0) strip(100, 0x40404040, 1, 0, 0, 256, 64, 1000); }
    else while (ta_cur.flushes == f0 && (ta_room(l) || ta_free_chunks() > chunks)) {
        const uint32_t r = ta_room(l);
        strip(r >= 3 && r <= 100 ? (int)r : r > 100 && r < 103 ? 97 : 100, l == TA_OP ? 0x80404040 : 0x40404040, l != TA_OP, 0, 0, 256, 64, 1000);
        if (r == 1 || r == 2) continue;
    }
    screen_on(1);
}
static void frame2(int c) {
    screen_on(1); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32));
    ad1(PRMODECONT, 1); ad1(TEST_1, (1ull << 16) | (2ull << 17)); ad1(ALPHA_1, 0x44); flush();
    strip(4, 0x80400000, 0, 0, 0, 640, 448, 1000);
    for (int i = 0; i < 8; i++) { strip(4, 0, 1, 0, i * 56, 200, i * 56 + 56, 60000); strip(4, 0, 1, 440, i * 56, 640, i * 56 + 56, 60000); }
    fill(TA_TR, 0, 1);
    if (c == 8 || c == 9 || c == 15) {
        ad1(TEST_1, (1ull << 16) | (1ull << 17)); flush();
        giftag(2, 6, 2, 0x51);
        qw(0, 0x40ull | (0x80ull << 32)); qw(2048ull * 16 | (2048ull * 16 << 32), 0);
        qw(0, 0x40ull | (0x80ull << 32)); qw((2048ull + 640) * 16 | ((2048ull + 448) * 16 << 32), 0); flush();
        ad1(TEST_1, (1ull << 16) | (2ull << 17)); flush();
        if (c != 15) strip(4, 0x40404040, 1, 0, 0, 16, 16, 100);
        if (c == 8) fill(TA_TR, 0, 1);
        else if (c == 9) {
            screen_on(0); ad1(TEX0_1, (10 * 32ull) | (10ull << 14) | (10ull << 26) | (9ull << 30));
            giftag(4, 4 | (1 << 4) | (1 << 8), 2, 0x51);
            for (int i = 0; i < 4; i++) { qw(0x80, 0x80ull << 32); qw((uint64_t)(2048 + (i >> 1) * 64) * 16 | ((uint64_t)(2048 + (i & 1) * 64) * 16 << 32), 1000); }
            flush(); screen_on(1);
        }
        strip(4, 0x80008000, c != 15, 0, 100, 640, 300, 50000);
    } else if (c == 10) {
        ad1(TEST_1, (1ull << 16) | (1ull << 17)); flush();
        for (int i = 0; i < 20; i++) {
            giftag(2, 6, 2, 0x51);
            qw(0, 0x40ull | (0x80ull << 32)); qw((2048ull + 32 * i) * 16 | (2048ull * 16 << 32), 0);
            qw(0, 0x40ull | (0x80ull << 32)); qw((2048ull + 32 * i + 32) * 16 | ((2048ull + 448) * 16 << 32), 0); flush();
        }
        ad1(TEST_1, (1ull << 16) | (2ull << 17)); flush();
        strip(4, 0x80008000, 1, 0, 100, 640, 300, 50000);
    } else {
        const uint32_t want = c == 7 ? 3 : 5;
        fill(TA_OP, TA_NCHUNKS, 0);
        fill(TA_TR, want, 0);
        const uint32_t fc = ta_free_chunks(), opr = ta_room(TA_OP);
        vu_packet(c == 6, c == 6 ? 165 : 120, ABE);
        vu_ref += vu_took != 1 || fc != want || opr;
        static int said; if (said != c) { said = c; printf("PVRSTRM: case %d: %u chunks free (OP chunk %u), begin %d, now %u\n", c, (unsigned)fc, (unsigned)opr, vu_took, (unsigned)ta_free_chunks()); }
    }
    dc_gs_pvr_flip();
}
static uint64_t gspriv[0x400];
static void target(uint32_t fbp, uint32_t fbw) { ad1(FRAME_1, fbp | ((uint64_t)fbw << 16)); ad1(SCISSOR_1, (fbw * 64 - 1ull) << 16 | (447ull << 48)); flush(); }
static void sample(uint32_t fbp, uint32_t fbw, int v, int y) {   /* lines v to v + 63 of a target to y, 1:1 */
    ad1(TEX0_1, (fbp * 32ull) | ((uint64_t)fbw << 14) | (10ull << 26) | (9ull << 30));
    giftag(2, 6 | (1 << 4) | (1 << 8), 3, 0x531);
    for (int i = 0; i < 2; i++) {
        qw(0x80ull | (0x80ull << 32), 0x80ull | (0x80ull << 32)); qw((uint64_t)(i * 512 * 16) | ((uint64_t)((v + i * 64) * 16) << 32), 0);
        qw((uint64_t)(2048 + i * 512) * 16 | ((uint64_t)(2048 + y + i * 64) * 16 << 32), 70000);
    }
    flush();
}
/* n screen targets, 0 = the displayed one (drawn in the order first ... ): each cleared to its colour, marked at lines 0-63;
 * flush; each marked at 128-191; flush; the displayed one takes the others' marks */
static const uint32_t t_fbp[3] = { 0x70, 0, 0x100 }, t_col[3] = { 0x80000080, 0x80800000, 0x80808080 }, t_mark[3] = { 0x80008080, 0x80008000, 0x80800080 };
static void begin3(void) { ad1(ZBUF_1, 400); ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(PRMODECONT, 1); ad1(TEST_1, (1ull << 16) | (1ull << 17)); ad1(ALPHA_1, 0x44); flush(); }
static void clear3(int t, uint32_t fbw) {   /* target t in its colour, its mark at lines 0-63 */
    const uint32_t c = t_col[t]; target(t_fbp[t], fbw);
    giftag(2, 6, 2, 0x51);
    for (int j = 0; j < 2; j++) { qw((c & 255) | ((uint64_t)(c >> 8 & 255) << 32), (c >> 16 & 255) | (0x80ull << 32)); qw((uint64_t)(2048 + j * fbw * 64) * 16 | ((uint64_t)(2048 + j * 448) * 16 << 32), 0); }
    flush();
    strip(4, t_mark[t], 0, 0, 0, 512, 64, 1000);
}
static void mark3(int t, uint32_t fbw, int y) { target(t_fbp[t], fbw); strip(4, t_mark[t], 0, 0, y, 512, y + 64, 1000); }
static void flip3(void) { gspriv[0x70 >> 3] = t_fbp[0] | (10ull << 9); dc_gs_pvr_priv_write(0x12000070, gspriv); }
static void frame3(int n, const uint8_t *fbw, int first) {
    begin3();
    for (int i = 0; i < n; i++) { const int t = (first + i) % n; clear3(t, fbw[t]); }
    for (int pass = 0; pass < 2; pass++) {
        fill(TA_TR, 0, 1);
        for (int i = 0; i < n; i++) { const int t = (first + i) % n; mark3(t, fbw[t], 128 + 64 * pass); }
    }
    target(t_fbp[0], fbw[0]);
    for (int t = 1; t < n; t++) sample(t_fbp[t], fbw[t], 0, 256 + 64 * t);
    flip3();
}
static void frame4(int c) {
    const int own = c == 23; if (own) c = 16;
    begin3();
    if (c == 17) { clear3(1, 8); fill(TA_TR, 0, 1); }
    if (c == 16) clear3(1, own ? 10 : 8);       /* 23: of the same width (one pitch: each texel read at its own pixel) */
    clear3(0, 10);
    if (c == 16) sample(t_fbp[1], own ? 10 : 8, 0, own ? 0 : 320);
    if (c >= 18 && c < 20) { fill(TA_TR, 0, 1); mark3(0, 10, 128); }
    if (c == 17) mark3(1, 8, 128);
    if (c == 19) clear3(1, 8);
    fill(TA_TR, 0, 1);
    if (c < 18) mark3(0, 10, 128);
    mark3(0, 10, 192);
    flip3();
}
/* cases 20, 21: back buffer (FBW 8) in 8 bands of 64 columns -> display target (FBW 10) x 1.25; flush; a mark; flip */
static uint32_t band_col(int i) { return 0x80000000u | (i & 1 ? 0x70u : 0x10u) | (i & 2 ? 0x7000u : 0x1000u) | (i & 4 ? 0x700000u : 0x100000u); }
static int whole5;   /* frame5 without its flush: the displayed target takes no capture */
static void frame5(int ate) {
    ad1(ZBUF_1, 400); ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(PRMODECONT, 1); ad1(TEST_1, (1ull << 16) | (1ull << 17)); ad1(ALPHA_1, 0x44); flush();
    target(0, 8);
    for (int i = 0; i < 8; i++) strip(4, band_col(i), 0, 64 * i, 0, 64 * i + 64, 448, 1000);
    target(0x70, 10);
    ad1(TEX0_1, (8ull << 14) | (10ull << 26) | (9ull << 30));
    if (ate) ad1(TEST_1, 1ull | (5ull << 1) | (0x40ull << 4) | (1ull << 16) | (1ull << 17));
    giftag(2, 6 | (1 << 4) | (1 << 8), 3, 0x531);
    for (int i = 0; i < 2; i++) {
        qw(0x80ull | (0x80ull << 32), 0x80ull | (0x80ull << 32)); qw((uint64_t)(i * 512 * 16) | ((uint64_t)(i * 448 * 16) << 32), 0);
        qw((uint64_t)(2048 + i * 640) * 16 | ((uint64_t)(2048 + i * 448) * 16 << 32), 0);
    }
    flush();
    if (ate) { ad1(TEST_1, (1ull << 16) | (1ull << 17)); flush(); }
    if (!whole5) fill(TA_TR, 0, 1);
    target(0x70, 10); strip(4, 0x80808080, 0, 0, 400, 640, 448, 1000);
    gspriv[0x70 >> 3] = 0x70 | (10ull << 9); dc_gs_pvr_priv_write(0x12000070, gspriv);
}
static void frame22(void) {
    begin3(); clear3(1, 8); clear3(0, 10);
    for (int i = 0; i < 3; i++) {   /* the back buffer's marks at 0, 128, 192 go to 256, 320, 384 of the displayed target */
        target(t_fbp[0], 10); sample(t_fbp[1], 8, i ? 64 + 64 * i : 0, 256 + 64 * i);
        if (i == 2) break;
        mark3(1, 8, 128 + 64 * i); fill(TA_TR, 0, 1); mark3(0, 10, 128 + 64 * i);
    }
    flip3();
}
static int near565(uint32_t p, uint32_t rgba) {   /* GS colour 0x80 = full */
    int r = (int)(rgba & 255) * 2, g = (int)(rgba >> 8 & 255) * 2, b = (int)(rgba >> 16 & 255) * 2;
    r -= (int)(p >> 11) * 8; g -= (int)(p >> 5 & 63) * 4; b -= (int)(p & 31) * 8;
    return r > -24 && r < 24 && g > -24 && g < 24 && b > -24 && b < 24;
}
static int case3(int c) {
    static const uint8_t w[4][3] = { { 10, 8 }, { 10, 8 }, { 10, 10 }, { 10, 8, 10 } };
    const int n = c == 14 ? 3 : 2; const uint32_t g0 = ta_guard_n;
    for (int i = 0; i < 12; i++) { frame3(n, w[c - 11], c != 12); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
#define L(y) ((y) * 480 / 448)
    const uint32_t bg = px(600, L(100)), m0 = px(300, L(32)), m1 = px(300, L(160)), m2 = px(300, L(224)), a = px(300, L(352)), b = px(300, L(416));
    const int ok = near565(bg, t_col[0]) && near565(m0, t_mark[0]) && near565(m1, t_mark[0]) && near565(m2, t_mark[0]) && near565(a, t_mark[1]) &&
                   near565(b, n == 3 ? t_mark[2] : t_col[0]) && ta_guard_n == g0 && ta_last.flushes == 2;
    printf("PVRSTRM: case %d ground %04x marks %04x %04x %04x samples %04x %04x guard %u flushes %u: %s\n", c, (unsigned)bg, (unsigned)m0, (unsigned)m1, (unsigned)m2,
           (unsigned)a, (unsigned)b, (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static int case4(int c) {
    const uint32_t g0 = ta_guard_n, o0 = ta_guard_own;
    for (int i = 0; i < 12; i++) { frame4(c); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t bg = px(600, L(100)), m0 = px(300, L(32)), m1 = px(300, L(160)), m2 = px(300, L(224)), a = px(300, L(352));
    const int ok = near565(bg, t_col[0]) && near565(m0, t_mark[c == 23]) && near565(m1, t_mark[0]) && near565(m2, t_mark[0]) &&
                   near565(a, c == 16 ? t_mark[1] : t_col[0]) && ta_guard_n - g0 == ta_guard_own - o0 && (ta_guard_own != o0) == (c == 16) && ta_last.flushes == (c < 17 || c == 23 ? 1 : 2);
    printf("PVRSTRM: case %d ground %04x marks %04x %04x %04x sample %04x guard %u (own target %u) flushes %u: %s\n", c, (unsigned)bg, (unsigned)m0, (unsigned)m1, (unsigned)m2,
           (unsigned)a, (unsigned)(ta_guard_n - g0), (unsigned)(ta_guard_own - o0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static int case5(int ate) {
    const uint32_t g0 = ta_guard_n; int bad = 0;
    for (int i = 0; i < 24; i++) { frame5(ate); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    for (int i = 0; i < 8; i++) bad += !near565(px(80 * i + 40, 200), band_col(i));
    const int mark = near565(px(320, L(424)), 0x80808080), ok = !bad && mark && ta_guard_n == g0 && ta_last.flushes == 1;
    printf("PVRSTRM: case %d bands wrong %d mark %d guard %u flushes %u: %s\n", 20 + ate, bad, mark, (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
/* 42: case 20's picture without the flush for 5 s: one narrow capture (512 columns) in use, a wide buffer gives its end back
 * (dc_pvrmem_trim); then with the flush: a wide one is made again. The bands right in both, up to the seam at the right edge. */
static int bands5(void) {
    int bad = 0;
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    for (int i = 0; i < 8; i++) bad += !near565(px(80 * i + 40, 200), band_col(i));
    return bad + !near565(px(1, 200), band_col(0)) + !near565(px(639, 200), band_col(7)) + !near565(px(320, 424 * 480 / 448), 0x80808080);
}
static int case_trim(void) {
    const uint32_t g0 = ta_guard_n;
    for (int i = 0; i < 6; i++) { frame5(0); vid_waitvbl(); }
    const uint32_t a0 = pvr_mem_available();
    whole5 = 1;
    for (int i = 0; i < 420; i++) { frame5(0); vid_waitvbl(); }
    const int b1 = bands5(); const uint32_t a1 = pvr_mem_available();
    whole5 = 0;
    for (int i = 0; i < 6; i++) { frame5(0); vid_waitvbl(); }
    const int b2 = bands5(), ok = !b1 && !b2 && ta_guard_n == g0 && a1 >= a0 + 128u * 480 * 2;
    printf("PVRSTRM: case 42 bands wrong %d, then %d; VRAM free %u -> %u -> %u guard %u: %s\n", b1, b2, (unsigned)a0, (unsigned)a1, (unsigned)pvr_mem_available(), (unsigned)(ta_guard_n - g0), ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static int case22(int tight) {   /* tight 0: there is VRAM for more captures, and none is taken */
    const uint32_t g0 = ta_guard_n, own = gs_pvr_stats.cap_own, other = gs_pvr_stats.cap_other, lost = gs_pvr_stats.cap_lost;
    const uint32_t room = pvr_mem_available();
    for (int i = 0; i < 12; i++) { frame22(); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    uint32_t m[3], a[3]; int ok = near565(px(600, L(100)), t_col[0]);
    for (int i = 0; i < 3; i++) {
        m[i] = px(300, L(i ? 96 + 64 * i : 32)); a[i] = px(300, L(288 + 64 * i));
        ok = ok && near565(m[i], t_mark[0]) && near565(a[i], t_mark[1]);
    }
    const uint32_t o = gs_pvr_stats.cap_own - own, x = gs_pvr_stats.cap_other - other, l = gs_pvr_stats.cap_lost - lost;
    ok = ok && o && !x && !l && ta_guard_n == g0 && ta_last.flushes == 2 && (tight ? room < 640u * 480 * 2 : room >= 640u * 480 * 2 && room - pvr_mem_available() < 640u * 480 * 2);
    printf("PVRSTRM: case 22 marks %04x %04x %04x samples %04x %04x %04x in place %u other's %u lost %u guard %u flushes %u: %s\n", (unsigned)m[0], (unsigned)m[1],
           (unsigned)m[2], (unsigned)a[0], (unsigned)a[1], (unsigned)a[2], (unsigned)o, (unsigned)x, (unsigned)l, (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static void spr(uint32_t rgba, int x0, int y0, int x1, int y1) {
    giftag(2, 6, 2, 0x51);
    for (int i = 0; i < 2; i++) { qw((rgba & 255) | ((uint64_t)(rgba >> 8 & 255) << 32), (rgba >> 16 & 255) | (0x80ull << 32)); qw((uint64_t)(2048 + (i ? x1 : x0)) * 16 | ((uint64_t)(2048 + (i ? y1 : y0)) * 16 << 32), 1000); }
}
static void frame35(void) {
    begin3();
    ad1(FRAME_1, 10ull << 16); ad1(SCISSOR_1, (639ull << 16) | (479ull << 48)); flush();
    spr(0x80000000, 0, 0, 640, 480);
    for (int y = 1; y < 24; y += 2) spr(0x80808080, 280, y, 320, y + 1);
    flush();
    for (int y = 0; y < 24; y++) { for (int x = 320 + (y & 1); x < 360; x += 2) spr(0x80808080, x, y, x + 1, y + 1); flush(); }
    for (int i = 0; i < 8; i++) {
        fill(TA_TR, 0, 1);
        ad1(FRAME_1, 10ull << 16); ad1(SCISSOR_1, (639ull << 16) | (479ull << 48));
        spr(0x80008000, 100 + 20 * i, 300, 110 + 20 * i, 310); flush();
    }
    ad1(FRAME_1, t_fbp[0] | (10ull << 16)); ad1(SCISSOR_1, (639ull << 16) | (479ull << 48)); flush();
    spr(0x80800000, 0, 0, 640, 480); flush();
    ad1(TEX0_1, (10ull << 14) | (10ull << 26) | (9ull << 30));
    giftag(2, 6 | (1 << 4) | (1 << 8), 3, 0x531);
    for (int i = 0; i < 2; i++) {
        qw(0x80ull | (0x80ull << 32), 0x80ull | (0x80ull << 32)); qw((uint64_t)((280 + i * 80) * 16) | ((uint64_t)(i * 24 * 16) << 32), 0);
        qw((uint64_t)(2048 + i * 640) * 16 | ((uint64_t)(2048 + i * 384) * 16 << 32), 70000);
    }
    flush();
    flip3();
}
static int case35(void) {
    const uint32_t g0 = ta_guard_n, own = gs_pvr_stats.cap_own;
    gspriv[0x80 >> 3] = (2559ull << 32) | (479ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    for (int i = 0; i < 6; i++) { frame35(); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    int lo = 63, hi = 0, wrong = 0;                      /* of what must be white, of what must be black: the darkest, the brightest channel, of 63 */
    for (int y = 0; y < 24; y++) for (int x = 0; x < 80; x++) {
        const int white = x < 40 ? y & 1 : !((x ^ y) & 1), p = (int)px(8 * x + 4, 16 * y + 8), c[3] = { p >> 11 & 31, p >> 5 & 63, p & 31 };
        for (int i = 0; i < 3; i++) {
            const int full = i == 1 ? 63 : 31, d = white ? full - c[i] : c[i];
            if (white && 63 * c[i] / full < lo) lo = 63 * c[i] / full;
            if (!white && 63 * c[i] / full > hi) hi = 63 * c[i] / full;
            wrong += d > 1;
        }
    }
    const uint32_t cfg = PVR_GET(PVR_SCALER_CFG) & 0xFFFF, o = gs_pvr_stats.cap_own - own;
    const int ok = !wrong && ta_guard_n == g0 && ta_last.flushes == 8 && o >= 6 * 8 && cfg == 0x400;
    printf("PVRSTRM: case 35 white >= %d black <= %d of 63, wrong %d of 5760, in place %u, scaler %03x, guard %u flushes %u: %s\n", lo, hi, wrong, (unsigned)o, (unsigned)cfg,
           (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    return !ok;
}
static int case24(void) {
    const uint32_t g0 = ta_guard_n;
    band = 8; nlast = 40; nv = 100; cover = 0;
    for (int i = 0; i < 12; i++) { frame(2); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    int small = 0; for (int i = 0; i < 24; i++) small += near565(px(212 + 8 * i, L(80)), 0x80800080);
    const uint32_t red = px(320, L(400)), y_in = px(320, L(40)), y_out = px(100, L(40)), pt = px(320, L(444)), g = px(320, L(200)), o = px(100, L(200));
    const int ok = (red >> 11) > 20 && (red >> 5 & 63) < 8 && near565(y_in, 0x80008080) && !(y_out >> 11) && pt == 0xFFFF && small == 24 && (g >> 5 & 63) > 20 && (o >> 5 & 63) < 20 &&
                   ta_guard_n == g0 && !ta_last.flushes;
    printf("PVRSTRM: case 24 red %04x yellow %04x outside %04x punch-through %04x small %d window %04x outside %04x guard %u flushes %u: %s\n", (unsigned)red, (unsigned)y_in, (unsigned)y_out,
           (unsigned)pt, small, (unsigned)g, (unsigned)o, (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static void test(uint64_t v) { ad1(TEST_1, v); flush(); }
#define ZGE ((1ull << 16) | (2ull << 17))
#define ZGT ((1ull << 16) | (3ull << 17))
static void pt_strip(uint32_t rgba, int x0, int x1, uint32_t z) {   /* the punch-through list: alpha test, vertex 0 (lines 440-448) fails it */
    test(1ull | (5ull << 1) | (0x40ull << 4) | ZGE);
    giftag(8, 4, 2, 0x51);
    for (int i = 0; i < 8; i++) {
        const int y = i & 1 ? 440 : 350, x = x0 + (x1 - x0) * (i / 2) / 3;
        qw((rgba & 255) | ((uint64_t)(rgba >> 8 & 255) << 32), (rgba >> 16 & 255) | ((uint64_t)(i ? rgba >> 24 : 0) << 32));
        qw((uint64_t)(2048 + x) * 16 | ((uint64_t)(2048 + y) * 16 << 32), z);
    }
    flush(); test(ZGE);
}
static int frame25(int c, int full) {   /* returns 1 when a flush came where the case wants it */
    int cut = 0;
    ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad1(PRMODECONT, 1); ad1(ALPHA_1, 0x44); test(ZGE);
    layer(full ? 50 : 2, 100, 0x80400000, 0, 1000);
    layer(full ? 50 : 2, 100, 0x00FFFFFF, 1, 2000);
    if (c == 27) vu_packet(0, 120, 0);
    else {
        const uint32_t f0 = ta_cur.flushes;
        strip(4, 0x800000FF, 0, 0, 350, 640, 440, 50000);                                    /* red, opaque */
        if (c == 26) { for (int i = 0; i < 4000 && ta_cur.flushes == f0; i++) strip(100, 0x800000FF, 0, 0, 350, 640, 440, 50000); cut = ta_cur.flushes == f0 + 1; }
        pt_strip(0x8000FF00, 100, 600, 50000);                                               /* green on it at its depth */
        if (c == 25) {
            strip(4, 0x80FF00FF, 1, 500, 350, 600, 440, 50000);                              /* a translucent layer on that: magenta */
            strip(4, 0x8000FFFF, 0, 400, 350, 500, 440, 50000);                              /* opaque: yellow */
            test(ZGT); strip(4, 0x80FFFFFF, 0, 300, 350, 400, 440, 50000); test(ZGE);        /* GREATER: not nearer, hidden */
            strip(4, 0x80FFFFFF, 1, 200, 350, 300, 440, 49900);                              /* behind: hidden */
            pt_strip(0x80FFFF00, 420, 480, 50000);                                           /* a second step: cyan on the yellow */
        }
    }
    dc_gs_pvr_flip();
    return cut;
}
/* 25: punch-through on a late opaque strip at one depth; 26: a cut while an opaque state goes on in the translucent list; 27: a VU1
 * packet is the first opaque draw after the end of the opaque list */
static int case25(int c, int full) {
    const uint32_t g0 = ta_guard_n; int cut = 0;
    band = 8; vu_ref = 0;
    for (int i = 0; i < 12; i++) { cut += frame25(c, full); vu_ref += c == 27 && vu_took != 1; vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    static const uint32_t want[7] = { 0x800000FF, 0x8000FF00, 0x8000FF00, 0x8000FF00, 0x80FF00FF, 0x8000FFFF, 0x80FFFF00 };
    static const int at[7] = { 50, 150, 250, 350, 550, 410, 450 };
    int bad = ta_guard_n != g0 || vu_ref || (int)ta_last.flushes != (c == 26) || (c == 26 && cut != 12);
    uint32_t p[7];
    for (int i = 0; i < 7; i++) {
        p[i] = px(at[i], L(c == 27 ? 200 : 400));
        const uint32_t w = c == 27 || (c == 26 && i > 1) || (!full && i == 5) ? 0x8000FF00 : want[i];
        if (((p[i] >> 11) > 20) != ((w & 255) > 128) || ((p[i] >> 5 & 63) > 40) != ((w >> 8 & 255) > 128) || ((p[i] & 31) > 20) != ((w >> 16 & 255) > 128)) bad = 1;
    }
    printf("PVRSTRM: case %d pool %s red %04x green %04x %04x %04x magenta %04x yellow %04x cyan %04x cut %d refused %d flushes %u: %s\n", c, full ? "full" : "small",
           (unsigned)p[0], (unsigned)p[1], (unsigned)p[2], (unsigned)p[3], (unsigned)p[4], (unsigned)p[5], (unsigned)p[6], cut, vu_ref, (unsigned)ta_last.flushes, bad ? "FAIL" : "ok");
    dc_gs_pvr_report();
    return bad;
}
/* 38: one column, x0 to x1, lines y0 to y1, z 50000, by writer w */
enum { W_N = 8 };
/* the last writer: src/platform/dc_quad.c's textured quads over this file's copy of what dc_vu1_native.c gives it (the strip batch) */
int dc_vu1_ta_on = 1; dc_vu1_ta_t dc_vu1n_fb_k; uint32_t dc_vu1n_fb_last[12], dc_vu1n_fb_n, dc_vu1n_fb_gen; const uint32_t *dc_vu1n_fb_g; volatile uint32_t dc_vu1_ta_sopen;
uint32_t dc_vu1n_run_room(const uint32_t *tag) { return dc_vu1_ta_sopen && gs_pvr_vu_fuse2(tag, &dc_vu1n_fb_k, 1) ? TA_CHUNK : 0; }
int dc_vu1n_run_open(const uint32_t *tag, int st) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (!gs_pvr_vu_open(tag, k, st)) return 0;
    ++dc_vu1n_fb_gen; k->ntri = 0; k->pre = 0; k->last = NULL; return 1;
}
void dc_vu1_ta_close(void) { if (dc_vu1_ta_sopen) gs_pvr_vu_end(&dc_vu1n_fb_k, dc_vu1n_fb_g, dc_vu1n_fb_n); dc_vu1_ta_sopen = 0; }
static float vu_z;                                                                           /* the 1 / w of the VU1 columns, without steps */
static void quads(uint32_t rgba, int x0, int x1, int y0, int y1, uint32_t z) {
    static dc_vu1_t v; static uint32_t in[56]; volatile float w = 1.0f / vu_z; int e = -8;
    union { float f; uint32_t u; } a = { w };
    for (a.u -= 8; e < 8; e++, a.u++) { w = a.f; if (1.0f / w == vu_z) break; }              /* the w whose reciprocal that is */
    if (e == 8 || !vu_z) { vu_ref += 100; return; }
    v.mem[508].f[0] = v.mem[509].f[1] = v.mem[511].f[3] = w;
    v.mem[730].f[0] = v.mem[730].f[1] = v.mem[730].f[3] = 1.0f; v.mem[731].f[0] = v.mem[731].f[1] = 2048.02f; v.mem[731].f[2] = (float)(int32_t)z;
    v.mem[218].f[0] = v.mem[218].f[1] = 0.5f; v.mem[218].f[3] = 255.0f; v.mem[220].u[0] = v.mem[221].u[0] = 1; v.mem[506].f[3] = 1.0f; v.mem[507].f[3] = 1.0e6f;
    static int up; if (!up) {                                                                /* a white texture (16 x 16, behind the depth buffer) and its record */
        static struct { pvtx_hdr_t h; pvtx_rec_t r; uint16_t t[256] __attribute__((aligned(32))); } pack __attribute__((aligned(32)));
        static uint64_t white[128]; memset(white, 255, sizeof white); memset(pack.t, 255, sizeof pack.t);
        const uint64_t key = pvr_hash(white, sizeof white); const uint32_t at = (uint32_t)((uintptr_t)pack.t - (uintptr_t)&pack);
        pack.h = (pvtx_hdr_t){ PVTX_MAGIC, PVTX_VERSION, 1, sizeof(pvtx_hdr_t), at, sizeof pack.t, 1, 0 };
        pack.r = (pvtx_rec_t){ .hhi = (uint32_t)(key >> 32), .hlo = (uint32_t)key, .usize = sizeof white, .twth = 4 | 4 << 4, .kind = PVTX_TEX, .flags = 2 << PVTX_FL_AMIN_SHIFT, .fmt = PVR_TXRFMT_RGB565, .size = sizeof pack.t };
        up = 1; if (at & 31 || gs_pvr_attach_pack(&pack, sizeof pack)) vu_ref += 1000;
        ad1(0x50, (0x3800ull << 32) | (1ull << 48)); ad1(0x51, 0); ad1(0x52, 16 | (16ull << 32)); ad1(0x53, 0);
        qw(64 | (1ull << 15) | (2ull << 58), 0); for (int i = 0; i < 64; i++) qw(~0ull, ~0ull); flush();
    }
    ad1(TEX0_1, 0x3800ull | (1ull << 14) | (4ull << 26) | (4ull << 30)); ad1(0x1B, 1 << 4); ad1(PRMODECONT, 0); flush();
    in[0] = 4; in[3] = 832; in[4] = 0x8004; in[5] = 0x30024000u; in[6] = 0x412;
    for (int h = 0; h < 2; h++) {                                                            /* two of them side by side: the second one joins the first one's batch */
        const float xa = (float)(x0 + (x1 - x0) * h / 2), xb = (float)(x0 + (x1 - x0) * (h + 1) / 2);
        for (int i = 0; i < 4; i++) {
            uint32_t *const q = in + 8 + 12 * i; float *const f = (float *)q;
            f[0] = i & 2 ? xb : xa; f[1] = (float)(i & 1 ? y1 : y0); f[2] = 0.0f;
            for (int j = 0; j < 4; j++) q[4 + j] = rgba >> 8 * j & 255;
        }
        vu_ref += !dc_quad_draw(&v, in);
    }
    dc_vu1_ta_close(); ad1(PRMODECONT, 1); flush();
}
static void col(int w, uint32_t rgba, int x0, int x1, int y0, int y1, uint32_t z) {
    static const uint8_t PR[W_N] = { 4, 3, 5, 6, 4, 4, 4 }, NV[W_N] = { 4, 6, 4, 2, 10, 4, 4 };
    if (w == W_N - 1) { quads(rgba, x0, x1, y0, y1, z); return; }
    static const uint8_t V[W_N][10] = { { 0, 1, 2, 3 }, { 0, 1, 2, 2, 1, 3 }, { 0, 1, 3, 2 }, { 0, 3 }, { 0, 1, 2, 3, 0, 1, 2, 3, 1, 2 }, { 0, 1, 2, 3 }, { 0, 1, 2, 3 } };   /* corner: bit 0 low, bit 1 right */
    const uint32_t n = NV[w], vu = w >= 5;
    const uint32_t cw[4] = { rgba & 255, rgba >> 8 & 255, rgba >> 16 & 255, rgba >> 24 };
    giftag(n, PR[w], vu ? 3 : 2, vu ? 0x412 : 0x51);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t c = V[w][i], x = (2048 + (uint32_t)(c & 2 ? x1 : x0)) * 16, y = (2048 + (uint32_t)(c & 1 ? y1 : y0)) * 16;
        if (vu) qw(0, 0x3F800000u);
        qw(cw[0] | (uint64_t)cw[1] << 32, cw[2] | (uint64_t)cw[3] << 32);
        qw(x | (uint64_t)y << 32, (vu ? z << 4 : z) | (w == 4 && (i == 4 || i == 5 || i == 8) ? 1ull << 47 : 0));   /* 4: ADC, the strip ends and starts again */
    }
    if (!vu) { flush(); return; }
    static dc_vu1_ta_t k; memset(&k, 0, sizeof k);
    k.ndraw = n - 2; k.amin = 128;
    vu_took = gs_pvr_vu_begin((const uint32_t *)pk, &k); vu_ref += vu_took != 1;
    if (vu_took != 1) { flush(); return; }
    k.own = w == 6;
    const uint32_t *v = (const uint32_t *)pk + 4;
    vu_z = ((float)(int32_t)(z >> 1) * 2.0f - k.zsub) * k.zmul + k.zadd;
    const float zv = (((float)(int32_t)(z >> 1) * 2.0f - k.zsub) * k.zmul + k.zadd) * (k.own && k.zf > 0.0f ? k.zf : 1.0f);   /* (0: a gs_pvr.c that does it at the send) */
    for (uint32_t i = 0; i < n; i++, v += 12) {
        if (k.d == k.dend) gs_pvr_vu_grow(&k);
        float *d = (float *)k.d;
        k.d[0] = i == n - 1 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX;
        d[1] = ((float)(int)v[8] - k.ofx) * k.kx; d[2] = ((float)(int)v[9] - k.ofy) * k.ky; d[3] = zv; d[4] = d[5] = 0;
        k.d[6] = 0xFF000000u | cw[0] * 255 / 128 << 16 | cw[1] * 255 / 128 << 8 | cw[2] * 255 / 128; k.d[7] = 0; k.last = k.d; k.d += 8; k.nput++;
    }
    k.ntri = n - 2; k.pre = 3;
    gs_pvr_vu_end(&k, (const uint32_t *)pk + 4, n); pq = 0;
}
static int case38(void) {
    const uint32_t g0 = ta_guard_n; uint32_t p[3 * W_N], sum = 2166136261u; int bad = 0;
    band = 8; vu_ref = 0;
    for (int f = 0; f < 12; f++) {
        ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
        ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(SCISSOR_1, (639ull << 16) | (447ull << 48));
        ad1(PRMODECONT, 1); ad1(ALPHA_1, 0x44); test(ZGE);
        layer(50, 100, 0x80400000, 0, 1000); layer(50, 100, 0x00FFFFFF, 1, 2000);
        strip(4, 0x800000FF, 0, 0, 350, 640, 440, 50000);                                    /* red, opaque, late */
        pt_strip(0x8000FF00, 0, 640, 50000);                                                 /* green: the first step */
        for (int w = 0; w < W_N; w++) {
            col(w, 0x80FF00FF, 16 + 72 * w, 56 + 72 * w, 350, 440, 50000);                   /* magenta */
            if (w == 3) { strip(4, 0x800000FF, 0, 600, 350, 640, 440, 50000); pt_strip(0x8000FF00, 610, 620, 50000); }   /* the second step between them */
            col((w + 1) % W_N, 0x80FFFF00, 16 + 72 * w, 56 + 72 * w, 400, 440, 50000);       /* cyan on its lower half */
        }
        strip(4, 0x8000FFFF, 0, 0, 350, 600, 440, 49900);                                    /* yellow, behind: nowhere */
        test(ZGT); for (int w = 0; w < W_N; w++) col(w, 0x8000FFFF, 72 * w, 72 * w + 72, 350, 440, 50000);   /* yellow, GREATER: nowhere */
        test(ZGE); dc_gs_pvr_flip(); vid_waitvbl();
    }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    for (int i = 0; i < 3 * W_N; i++) {
        const int w = i / 3, k = i % 3;
        p[i] = px(k == 2 ? 64 + 72 * w : 36 + 72 * w, L(k ? 420 : 375));                     /* the column, its lower half, green beside it */
        bad |= ((p[i] >> 11) > 20) != (k == 0) || ((p[i] >> 5 & 63) > 40) != (k > 0) || ((p[i] & 31) > 20) != (k < 2);
    }
    for (int y = 0; y < 480; y += 2) for (int x = 0; x < 640; x++) sum = (sum ^ px(x, y)) * 16777619u;
    bad |= ta_guard_n != g0 || vu_ref || ta_last.flushes || dc_quad_stats.drawn != 12 * 6;
    printf("PVRSTRM: case 38");
    for (int i = 0; i < 3 * W_N; i++) printf("%s%04x", i % 3 ? " " : ", ", (unsigned)p[i]);
    printf(" quads %lu (outside %lu, undrawn %lu) refused %d flushes %u picture %08lx: %s\n", (unsigned long)dc_quad_stats.drawn, (unsigned long)dc_quad_stats.out, (unsigned long)dc_quad_stats.undrawn, vu_ref, (unsigned)ta_last.flushes, (unsigned long)sum, bad ? "FAIL" : "ok");
    dc_gs_pvr_report();
    return bad;
}
/* 36: the segment table fills (draws into two targets in turn) while an opaque state draws in the translucent list: where that draw
 * finds the table full, seg_ensure cuts the scene, and it must go to the opaque list again with its header (boss stages, 2026-12-24:
 * the header went to the translucent list as its first one, whose end the TA then signals as the opaque list's: the render never
 * starts). late: cuts at the screen's draw. A spill opens no segment
 * (0f7f3da0e), so the draws alone fill the table, and the cut falls on it in every frame; the layers added in some frames only vary the pool. */
static void small_strip(uint64_t fbp) {
    ad1(FRAME_1, fbp | (4ull << 16)); ad1(SCISSOR_1, (255ull << 16) | (255ull << 48));
    ad1(PRMODECONT, 1); strip(4, 0x80404040, 0, 0, 0, 256, 64, 1000);
}
static void red_strip(void) { screen_on(1); strip(4, 0x800000FF, 0, 0, 350, 640, 440, 50000); }
static int case36(void) {
    const uint32_t g0 = ta_guard_n; int cut = 0, late = 0;
    band = 8;
    for (int f = 0; f < 12; f++) {
        ad1(ZBUF_1, 280); screen_on(1);
        ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32));
        ad1(PRMODECONT, 1); ad1(ALPHA_1, 0x44); test(ZGE);
        layer(50, 100, 0x80400000, 0, 1000);
        layer(50 + 13 * (f & 3), 100, f < 4 ? 0x00FFFFFF : 0x10400000, 1, 2000);              /* f < 4: depth masks, which the new scene takes along: they begin its
                                                                                               * translucent list, and only the strip is lost. Else the list begins with it */
        red_strip();
        const uint32_t f0 = ta_cur.flushes;
        for (int i = 0; i < 200 && ta_cur.flushes == f0; i++) {
            small_strip(0x8C);
            const uint32_t f1 = ta_cur.flushes;
            red_strip();
            late += ta_cur.flushes != f1;
        }
        cut += ta_cur.flushes == f0 + 1;
        strip(4, 0x80008000, 0, 0, 100, 640, 300, 50000);                                    /* green, opaque */
        dc_gs_pvr_flip(); vid_waitvbl();
    }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t r = px(320, 400), g = px(320, 210), b = px(320, 40);
    const int ok = cut == 12 && late && ta_guard_n == g0 && (r >> 11) > 20 && (r >> 5 & 63) < 20 && (g >> 5 & 63) > 20 && (g >> 11) < 8 && (b & 31) > 8 && (b >> 11) < 8;
    printf("PVRSTRM: case 36 red %04x green %04x blue %04x cut %d (%d at the screen's draw) guard %u: %s\n", (unsigned)r, (unsigned)g, (unsigned)b, cut, late, (unsigned)(ta_guard_n - g0), ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
/* Every list larger than the pool, and punch-through and opaque draws again after their lists' ends: further passes (gs_pvr.c pass_next) */
static void frame28(int rounds) {
    ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(SCISSOR_1, (639ull << 16) | (447ull << 48));
    ad1(PRMODECONT, 1); ad1(ALPHA_1, 0x44); test(ZGE);
    strip(4, 0x80400000, 0, 0, 0, 640, 448, 1000);                                           /* blue ground */
    strip(4, 0x800000FF, 0, 0, 0, 200, 340, 60000);                                          /* red, near */
    for (int r = 0; r < rounds; r++) {
        pstrips(43);                                                                         /* more than the pool: it streams */
        layer(43, 100, 0x00FFFFFF, 1, 2000);                                                 /* the pool full again: its list ends, this one streams */
        strip(4, 0x80008000, 0, 0, 0, 640, 340, 50000);                                      /* green behind the red, opaque */
        pt_strip(0x8000FF00, 100, 600, 50000 + (uint32_t)r);                                 /* a new pass (or a cut) */
    }
    strip(4, 0x80008080, 0, 0, 0, 640, 340, 40000);                                          /* yellow behind both: hidden, the depth is kept */
    strip(4, 0x80FFFFFF, 1, 0, 0, 640, 340, 30000);                                          /* a layer behind: hidden */
    strip(4, 0x80FF00FF, 1, 420, 0, 640, 340, 55000);                                        /* a layer before the green: magenta */
    pt_strip(0x800000FF, 300, 600, 51000);                                                   /* red on the last green one */
    dc_gs_pvr_flip();
}
static int case28(int c) {
    const uint32_t g0 = ta_guard_n;
    band = 8;
    for (int i = 0; i < 12; i++) { frame28(c == 28 ? 1 : c == 29 ? 3 : 5); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    static const uint32_t want[5] = { 0x80000080, 0x80008000, 0x80800080, 0x80008000, 0x80000080 };   /* (near565: 0x80 = full) */
    static const int at[5][2] = { { 100, 200 }, { 300, 200 }, { 520, 200 }, { 200, 400 }, { 450, 400 } };
    int bad = ta_guard_n != g0 || (c < 30 ? ta_last.flushes || (int)ta_last.passes != (c == 28 ? 1 : 3) : !ta_last.flushes || ta_last.passes < 3);
    uint32_t p[5];
    for (int i = 0; i < 5; i++) { p[i] = px(at[i][0], L(at[i][1])); if (c < 30 || i > 1) bad |= !near565(p[i], want[i]); }   /* (after a cut the yellow covers the red and the green) */
    printf("PVRSTRM: case %d red %04x green %04x magenta %04x punch-through %04x %04x guard %u passes %u flushes %u: %s\n", c, (unsigned)p[0], (unsigned)p[1], (unsigned)p[2], (unsigned)p[3],
           (unsigned)p[4], (unsigned)(ta_guard_n - g0), (unsigned)ta_last.passes, (unsigned)ta_last.flushes, bad ? "FAIL" : "ok");
    dc_gs_pvr_report();
    return bad;
}
/* Windows (user clips) that change in every list, over further passes and, 32, a cut: PVR-GUARD "clip change right behind a drawn strip" (gs_pvr.c clip_to) */
static void window(int x0, int x1) { ad1(SCISSOR_1, (uint64_t)x0 | (uint64_t)x1 << 16 | (447ull << 48)); flush(); }
static void frame31(int rounds) {
    ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); window(0, 639);
    ad1(PRMODECONT, 1); ad1(ALPHA_1, 0x44); test(ZGE);
    strip(4, 0x80FF0000, 0, 0, 0, 640, 448, 1000);                                           /* blue ground */
    for (int r = 0; r < rounds; r++) {
        window(0, 639);
        pstrips(43);
        layer(43, 100, 0x00FFFFFF, 1, 2000);
        window(160, 319); strip(4, 0x8000FF00, 0, 0, 0, 640, 340, 50000);                    /* green, opaque */
        window(320, 479); pt_strip(0x8000FF00, 0, 640, 50000 + (uint32_t)r);
        window(480, 639); strip(4, 0x80FF00FF, 1, 0, 0, 640, 340, 55000);                    /* magenta, a layer */
        window(320, 479); strip(4, 0x800000FF, 1, 0, 0, 640, 340, 55000);                    /* red, a layer */
    }
    window(0, 639);
    dc_gs_pvr_flip();
}
static int case31(int c) {
    const uint32_t g0 = ta_guard_n;
    band = 8;
    for (int i = 0; i < 12; i++) { frame31(c == 31 ? 2 : 5); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    static const uint32_t want[6] = { 0x80800000, 0x80008000, 0x80000080, 0x80800080, 0x80800000, 0x80008000 };
    static const int at[6][2] = { { 100, 200 }, { 240, 200 }, { 400, 200 }, { 560, 200 }, { 240, 400 }, { 400, 400 } };
    int bad = ta_guard_n != g0 || (c == 31 ? ta_last.flushes || ta_last.passes != 2 : !ta_last.flushes);
    uint32_t p[6];
    for (int i = 0; i < 6; i++) { p[i] = px(at[i][0], L(at[i][1])); bad |= !near565(p[i], want[i]); }
    printf("PVRSTRM: case %d windows %04x %04x %04x %04x low %04x %04x guard %u passes %u flushes %u: %s\n", c, (unsigned)p[0], (unsigned)p[1], (unsigned)p[2], (unsigned)p[3],
           (unsigned)p[4], (unsigned)p[5], (unsigned)(ta_guard_n - g0), (unsigned)ta_last.passes, (unsigned)ta_last.flushes, bad ? "FAIL" : "ok");
    dc_gs_pvr_report();
    return bad;
}
static int left33;                       /* opaque entries left at the flip; -1: the pool was not full */
static void frame33(int odd) {
    ad1(FRAME_1, 10ull << 16); ad1(ZBUF_1, 280);
    ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); window(0, 639);
    ad1(PRMODECONT, 1); ad1(ALPHA_1, 0x44); test(ZGE);
    strip(4, odd ? 0x80800000 : 0x80800080, 0, 0, 0, 640, 448, 2000);                        /* blue ground, magenta in every other frame */
    strip(4, 0, 1, 440, 0, 640, 448, 60000);                                                 /* a mask */
    strip(4, 0x80008000, 0, 0, 100, 640, 300, 3000);                                         /* green */
    for (int i = 0; i < 400 && !ta_is_open; i++) strip(100, 0x800000FF, 0, 0, 0, 640, 56, 1000);   /* hidden, until the list streams */
    while (ta_room(TA_OP) < 40) strip(20, 0x800000FF, 0, 0, 0, 640, 56, 1000);
    for (int i = 0; i < 400 && ta_used - ta_nfree < TA_NCHUNKS && ta_free_chunks(); i++) strip(100, 0x00FFFFFF, 1, 0, 0, 640, 56, 1000);
    strip((int)ta_room(TA_OP) - 1 - 7, 0x800000FF, 0, 0, 0, 640, 56, 1000);
    left33 = ta_is_open && ta_used - ta_nfree == TA_NCHUNKS ? (int)ta_room(TA_OP) : -1;
    dc_gs_pvr_flip();
}
static int case33(void) {
    const uint32_t g0 = ta_guard_n; int set = 0;
    for (int i = 0; i < 12; i++) { frame33(i & 1); set += left33 >= 5 && left33 < 10; vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t a = px(320, L(50)), b = px(320, L(200)), c = px(320, L(400)), d = px(540, L(400));
    const int ok = set == 12 && near565(d, 0x80800000) && near565(a, 0x80800000) && near565(b, 0x80008000) && near565(c, 0x80800000) && ta_guard_n == g0 && !ta_last.flushes;
    printf("PVRSTRM: case 33 picture %04x %04x %04x %04x entries left %d (%d of 12 frames) guard %u flushes %u: %s\n", (unsigned)a, (unsigned)b, (unsigned)c, (unsigned)d, left33, set,
           (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static void frame34(void) {
    begin3(); target(t_fbp[1], 8);
    giftag(2, 6, 2, 0x51);                                                                   /* the other target: cleared, nothing else */
    for (int j = 0; j < 2; j++) { qw(0x80ull | (0x80ull << 32), 0x80ull << 32); qw((uint64_t)(2048 + j * 512) * 16 | ((uint64_t)(2048 + j * 448) * 16 << 32), 0); }
    flush();
    target(t_fbp[0], 10); test(ZGE);
    strip(4, 0x80800000, 0, 0, 0, 640, 448, 2000);                                           /* blue ground */
    strip(4, 0, 1, 0, 0, 200, 448, 60000); strip(4, 0, 1, 440, 0, 640, 448, 60000);          /* masks: window x 200-440 */
    while (ta_room(TA_OP) < 40) strip(20, 0x800000FF, 0, 0, 0, 640, 56, 1000);
    for (int i = 0; i < 2000 && ta_free_chunks(); i++) strip(100, 0x00FFFFFF, 1, 0, 0, 640, 56, 1000);
    strip((int)ta_room(TA_OP) - 1 - 7, 0x800000FF, 0, 0, 0, 640, 56, 1000);
    left33 = !ta_free_chunks() && !ta_cur.flushes ? (int)ta_room(TA_OP) : -1;
    ad1(TEX0_1, (t_fbp[1] * 32ull) | (8ull << 14) | (10ull << 26) | (9ull << 30));
    giftag(2, 6 | (1 << 4) | ABE | (1 << 8), 3, 0x531);                                       /* (translucent list: behind the masks) */
    for (int i = 0; i < 2; i++) {
        qw(0x80ull | (0x80ull << 32), 0x80ull | (0x80ull << 32)); qw((uint64_t)(i * 512 * 16) | ((uint64_t)(i * 64 * 16) << 32), 0);
        qw((uint64_t)(2048 + i * 512) * 16 | ((uint64_t)(2048 + 100 + i * 64) * 16 << 32), 50000);
    }
    flush(); flip3();
}
static int case34(void) {
    const uint32_t g0 = ta_guard_n; int set = 0;
    for (int i = 0; i < 12; i++) { frame34(); set += left33 >= 5 && left33 < 10; vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t in = px(320, L(132)), out = px(100, L(132)), low = px(320, L(400));
    const int ok = set == 12 && near565(in, 0x80008080) && near565(out, 0x80800000) && near565(low, 0x80800000) && ta_guard_n == g0 && ta_last.flushes == 1;
    printf("PVRSTRM: case 34 sample %04x masked %04x ground %04x entries left %d (%d of 12 frames) guard %u flushes %u: %s\n", (unsigned)in, (unsigned)out, (unsigned)low, left33, set,
           (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static int few37;                        /* 1: the picture lies in the pool whole (some 400 entries), not streamed */
static int frame37(int more) {   /* returns 1 when the picture was closed at the end of the first chain */
    begin3(); ad1(TEST_1, (1ull << 16) | (2ull << 17)); flush();
    target(0, 8);
    band = 8; layer(few37 ? 4 : 60, 100, 0x80400000, 0, 1000); if (few37) layer(8, 4, 0x80400000, 0, 1000);
    strip(4, 0x80000080, 0, 0, 100, 512, 132, 5000);                                         /* red, lines 100-131 */
    const int open = few37 ? !ta_is_open && ta_used > ta_nfree : ta_is_open;
    dc_gs_pvr_chain_end();
    const int shut = open && !ta_is_open && (!few37 || ta_used == ta_nfree);
    if (more) { target(0, 8); strip(4, 0x80008000, 0, 0, 132, 512, 164, 5000); strip(4, 0x80008080, 0, 0, 100, 512, 112, 2000); }   /* green, 132-163; yellow behind the red one, 100-111 */
    target(0x70, 10); sample(0, 8, 100, 300);
    target(0, 8); ad1(TEST_1, (1ull << 16) | (1ull << 17)); strip(4, 0x80000000, 0, 0, 0, 512, 448, 0); flush();   /* the copy packet's clear for the next picture: no late draw */
    dc_gs_pvr_chain_end();
    flip3();
    return shut;
}
static int case37(void) {
    extern int gs_pvr_ce_wary;
    const uint32_t g0 = ta_guard_n; int n = 0, bad = 0;
    gs_pvr_ce_wary = 2;
    for (int i = 0; i < 12; i++) { const int c = frame37(0); n += c; bad += c != (i >= 2); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t a = px(300, L(316)), b = px(300, L(348));
    const int c1 = frame37(1); vid_waitvbl();
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t c = px(300, L(316)), d = px(300, L(348)); const int k = gs_pvr_ce_wary, c2 = frame37(1); vid_waitvbl();
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t e = px(300, L(348)), hid = px(300, L(306));
    const int ok = n == 10 && !bad && near565(a, 0x80000080) && near565(b, 0x80400000) && c1 && near565(c, 0x80000080) && near565(d, 0x80008000) && k == 600 && !c2 && near565(e, 0x80008000) && near565(hid, 0x80000080)
                   && ta_guard_n == g0;
    printf("PVRSTRM: case 37 closed early %d of 12 (%d wrong) red %04x ground %04x; drawn into: %04x %04x wary %d, then closed %d %04x, behind the red %04x guard %u: %s\n", n, bad, (unsigned)a, (unsigned)b,
           (unsigned)c, (unsigned)d, k, c2, (unsigned)e, (unsigned)hid, (unsigned)(ta_guard_n - g0), ok ? "ok" : "FAIL");
    gs_pvr_ce_wary = 0; few37 = 1; n = 0;
    for (int i = 0; i < 12; i++) { n += frame37(0); vid_waitvbl(); }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t f = px(300, L(316)), g = px(300, L(348)); const int ok2 = n == 12 && !gs_pvr_ce_wary && near565(f, 0x80000080) && near565(g, 0x80400000) && ta_guard_n == g0;
    printf("PVRSTRM: case 37 in the pool: closed early %d of 12 red %04x ground %04x wary %d: %s\n", n, (unsigned)f, (unsigned)g, gs_pvr_ce_wary, ok2 ? "ok" : "FAIL");
    dc_gs_pvr_report();
    gs_pvr_ce_wary = 0;
    return !ok + !ok2;
}
/* 43: the game's order at the end of an update after a cut: masks, a flush, more of the picture, its copy to the display, then its clear in 32-pixel
 * columns for the next picture, before the DISPFB write. The clear is one colour and no scene (clear-only), no second capture is taken for it, and the
 * masks still hide in the picture they belong to. */
static void frame43(uint32_t col) {
    ad1(ZBUF_1, 400); ad1(XYOFFSET_1, (2048 * 16) | ((uint64_t)(2048 * 16) << 32)); ad1(PRMODECONT, 1); ad1(TEST_1, (1ull << 16) | (2ull << 17)); ad1(ALPHA_1, 0x44); flush();
    target(0, 8);
    strip(4, 0x80800080, 0, 0, 0, 512, 64, 1000);
    strip(4, 0, 1, 0, 0, 200, 448, 60000);
    fill(TA_TR, 0, 1);
    target(0, 8);
    for (int i = 0; i < 8; i++) strip(100, 0x80008000, 1, 0, 100, 512, 300, 50000);           /* (large enough to be closed at the chain's end) */
    dc_gs_pvr_chain_end();                                                                    /* the masks are its capture's now */
    target(0x70, 10); ad1(TEST_1, (1ull << 16) | (1ull << 17));
    ad1(TEX0_1, (8ull << 14) | (10ull << 26) | (9ull << 30));
    giftag(2, 6 | (1 << 4) | (1 << 8), 3, 0x531);
    for (int i = 0; i < 2; i++) {
        qw(0x80ull | (0x80ull << 32), 0x80ull | (0x80ull << 32)); qw((uint64_t)(i * 512 * 16) | ((uint64_t)(i * 448 * 16) << 32), 0);
        qw((uint64_t)(2048 + i * 640) * 16 | ((uint64_t)(2048 + i * 448) * 16 << 32), 0);
    }
    flush();
    target(0, 8);
    giftag(32, 6, 2, 0x51);
    for (int i = 0; i < 32; i++) { qw((col & 255) | ((uint64_t)(col >> 8 & 255) << 32), (col >> 16 & 255) | (0x80ull << 32)); qw((uint64_t)(2048 + 32 * ((i + 1) >> 1)) * 16 | ((uint64_t)(2048 + (i & 1) * 448) * 16 << 32), 0); }
    flush();
    gspriv[0x70 >> 3] = 0x70 | (10ull << 9); dc_gs_pvr_priv_write(0x12000070, gspriv);
}
static int case43(void) {
    extern int gs_pvr_ce_wary;
    const uint32_t g0 = ta_guard_n; uint32_t v0 = 0, clr = 0, bg = 0;
    gs_pvr_ce_wary = 0;
    for (int i = 0; i < 16; i++) {
        frame43(i & 1 ? 0x80800000 : 0x80000080); vid_waitvbl();
        if (i == 3) v0 = pvr_mem_available();
        if (i > 3) { clr += gs_pvr_stats.clear_only; bg += gs_pvr_stats.bgcopy; }
    }
    pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
    const uint32_t v1 = pvr_mem_available(), top = px(400, L(32)), hid = px(100, L(200)), map = px(400, L(200)), low = px(400, L(400));   /* the 16th picture stands on the 15th's clear */
    const int ok = near565(top, 0x80800080) && near565(hid, 0x80000080) && near565(map, 0x80008000) && near565(low, 0x80000080) && clr == 12 && v1 >= v0 && ta_guard_n == g0 && ta_last.flushes == 1;
    printf("PVRSTRM: case 43 top %04x masked %04x map %04x ground %04x clears that are no scene %u of 12, copies %u, VRAM free %u -> %u guard %u flushes %u: %s\n", (unsigned)top, (unsigned)hid,
           (unsigned)map, (unsigned)low, (unsigned)clr, (unsigned)bg, (unsigned)v0, (unsigned)v1, (unsigned)(ta_guard_n - g0), (unsigned)ta_last.flushes, ok ? "ok" : "FAIL");
    dc_gs_pvr_report();
    return !ok;
}
static pvr_ptr_t hog_vram(void) {   /* leaves 400 KiB: no room for one more capture (600 KiB) */
    pvr_wait_ready(); pvr_wait_render_done();
    const uint32_t n = pvr_mem_available();
    pvr_ptr_t p = n > 512u << 10 ? pvr_mem_malloc((n - (400u << 10)) & ~31u) : NULL;
    printf("PVRSTRM: VRAM free %u, then %u\n", (unsigned)n, (unsigned)pvr_mem_available());
    return p;
}
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    gspriv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, gspriv);
    int bad = 0;
    for (int i = 0; i < 6; i++) { frame4(20); vid_waitvbl(); }       /* one capture and the small target's buffers; then the VRAM that is left goes */
    pvr_ptr_t hog = hog_vram();
    for (int c = 16; c < 20; c++) bad += case4(c);
    bad += case4(23);
    if (hog) pvr_mem_free(hog);
    for (int i = 0; i < 6; i++) { frame4(16); vid_waitvbl(); }       /* the second capture */
    hog = hog_vram();
    bad += case22(1);
    if (hog) pvr_mem_free(hog);
    bad += case22(0);
    for (int c = 0; c < 16; c++) {
        if (c == 11) c = 15;
        const uint32_t g0 = ta_guard_n; vu_ref = 0;
        band = c == 2 ? 1 : c < 3 ? 5 : 8; nlast = c == 2 ? (int)(45 * TA_OPB_CAP / 24000) : c < 3 ? 45 : c == 3 ? 69 : (int)(40 * (DC_GS_PVR_VBUF >> 10) / 640) + 12; nv = c == 4 || c == 5 ? 480 : 100; cover = c == 5;
        for (int i = 0; i < 12; i++) { if (c < 6) frame(c == 1); else frame2(c); vid_waitvbl(); }
        pvr_wait_ready(); pvr_wait_render_done(); vid_waitvbl(); vid_waitvbl();
        const uint32_t in = px(320, 210), out = px(c == 10 ? 16 : 100, 210), out2 = px(540, 210), op = px(320, 420);
        /* in the window green, outside it the blue ground */
        const int g_in = (in >> 5 & 63) > 20, g_out = (out >> 5 & 63) > 20 || (out2 >> 5 & 63) > 20, red = (op >> 11) > 20;
        const uint32_t guard = ta_guard_n - g0, fl = ta_last.flushes;   /* mid-frame flushes of the last frame */
        const int ok = c >= 6 ? g_in && (c < 8 || (out >> 5 & 63) > 20) && !guard && !vu_ref && fl == (c == 8 ? 2 : 1) : g_in == (c != 5) && !g_out && red == (c == 1) && !guard && (c == 0 || c == 1 || c == 3) == !fl;
        bad += !ok;
        printf("PVRSTRM: case %d window %04x outside %04x %04x low %04x guard %u VU1 packets refused %d flushes %u: %s\n", c, (unsigned)in, (unsigned)out, (unsigned)out2, (unsigned)op, (unsigned)guard, vu_ref, (unsigned)fl, ok ? "ok" : "FAIL");
        dc_gs_pvr_report();
    }
    for (int c = 11; c < 15; c++) bad += case3(c);
    bad += case24();
    bad += case25(25, 0) + case25(25, 1) + case25(26, 1) + case25(27, 1);
    bad += case38();
    bad += case36();
    for (int i = 0; i < 4; i++) { frame(4); vid_waitvbl(); }        /* fills the vertices of one pass, over the matrix for several: the next cases need it written again (a console only: Flycast stores no vertices) */
    bad += case28(28) + case28(29) + case28(30) + case31(31) + case31(32) + case33() + case34();
    bad += case5(0) + case5(1);
    bad += case_trim();
    bad += case35();
    bad += case37();
    bad += case43();
    printf("PVRSTRM: %s\nPVRSTRM: done\n", bad ? "FAIL" : "PASS");
    for (;;) thd_sleep(100);
    return 0;
}
