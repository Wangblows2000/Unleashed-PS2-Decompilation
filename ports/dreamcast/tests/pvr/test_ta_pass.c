/* Host test of src/pvr/ta_pass.h (tz_pass) on captured TA data (tools/prof/pvr_fill.c, tests/pvr/fill_pads.sh).
 *   test_ta_pass self : random TR lists of tile-aligned rectangles (blend, alpha, depth test / write, user clip, one or two
 *   depths per run, streamed in parts, in two passes or whole) drawn by an exact model before and after: every tile must show the same layers.
 *   That gs_pvr.c sets ta_keepz wherever a pass may follow a list's end is checked by ta_pack_host.c.
 *   Then the same with lists whose depth writes are all of the kind ta_pass.h keeps over a mid-frame flush, cut in two or three
 *   scenes, each begun with the kept masks as gs_pvr.c seg_ensure does: together they must show the layers of the uncut list.
 *   test_ta_pass IN.tad OUT.tad : every scene's lists through tz_pass as ta_send_list sends them; the pictures must not change:
 *   pvr_fill -t 0 -p A IN.tad; pvr_fill -t 0 -p B OUT.tad; cmp A0.ppm B0.ppm ...   (tests/pvr/fill_check.sh does all three) */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum { TA_OP = 0, TA_PT = 1, TA_TR = 2, TA_NLISTS = 3 };
enum { PVR_DEPTHCMP_NEVER = 0, PVR_DEPTHCMP_GREATER = 4, PVR_DEPTHCMP_GEQUAL = 6, PVR_DEPTHCMP_ALWAYS = 7 };
enum { PVR_BLEND_ZERO = 0, PVR_BLEND_ONE = 1, PVR_BLEND_SRCALPHA = 4, PVR_BLEND_INVSRCALPHA = 5 };
typedef void *pvr_ptr_t;
#define TA_CHUNK 128u
typedef struct { uint32_t s[TA_NLISTS], e[TA_NLISTS]; } ta_seg_t;
static uint32_t *base;
static uint32_t *ta_entry(int l, uint32_t i) { (void)l; return base + 8 * i; }
static int ta_keepz;
#include "../../src/pvr/dc_stats.h"
#define TA_FAR_MAX 128u
static uint16_t ta_farr[TA_NLISTS][TA_FAR_MAX][2]; static uint32_t ta_farn[TA_NLISTS]; static int32_t ta_farz[TA_NLISTS];
#include "../../src/pvr/ta_pass.h"
/* tz_pass with the far entries' ranges (pvr_ta.h ta_far) and without: the same entries and the same state after it. The ranges: the whole strips of
 * depths below 0.9985 in the segments, cut at random, some left out, across segments and headerless joints as dc_strip.c gives them */
static long far_bad, far_hold, far_n, far_skip, far_read, far_kept, far_one;
/* Skipped entries count as depth 1, whatever they hold: a run with a strip that would not pass against 1 may keep the test it came with, also when its other strips
 * lie nearer. was: before, all: with every entry read, got: with the ranges.  1 = nothing else differs */
