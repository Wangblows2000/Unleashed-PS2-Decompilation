/* Does the console draw a scene of several passes (pvr_ta.h TA_PASS_MAX) as one scene? BENCH=1 discs only (dc_bench.c, one line in the table)
 * and tests/pvr/pvrtest_pass.c. A 256 x 32 target, one check a tile; scenes of 1 (the test itself), 2, 3 and 4 passes in turn, read back by the CPU.
 *   A  near in the first pass, far in the last one: hidden (region array bit 30, depth kept)       E  drawn in the last pass only
 *   B  far, then near: covered                                                                   F  a punch-through strip in front of the first pass's layer
 *   C  a half transparent layer of the last pass over the first one's colour (bit 28, no flush)     G  the same behind it: hidden
 *   D  drawn in the first pass only: stays (positions kept by TA_LIST_CONT)                        H  overflow blocks of object pointers in every pass
 * Game thread, no scene open, pool empty (else 0: ask again later). out: "PASS2 ok", the tiles that are wrong for each number of passes (0: that
 * scene wrote nothing) and "e" with the error interrupts of the test's scenes (SB_ISTERR: 8 pointers past TA_OL_LIMIT, 4 vertices past theirs), or "no answer": no scene wrote anything, one pass neither (an emulator that keeps render targets to itself). */