static int far_only(int l, const uint32_t *was, const uint32_t *all, const uint32_t *got, uint32_t n) {
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t *const h = got + 8 * i, f = h[1] >> 29;
        if (!memcmp(all + 8 * i, h, 32)) continue;
        if (h[0] >> 29 != 4 || memcmp(h, was + 8 * i, 32) || all[8 * i + 1] >> 29 != 7 || (f != PVR_DEPTHCMP_GEQUAL && f != PVR_DEPTHCMP_GREATER)) return 0;
        int fails = 0;
        for (uint32_t k = i + 1; k < n; k++) {
            const uint32_t *const p = got + 8 * k;
            if (p[0] >> 29 == 1 && l != TA_TR) continue;    /* (a clip rectangle ends a run in the TR list only) */
            if (p[0] >> 29 != 7) break;
            fails |= (int32_t)p[3] < 0x3F800000 || (f == PVR_DEPTHCMP_GREATER && (int32_t)p[3] - TZ_ULP <= 0x3F800000);
        }
        if (!fails) return 0;
        far_kept++;
    }
    return 1;
}
static void tz_both(int l, const ta_seg_t *seg, int nseg, int keep) {
    uint32_t lo = ~0u, hi = 0, k = 0;
    for (int i = 0; i < nseg; i++) if (seg[i].e[l] > seg[i].s[l]) { if (seg[i].s[l] < lo) lo = seg[i].s[l]; if (seg[i].e[l] > hi) hi = seg[i].e[l]; }
    if (lo >= hi) { tz_pass(l, seg, nseg, keep); return; }
    static uint32_t *b0, *b1; static size_t room; const size_t z = 32 * (size_t)hi;
    if (z > room) { room = z; b0 = realloc(b0, z); b1 = realloc(b1, z); }
    memcpy(b0, base, z);
    struct { int32_t max; uint8_t hold, done, w[TA_NLISTS], inv, on, hd, nw; uint32_t e[ZK_MAX][8], n, h[8], c[8]; char tv[sizeof tv]; } a, b, c;
#define SAVE(x) (memset(&x, 0, sizeof x), x.max = tz_max, x.hold = tz_hold, x.done = tz_done, memcpy(x.w, tz_w, sizeof x.w), x.inv = tv_inv, x.on = zk_on, x.hd = zk_hd, x.nw = zk_new, \
                 memcpy(x.e, zk_e, sizeof x.e), x.n = zk_n, zk_on ? memcpy(x.h, zk_h, 32) : NULL, memcpy(x.c, zk_c, 32), memcpy(x.tv, &tv, sizeof tv))
    SAVE(a); const uint32_t s0 = tz_sk, r0 = tz_rd;
    ta_farn[l] = 0; tz_pass(l, seg, nseg, keep); SAVE(b); memcpy(b1, base, z);
    memcpy(base, b0, z); tz_max = a.max; tz_hold = a.hold; tz_done = a.done; memcpy(tz_w, a.w, sizeof tz_w); tv_inv = a.inv; zk_on = a.on; zk_hd = a.hd; zk_new = a.nw;
    memcpy(zk_e, a.e, sizeof a.e); zk_n = a.n; memcpy(zk_h, a.h, 32); memcpy(zk_c, a.c, 32); memcpy(&tv, a.tv, sizeof tv);
    for (uint32_t i = lo & ~127u, s = i; i < hi; i++) {
        const uint32_t *p = base + 8 * i; const float *q = (const float *)p;
        if (p[0] >> 29 != 7) { s = i + 1; continue; }
        if (!(q[3] < 0.9985f) || (l == TA_TR && !(p[6] >> 24))) { while (i < hi && !(base[8 * i] >> 28 & 1) && base[8 * i + 8] >> 29 == 7) i++; s = i + 1; continue; }
        if (!(p[0] >> 28 & 1)) continue;
        if (rand() % 64) { if (k && ta_farr[l][k - 1][1] == s && rand() % 16) ta_farr[l][k - 1][1] = (uint16_t)(i + 1); else if (k < TA_FAR_MAX && i < 65535) { ta_farr[l][k][0] = (uint16_t)s; ta_farr[l][k++][1] = (uint16_t)(i + 1); } }
        s = i + 1;
    }
    ta_farn[l] = k; const uint32_t s1 = tz_sk, r1 = tz_rd; (void)s0;
    tz_pass(l, seg, nseg, keep); SAVE(c); far_n++; if (c.hold < b.hold) { far_hold++; b.hold = c.hold; tz_hold = c.hold; }   /* (a far TR strip of one depth is 3D, no 2D layer to hold for) */
    far_skip += tz_sk - s1; far_read += tz_rd - r1; (void)r0;
    int ok = !memcmp(b1, base, z);
    if (k && a.max < 0x3F800000) { ok = far_only(l, b0, b1, base, hi); if (ok && memcmp(b1, base, z)) memcpy(b.tv, c.tv, sizeof b.tv);   /* (a run that keeps GEQUAL is no covering rectangle: fewer runs dropped, nothing else) */
        if (b.max < c.max && c.max == 0x3F800000) { far_one++; b.max = c.max; } }
    if ((!ok || memcmp(&b, &c, sizeof b)) && !far_bad++) printf("first difference with far entries: list %d, %u ranges, max %08x / %08x\n", l, (unsigned)k, (unsigned)b.max, (unsigned)c.max);
    ta_farn[l] = 0;
}
#define tz_pass tz_both
static uint32_t L[8 * 1024];
static float fz(int k) { static const float z[8] = { 0.5f, 1.0f, 1.0001f, 2.0f, 3.0f, 3.0000005f, 6.0f, 6.67f }; return z[k & 7]; }
static void draw(const uint32_t *b, uint32_t n, uint64_t *pic, int more) {   /* GS / PVR presort order; a layer that changes nothing leaves pic */
    static float zb[300]; uint32_t h[8] = { 0 }, clip[4] = { 0, 0, 19, 14 }; 
    for (int i = 0; i < 300; i++) { zb[i] = 1.5f; if (!more) pic[i] = 0; }   /* more: the scene goes on from the picture */
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t *p = b + 8 * i;
        if (p[0] >> 29 == 1) { memcpy(clip, p + 4, 16); continue; }
        if (p[0] >> 29 == 4) { memcpy(h, p, 32); continue; }
        const float *q = (const float *)p; const float z = q[3]; const unsigned f = h[1] >> 29;
        const int none = h[2] >> 26 == (0 << 3 | 1) || ((h[2] >> 26 == (4 << 3 | 5) || h[2] >> 26 == (4 << 3 | 1)) && !(p[6] >> 24));
        for (int y = 0; y < 15; y++) for (int x = 0; x < 20; x++) {
            const float cx = x * 32 + 16, cy = y * 32 + 16; const int t = y * 20 + x;
            if (cx < q[1] || cx > q[25] || cy < q[2] || cy > q[26]) continue;
            if ((h[0] >> 16 & 3) == 2 && (x < (int)clip[0] || y < (int)clip[1] || x > (int)clip[2] || y > (int)clip[3])) continue;
            if (!(f == 7 || (f == 6 && z >= zb[t]) || (f == 4 && z > zb[t]))) continue;
            if (!(h[1] >> 26 & 1)) zb[t] = z;
            if (!none) pic[t] = (pic[t] * 1000003u) ^ (uint64_t)p[7];
        }
        i += 3;
    }
}
/* A random list in L; at[r]: entry its run r starts at. masks: every depth write is one zk_strip keeps (nothing visible, or ALWAYS). */
static uint32_t gen(int runs, uint32_t *at, int masks) {
        uint32_t n = 0, id = 0;
        for (int r = 0; r < runs; r++) {
            at[r] = n;
            const int cl = rand() % 3 == 0; uint32_t *p;
            if (cl) { p = L + 8 * n++; memset(p, 0, 32); p[0] = 1u << 29; if (rand() % 2) { p[4] = 1 + rand() % 3; p[5] = rand() % 3; p[6] = 12 + rand() % 7; p[7] = 9 + rand() % 5; } else { p[6] = 15; p[7] = 14; } }
            p = L + 8 * n++; memset(p, 0, 32); static const int fs[8] = { 6, 6, 6, 4, 7, 7, 7, 0 }, bl[4] = { 4 << 3 | 5, 4 << 3 | 5, 4 << 3 | 1, 1 };
            p[0] = 4u << 29 | 2u << 24 | (cl ? 2u << 16 : 0); p[1] = (uint32_t)fs[rand() % 8] << 29 | (uint32_t)(rand() % 3 == 0) << 26; p[2] = (uint32_t)bl[rand() % 4 ? rand() % 3 : 3] << 26 | 1u << 20;
            const int strips = 1 + (rand() % 4 == 0), zero = rand() % 2; int zk = rand();
            if (masks && !zero && p[1] >> 29 != 7 && p[2] >> 26 != 1) p[1] |= 1u << 26;
            for (int s = 0; s < strips; s++) {
                float x0 = 0, y0 = 0, x1 = 640, y1 = 480; if (rand() % 2) { x0 = 32 * (rand() % 8); y0 = 32 * (rand() % 6); x1 = x0 + 32 * (1 + rand() % 12); y1 = y0 + 32 * (1 + rand() % 9); }
                if (rand() % 3 == 0) zk = rand();
                for (int v = 0; v < 4; v++) { uint32_t *w = L + 8 * n++; float *g = (float *)w; memset(w, 0, 32); w[0] = 7u << 29 | (v == 3 ? 1u << 28 : 0); g[1] = v & 1 ? x1 : x0; g[2] = v & 2 ? y1 : y0; g[3] = fz(zk); w[6] = zero ? 0xFFFFFF : 0x80FFFFFF; w[7] = ++id; }
            }
        }
        return n;
}
static void scene(void) { const float z = 1.5f; memcpy(&tz_max, &z, 4); tz_done = 1u << TA_OP | 1u << TA_PT; tz_w[TA_TR] = 0; tz_hold = 0; zk_new = 1; zk_on = zk_hd = 0; }
static int flushed(void) {
    long bad = 0, need = 0, cases = 400000; static uint32_t N[8 * 768], cap[2]; srand(2); zk_over = 0;
    for (long c = 0; c < cases; c++) {
        static uint64_t a[300], b[300], d[300]; uint32_t at[9]; const int runs = 2 + rand() % 7; const uint32_t n = gen(runs, at, 1);
        draw(L, n, a, 0); zk_n = 0; zk_key = NULL;
        int r = 0, k = 0;
        for (; r < runs; k++) {
            const int e = k == 2 ? runs : r + 1 + rand() % (runs - r); const uint32_t s = at[r], m = (e == runs ? n : at[e]) - s, *z; r = e;
            const uint32_t nz = k ? ta_zkeep(&cap[!(k & 1)], &z) : 0;
            memcpy(N, z, 32 * nz); memcpy(N + 8 * nz, L + 8 * s, 32 * m);
            draw(L + 8 * s, m, d, k);           /* without the masks */
            base = N; scene(); zk_open(&cap[k & 1]);
            ta_seg_t g; memset(&g, 0, sizeof g); const uint32_t part = nz + (rand() % 3 ? 0 : m);
            if (part && part == nz) { g.e[TA_TR] = nz; tz_pass(TA_TR, &g, 1, 1); g.s[TA_TR] = nz; }   /* the masks spilled on their own */
            g.e[TA_TR] = nz + m; tz_pass(TA_TR, &g, 1, 0); draw(N, nz + m, b, k);
            tz_scene_end(); tz_scn = 0;
        }
        if (memcmp(a, d, sizeof a)) need++;
        if (memcmp(a, b, sizeof a)) { if (!bad) printf("first difference over a flush: case %ld (%d runs, %d scenes)\n", c, runs, k); bad++; }
    }
    printf("self: %ld random lists cut by a flush, %ld need the kept masks, %u too many masks, %ld lists with a difference\n", cases, need, (unsigned)zk_over, bad);
    return bad != 0 || !need || zk_over;
}
static int self(void) {
    long bad = 0, drops = 0, waits = 0, cases = 400000; srand(1);
    for (long c = 0; c < cases; c++) {
        static uint64_t a[300], b[300]; uint32_t at[9]; const int runs = 2 + rand() % 7; const uint32_t n = gen(runs, at, 0), cut = at[runs / 2]; base = L;
        draw(L, n, a, 0); scene();
        ta_seg_t g; memset(&g, 0, sizeof g); const uint32_t d0 = tv_drop, w0 = tv_wait;
        const int how = rand() % 4;                                 /* 0: streamed in two parts; 1: in two passes, one depth buffer */
        if (how < 2) { g.e[TA_TR] = cut; ta_keepz = how; tz_pass(TA_TR, &g, 1, !how); ta_keepz = 0; g.s[TA_TR] = cut; }
        if (how == 1) { tz_pass_end(); tz_done = 1u << TA_OP | 1u << TA_PT; }
        g.e[TA_TR] = n; tz_pass(TA_TR, &g, 1, 0); drops += tv_drop - d0; waits += tv_wait - w0;
        draw(L, n, b, 0); if (memcmp(a, b, sizeof a)) { if (!bad) printf("first difference: case %ld (%d runs)\n", c, runs); bad++; }
    }
    printf("self: %ld random lists, %ld runs dropped, %ld wrote depth, %ld lists with a difference\n", cases, drops, waits, bad);
    return (bad != 0) | flushed();
}
/* Far entries: scenes of the three lists in one to three segments, streamed parts, 3D strips (varying depth) between 2D ones, far and near */
static int far(void) {
    const long cases = 300000; srand(4); base = L;
    for (long c = 0; c < cases; c++) {
        ta_seg_t g[3]; uint32_t n = 0; tz_scene_end(); tz_scn = 0; tz_hold = rand() % 4 != 0; tz_max = 0;
        for (int l = 0; l < TA_NLISTS; l++) {
            n = 0; memset(g, 0, sizeof g);
            for (int i = 0; i < 3; i++) {
                g[i].s[l] = n;
                for (int r = rand() % 4; r--;) {
                    uint32_t *p;
                    if (rand() % 6 == 0) { p = L + 8 * n++; memset(p, 0, 32); p[0] = 1u << 29; p[6] = 19; p[7] = 14; }
                    if (rand() % 8) { static const uint8_t fs[4] = { 6, 4, 7, 6 }, bl[4] = { 4 << 3 | 5, 4 << 3 | 1, 1, 1 << 3 };
                        p = L + 8 * n++; memset(p, 0, 32); p[0] = 4u << 29 | (rand() % 2 ? 8u : 0); p[1] = (uint32_t)fs[rand() % 4] << 29 | (uint32_t)(rand() % 2) << 26; p[2] = (uint32_t)bl[rand() % 4] << 26 | (uint32_t)(rand() % 4 != 0) << 20 | (rand() % 3 ? 3u << 6 : 0); }
                    const int flat = rand() % 4 == 0, nr = rand() % 6 == 0, a0 = rand() % 3 == 0;
                    for (int s = rand() % 5; s--;) { const int box = rand() % 2, m = box ? 4 : 3 + rand() % 6; const float zz = flat && rand() % 2 ? 1.0f : 0.01f * (float)(1 + rand() % (nr ? 300 : 99));
                        for (int v = 0; v < m; v++) { uint32_t *w = L + 8 * n++; float *q = (float *)w; memset(w, 0, 32); w[0] = 7u << 29 | (v == m - 1 ? 1u << 28 : 0); q[1] = (float)(rand() % 640); q[2] = (float)(rand() % 480); if (box) { q[1] = v & 1 ? 640.0f : 0; q[2] = v & 2 ? 480.0f : 0; }
                            q[3] = flat ? zz : zz * (1.0f - 0.01f * (float)(rand() % 9)); w[6] = a0 && rand() % 9 ? 0 : (uint32_t)(rand() % 3) << 24 | 1; w[7] = n; } }
                }
                g[i].e[l] = n;
            }
            if (rand() % 3 == 0) { tz_pass(l, g, 1, 1); tz_pass(l, g + 1, 2, 0); } else tz_pass(l, g, 3, 0);
        }
    }
    printf("self: far entries: %ld lists with and without their ranges, %ld entries skipped, %ld read, %ld lists differ (%ld not held, %ld runs with a strip not above depth 1 keep their test, %ld lists counted as 1), %u ranges wrong\n", far_n, far_skip, far_read, far_bad, far_hold, far_kept, far_one, (unsigned)tz_bad);
    return far_bad != 0 || tz_bad || !far_skip;
}
/* tz_lead: random lists of runs whose strips cover, blend or test. Each strip is one layer; one that the PVR draws without a trace of
 * what is below is `top`. The leading runs moved to the opaque list (there the last strip of a pixel wins, whatever its blend),
 * then the rest: the same layers from the last covering one up. */
static uint32_t lead_pic(const uint32_t *b, uint32_t n, uint64_t pic, int op) {
    uint32_t h[8] = { 0 };
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t *p = b + 8 * i;
        if (p[0] >> 29 == 4) { memcpy(h, p, 32); continue; }
        if (p[0] >> 29 == 1) continue;
        const uint32_t t = h[2], bl = t >> 26, env = t >> 6 & 3; const int tex = h[0] >> 3 & 1, ta = tex && !(t >> 19 & 1), va = (t >> 20 & 1) && p[6] >> 24 != 255;
        const int one = !tex ? !va : env == 0 || env == 1 ? !ta : env == 2 ? !va : !ta && !va;   /* the fragment's alpha is 1 */
        if (op && (h[0] >> 24 & 7 || h[1] >> 29 != 7 || !(h[1] >> 26 & 1) || bl != 8)) return 0;     /* not fit for the opaque list */
        if (bl == (1u << 3 | 0) || (bl == (4u << 3 | 5) && one)) pic = 1;
        pic = pic * 1000003u ^ p[7] ^ (h[1] >> 29) << 3 ^ (h[1] >> 26 & 1); i += 3;
    }
    return (uint32_t)(pic ^ pic >> 32);
}
/* The clip rectangle every strip of [s, e) is drawn with (0: none), one after the other from out[k] on; *r: the rectangle in force. */
static int lead_clips(const uint32_t *b, uint32_t s, uint32_t e, uint32_t *r, uint32_t *out, int k) {
    int in = 0;
    for (; s < e; s++) {
        const uint32_t *p = b + 8 * s;
        if (p[0] >> 29 == 1) *r = p[7]; else if (p[0] >> 29 == 4) in = p[0] >> 16 & 3; else if (p[0] >> 28 & 1) out[k++] = in ? *r : 0;
    }
    return k;
}
static int lead(void) {
    long bad = 0, some = 0, all = 0, cases = 400000; srand(3); base = L;
    for (long c = 0; c < cases; c++) {
        const int runs = 1 + rand() % 6; uint32_t n = 0, id = 1;
        static const uint8_t bl[4] = { 1 << 3 | 0, 4 << 3 | 5, 4 << 3 | 5, 4 << 3 | 1 };
        for (int r = 0; r < runs; r++) {
            if (!(rand() % 4)) { uint32_t *q = L + 8 * n++; memset(q, 0, 32); q[0] = 1u << 29; q[7] = id; }      /* a clip rectangle */
            uint32_t *p = L + 8 * n++; memset(p, 0, 32);
            p[0] = 4u << 29 | 2u << 24 | (uint32_t)(rand() % 2) << 3 | (rand() % 12 ? 0 : 2u << 16); p[1] = (rand() % 8 ? 7u : 6u) << 29 | (uint32_t)(rand() % 8 != 0) << 26;
            p[2] = (uint32_t)bl[rand() % 4 ? rand() % 3 : 3] << 26 | (uint32_t)(rand() % 6 != 0) << 20 | (uint32_t)(rand() % 4 != 0) << 19 | (uint32_t)(rand() % 3 ? 3 : rand() % 4) << 6;
            const int full = rand() % 3 != 0;
            for (int s = 1 + rand() % 3; s--; id++) for (int v = 0; v < 4; v++) { uint32_t *w = L + 8 * n++; memset(w, 0, 32); w[0] = 7u << 29 | (v == 3 ? 1u << 28 : 0); w[6] = full || rand() % 3 ? 0xFF000000u : 0x80000000u; w[7] = id; }
        }
        for (uint32_t i = 0; i < n; i++) if (L[8 * i] >> 29 == 7 && !(L[8 * i] >> 28 & 1)) { uint32_t j = i; while (!(L[8 * j] >> 28 & 1)) j++; L[8 * i + 6] = L[8 * j + 6]; }   /* one alpha a strip */
        static uint32_t A[8 * 512]; memcpy(A, L, 32 * n);
        ta_seg_t g; memset(&g, 0, sizeof g); g.e[TA_TR] = n;
        const int flat = (int)(c & 1);          /* the title's rule: GEQUAL and alpha 254 count too */
        if (flat) for (uint32_t i = 0; i < n; i++) if (L[8 * i] >> 29 == 7 && L[8 * i + 6] >> 24 == 255 && (c & 2)) L[8 * i + 6] -= 1u << 24;
        const uint32_t m = tz_lead(&g, 1, flat);
        if (flat && (c & 2)) for (uint32_t i = 0; i < n; i++) if (L[8 * i] >> 29 == 7 && L[8 * i + 6] >> 24 == 254) L[8 * i + 6] += 1u << 24;
        some += m != 0; all += m == n;
        /* what the opaque list leaves of a pixel under all of the lead: its last strip */
        uint64_t pic = 7; uint32_t a = 0, b = 0; (void)pic;
        if (m && !lead_pic(L, m, 7, 1)) bad++;
        for (uint32_t i = m; i < n; i++) a |= memcmp(A + 8 * i, L + 8 * i, 32) != 0;      /* the rest is untouched */
        for (uint32_t i = 0; i < m; i++) if (A[8 * i] >> 29 == 4) {                         /* every strip of the lead covers what is below it */
            uint32_t e = i + 1; while (e < m && A[8 * e] >> 29 == 7) e++;
            for (uint32_t j = i + 1; j + 4 <= e; j += 4) { uint32_t q[8 * 5]; memcpy(q, A + 8 * i, 32); memcpy(q + 8, A + 8 * j, 128); b |= lead_pic(q, 5, 7, 0) != lead_pic(q, 5, 99, 0) || (A[8 * i + 1] >> 29 != 7 && !(flat && A[8 * i + 1] >> 29 == 6)) || !(A[8 * i + 1] >> 26 & 1); }
        }
        if (m) {                                                                            /* clip: as in the one list */
            uint32_t w[32], g2[32], r = 0, r2 = 0; const int nw = lead_clips(A, 0, n, &r, w, 0); int k = lead_clips(L, 0, m, &r2, g2, 0);
            b |= tl.end != (g2[k - 1] ? 1u << 31 | g2[k - 1] : 0);                         /* the strip behind it has its last one's clip */
            tz_rest(&g); r2 = 0; k = lead_clips(L, g.s[TA_TR], n, &r2, g2, k);              /* a new list: no rectangle */
            b |= k != nw || memcmp(w, g2, 4 * (size_t)nw);
        }
        if ((a | b) && !bad++) printf("first bad lead: case %ld (%d runs, %u of %u entries)\n", c, runs, (unsigned)m, (unsigned)n);
    }
    printf("self: %ld random lists, opaque layers taken from the head of %ld, all of %ld, %ld lists wrong\n", cases, some, all, bad);
    return bad != 0 || !some;
}
/* Nearer strips in the ranges (ta_farz): any strip whose alphas are above 0 may be marked, the bound is at or above their depths. The headers may differ from those of a
 * list read whole, the picture not. low: a control, no bound: pictures must differ. */