#include <stdio.h>
#include <string.h>
#include "pvr_ta.h"
enum { PT_W = 256, PT_H = 32, PT_TINY = 200, PT_OLD = 0x8410 };   /* PT_OLD: written by the CPU before each scene, in none of the pictures */
static void pt_quad(int l, uint32_t argb, float x0, float y0, float x1, float y1, float w, int blend) {   /* w 0: never visible */
    static const uint32_t type[TA_NLISTS] = { [TA_OP] = PVR_LIST_OP_POLY, [TA_PT] = PVR_LIST_PT_POLY, [TA_TR] = PVR_LIST_TR_POLY };
    uint32_t e[8] __attribute__((aligned(32))) = { PVR_CMD_POLYHDR | TA_PCW_STRIP6 | type[l] << 24, w > 0 ? (uint32_t)PVR_DEPTHCMP_GEQUAL << 29 : PVR_DEPTHCMP_NEVER << 29 | 1u << 26,
        (blend || l == TA_PT ? PVR_BLEND_SRCALPHA << 29 | PVR_BLEND_INVSRCALPHA << 26 : PVR_BLEND_ONE << 29 | PVR_BLEND_ZERO << 26) | PVR_FOG_DISABLE << 22 | (uint32_t)(l != TA_OP) << 20 };
    ta_put32(l, e);
    for (int i = 0; i < 4; i++) {
        const float v[3] = { i & 1 ? x1 : x0, i & 2 ? y1 : y0, w > 0 ? w : 1.0f };
        memset(e, 0, sizeof e);
        e[0] = i == 3 ? PVR_CMD_VERTEX_EOL : PVR_CMD_VERTEX; memcpy(e + 1, v, 12); e[6] = argb;
        ta_put32(l, e);
    }
}
static void pt_tile(int l, uint32_t argb, int t, float w, int blend) { pt_quad(l, argb, 32.0f * (float)t, 0, 32.0f * (float)t + 32.0f, 32, w, blend); }
static void pt_send(int more) {                        /* the three lists end with what the pool holds */
    ta_keepz = more;
    for (int l = 0; l < TA_NLISTS; l++) {
        ta_seg_t s; memset(&s, 0, sizeof s);
        s.e[l] = ta_cnt[l];
        ta_send_list(l, &s, 1, 0);
        ta_release(l);
    }
    ta_keepz = 0;
}
static int pt_near(uint32_t p, uint32_t r, uint32_t g, uint32_t b) {   /* 565 against 5 bits each, two steps */
    const int d[3] = { (int)(p >> 11) - (int)r, (int)(p >> 6 & 31) - (int)g, (int)(p & 31) - (int)b };
    for (int i = 0; i < 3; i++) if (d[i] < -2 || d[i] > 2) return 0;
    return 1;
}
static uint16_t pt_got[8];                             /* the middle pixel of each tile, last scene */
static uint32_t pt_scene(pvr_ptr_t to, uint32_t n) {   /* bit t: tile t is wrong; bit 8: not drawn, bit 9: a pass refused, bit 10: nothing written, the pattern is still there, bit 11: something was */
    static const uint8_t want[8][3] = { { 31, 0, 0 }, { 0, 0, 31 }, { 15, 0, 15 }, { 0, 31, 0 }, { 31, 31, 31 }, { 31, 31, 0 }, { 31, 0, 0 }, { 31, 0, 31 } };
    enum { RED = 0xFFFF0000u, GREEN = 0xFF00FF00u, BLUE = 0xFF0000FFu };
    volatile uint16_t *const v = (volatile uint16_t *)to;
    uint32_t bad = 0;
    for (int i = 0; i < PT_W * PT_H; i++) v[i] = PT_OLD;
    if (!ta_open(to, PT_W, PT_H, PT_W, 0)) return 256;
    if (n > 1) ta_strm_begin();
    for (uint32_t p = 0; p < n; p++) {
        pt_quad(TA_OP, 0, 0, 0, 640, 480, 0, 0);       /* every pass starts with an opaque strip in all tiles (gs_pvr.c emit_none) */
        if (!p) {
            pt_tile(TA_OP, RED, 0, 0.5f, 0); pt_tile(TA_OP, RED, 1, 0.1f, 0); pt_tile(TA_OP, RED, 2, 0.1f, 0); pt_tile(TA_OP, GREEN, 3, 0.1f, 0);
            pt_tile(TA_OP, GREEN, 5, 0.1f, 0); pt_tile(TA_TR, RED, 5, 0.2f, 1); pt_tile(TA_OP, GREEN, 6, 0.1f, 0); pt_tile(TA_TR, RED, 6, 0.2f, 1);
        }
        for (int i = 0; i < PT_TINY; i++) pt_quad(TA_OP, GREEN, 226, 2 + (float)(i % 28), 230, 3 + (float)(i % 28), 0.1f + 0.0001f * (float)i, 0);
        if (p == n - 1) {
            pt_tile(TA_OP, GREEN, 0, 0.2f, 0); pt_tile(TA_OP, BLUE, 1, 0.2f, 0); pt_tile(TA_TR, 0x800000FFu, 2, 0.2f, 1); pt_tile(TA_OP, 0xFFFFFFFFu, 4, 0.1f, 0);
            pt_tile(TA_PT, 0xFFFFFF00u, 5, 0.3f, 0); pt_tile(TA_PT, BLUE, 6, 0.15f, 0); pt_tile(TA_OP, 0xFFFF00FFu, 7, 0.5f, 0);
            if (n > 1) ta_strm_last();
        }
        pt_send(p + 1 < n);
        if (p + 1 < n && !ta_pass_begin()) { bad |= 512; ta_strm_last(); break; }
    }
    ta_close();
    ta_wait_idle();
    for (int t = 0; t < 8; t++) pt_got[t] = v[15 * PT_W + 32 * t + 15];
    uint32_t old = 0, wrong = 0;
    for (int t = 0; t < 8; t++) for (int k = 0; k < 9; k++) {   /* nine pixels a tile */
        old += v[(4 + 11 * (k / 3)) * PT_W + 32 * t + 4 + 11 * (k % 3)] == PT_OLD;
        if (!pt_near(v[(4 + 11 * (k / 3)) * PT_W + 32 * t + 4 + 11 * (k % 3)], want[t][0], want[t][1], want[t][2])) wrong |= 1u << t;
    }
    return bad | (old == 72 ? 1024u : 2048u | wrong);
}
_Static_assert(TA_PASS_MAX == 4, "ta_passtest");
extern uint32_t dc_holly_err __attribute__((weak));      /* error bits since boot (dc_kosfast.c); from the test's start only its own, so a hang report's S tells them apart */
static inline int ta_passtest_ready(void) { return !(ta_is_open || ta_cnt[0] | ta_cnt[1] | ta_cnt[2] || ta_free_chunks() < TA_NCHUNKS); }
static int ta_passtest(char *out, size_t size) {
    if (!ta_passtest_ready()) return 0;
    pvr_ptr_t to = pvr_mem_malloc(PT_W * PT_H * 2);
    if (!to) { snprintf(out, size, "PASS2 not run: no VRAM"); return 1; }
    uint32_t clip[TA_NLISTS], bad[TA_PASS_MAX] = { 0 }, any = 0;
    memcpy(clip, ta_end_clip, sizeof clip); memset(ta_end_clip, 0, sizeof clip);
    uint32_t err = 0;
    const uint32_t err0 = &dc_holly_err ? dc_holly_err : 0;
    if (&dc_holly_err) dc_holly_err = 0;
    for (int r = 0; r < 25; r++) for (uint32_t n = 1; n <= TA_PASS_MAX; n++) bad[n - 1] |= pt_scene(to, n);
    if (&dc_holly_err) { err = dc_holly_err; dc_holly_err |= err0; }
    memcpy(ta_end_clip, clip, sizeof clip);
    pvr_mem_free(to);
    if ((bad[0] | bad[1] | bad[2] | bad[3]) == 1024) {     /* no scene wrote anything, one pass neither: says nothing about passes */
        snprintf(out, size, "PASS2 no answer: no picture written to VRAM");
        return 1;
    }
    int o = snprintf(out, size, "PASS2");
    for (uint32_t n = 0; n < TA_PASS_MAX; n++) {
        char s[12]; int k = 0;
        for (int t = 0; t < 11; t++) if (bad[n] >> t & 1) s[k++] = "ABCDEFGH?!0"[t];
        s[k] = 0; any |= (uint32_t)k;
        if (k && o < (int)size) o += snprintf(out + o, size - (size_t)o, " %lu:%s", (unsigned long)n + 1, s);
    }
    any |= err;
    if (err && o < (int)size) o += snprintf(out + o, size - (size_t)o, " e%lx", (unsigned long)err);
    if (o < (int)size) snprintf(out + o, size - (size_t)o, any ? " BAD" : " ok (1 to %u passes, 100 scenes)", TA_PASS_MAX);
    return 1;
}