#undef tz_pass
static long nearer(int low) {
    long bad = 0; const long cases = 300000; long sk = 0, rd = 0; srand(5); base = L;
    for (long c = 0; c < cases; c++) {
        static uint64_t a[300], b[300]; uint32_t at[9]; const int runs = 2 + rand() % 7; const uint32_t n = gen(runs, at, 0), cut = at[runs / 2]; uint32_t k = 0; int32_t m = 0;
        draw(L, n, a, 0); scene();
        const int many = 1 + rand() % 4, how = rand() % 3;
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t *p = L + 8 * i; if (p[0] >> 29 != 7) continue;
            uint32_t e = i; int z = 0; for (;; e++) { z |= !(L[8 * e + 6] >> 24); if (L[8 * e] >> 28 & 1) break; }
            if (!z && rand() % 5 < many) {
                if (k && ta_farr[TA_TR][k - 1][1] == i) ta_farr[TA_TR][k - 1][1] = (uint16_t)(e + 1); else { ta_farr[TA_TR][k][0] = (uint16_t)i; ta_farr[TA_TR][k++][1] = (uint16_t)(e + 1); }
                for (uint32_t j = i; j <= e; j++) if ((int32_t)L[8 * j + 3] > m) m = (int32_t)L[8 * j + 3];
            }
            i = e;
        }
        ta_farn[TA_TR] = k; ta_farz[TA_TR] = low || !k ? 0 : m + 1 + TZ_ULP + (rand() % 3 ? 0 : rand() % 0x400000);   /* (2D depths here: no step off, unlike a 3D strip's) */
        ta_seg_t g; memset(&g, 0, sizeof g); const uint32_t s0 = tz_sk, r0 = tz_rd;
        if (!how) { g.e[TA_TR] = cut; tz_pass(TA_TR, &g, 1, 1); g.s[TA_TR] = cut; }
        g.e[TA_TR] = n; tz_pass(TA_TR, &g, 1, 0); sk += tz_sk - s0; rd += tz_rd - r0;
        draw(L, n, b, 0); if (memcmp(a, b, sizeof a)) { if (!bad++ && !low) printf("first difference with nearer entries: case %ld (%d runs)\n", c, runs); }
    }
    ta_farn[TA_TR] = 0; ta_farz[TA_TR] = 0;
    printf("self: nearer entries%s: %ld random lists, %ld entries skipped, %ld read, %ld lists with a difference\n", low ? ", no bound (control)" : "", cases, sk, rd, bad);
    return bad;
}
#define tz_pass tz_both
int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "self")) return self() | lead() | far() | (tz_bad = 0, nearer(0) != 0 || tz_bad) | (nearer(1) == 0);
    const int title = argc == 4 && !strcmp(argv[3], "title");   /* a title picture: tests GEQUAL as before tz_pass, tz_lead's title rule */
    if (argc != 3 + title) { fprintf(stderr, "usage: test_ta_pass IN.tad OUT.tad\n"); return 2; }
    FILE *f = fopen(argv[1], "rb"); if (!f) { perror(argv[1]); return 1; }
    fseek(f, 0, SEEK_END); long n = ftell(f), o = 0; rewind(f); uint8_t *b = malloc((size_t)n + 32); if (fread(b, 1, (size_t)n, f) != (size_t)n) return 1; fclose(f);
    int sc = 0; uint32_t lead = 0;
    while (o + 8 <= n && (!memcmp(b + o, "SCN1", 4) || (sc && !memcmp(b + o, "PAS1", 4)))) {
        const int more = b[o] == 'P'; const long hd = more ? 8 : 8 + 0x2000;   /* a further pass of the scene: no registers */
        uint32_t k; memcpy(&k, b + o + 4, 4); base = (uint32_t *)(b + o + hd); const uint32_t ne = k / 32;
        ta_keepz = o + hd + (long)k + 8 <= n && !memcmp(b + o + hd + k, "PAS1", 4);
        uint32_t s = 0; int l = -1;
        {   /* tz_lead, as ta_scene does it: whole lists only (one pass) */
            ta_seg_t g; memset(&g, 0, sizeof g); uint32_t b0 = 0; int t = -1, pv = 0;
            for (uint32_t i = 0; i < ne; i++) {
                const uint32_t c = base[8 * i];
                if (c >> 29 == 4 && t < 0) t = (int)(c >> 24 & 7);
                if (c >> 29 == 7 && t == 4) pv = 1;
                if (c >> 29 == 0) { if (t == 0 || t == 2) { g.s[t] = b0; g.e[t] = i; } b0 = i + 1; t = -1; }
            }
            if (title) for (uint32_t i = g.s[TA_TR]; i < g.e[TA_TR]; i++) if (base[8 * i] >> 29 == 4 && base[8 * i + 1] >> 29 == 7 && base[8 * i + 1] >> 26 & 1) base[8 * i + 1] ^= 1u << 29;   /* as the game's headers come */
            const uint32_t m = more || ta_keepz || pv ? 0 : tz_lead(&g, 1, title);
            if (m) {
                /* (without ta_none's strips and tz_rest's clip entry: pvr_fill has no bug 18, and the rectangle stays in force) */
                uint32_t *q = malloc(32 * m); memcpy(q, base + 8 * g.s[TA_TR], 32 * m);
                memmove(base + 8 * (g.e[TA_OP] + m), base + 8 * g.e[TA_OP], 32 * (g.s[TA_TR] - g.e[TA_OP]));
                memcpy(base + 8 * g.e[TA_OP], q, 32 * m); free(q); lead += m;
            }
        }
        for (uint32_t i = 0; i < ne; i++) {
            const uint32_t c = base[8 * i];
            if (c >> 29 == 4 && l < 0) { const int t = (int)(c >> 24 & 7); l = t == 4 ? TA_PT : t == 2 ? TA_TR : TA_OP; }
            if (c >> 29 == 0) { if (l >= 0) { ta_seg_t g; memset(&g, 0, sizeof g); g.s[l] = s; g.e[l] = i; tz_pass(l, &g, 1, 0); } s = i + 1; l = -1; }
        }
        if (ta_keepz) tz_pass_end(); else tz_scene_end();
        sc += !more; o += hd + (long)k;
    }
    printf("%d scenes, %u entries to the opaque list, %u TR runs dropped, %u wrote depth, %u strips of alpha 0; far entries: %ld skipped, %ld read, %ld lists differ\n", sc, (unsigned)lead, (unsigned)tv_drop, (unsigned)tv_wait, (unsigned)tv_strips, far_skip, far_read, far_bad);
    if (far_bad || tz_bad) return 1;
    f = fopen(argv[2], "wb"); if (!f || fwrite(b, 1, (size_t)n, f) != (size_t)n) { perror(argv[2]); return 1; }
    fclose(f); free(b); return 0;
}
