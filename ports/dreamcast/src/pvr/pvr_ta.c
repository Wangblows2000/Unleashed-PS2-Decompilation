#include "platform/dc_crumb.h"
#include <stdio.h>
/* PVR TA submission layer: shared chunked RAM pool -> TA FIFO by DMA (default) or store queues. See pvr_ta.h. */
#include <stdint.h>
#include "dc_stats.h"
#include <string.h>
#include <kos.h>
#include <arch/timer.h>
#include <dc/pvr.h>
#include "pvr_ta.h"
#include "../dma/dc_dma.h"
#include "../platform/dc_hwwatch.h"

uint8_t ta_pool[TA_NCHUNKS << (TA_CHUNK_SHIFT + 5)] __attribute__((aligned(32)));
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
uint32_t *ta_wp[TA_NLISTS], *ta_we[TA_NLISTS];
uint32_t ta_cnt[TA_NLISTS];
uint32_t ta_used, ta_peak;
uint32_t ta_nfree;
static uint16_t ta_freec[TA_NCHUNKS];
uint32_t ta_ovf;
int ta_mode = TA_SUBMIT_DMA;
int ta_is_open;
ta_frame_stats_t ta_last, ta_cur;

static const pvr_list_t list_id[TA_NLISTS] = { PVR_LIST_OP_POLY, PVR_LIST_PT_POLY, PVR_LIST_TR_POLY };

static void pool_reset(void) {
    if (ta_used > ta_cur.chunks) ta_cur.chunks = ta_used;
    memset(ta_cnt, 0, sizeof ta_cnt);
    for (int l = 0; l < TA_NLISTS; l++) ta_wp[l] = ta_we[l] = NULL;
    if (ta_used > ta_peak) ta_peak = ta_used;
    ta_used = 0; ta_nfree = 0;
}
void ta_init(void) {
    dc_dma_init();
    pool_reset();
    ta_ovf = 0;
}
uint32_t ta_lim = TA_NCHUNKS;
uint32_t *ta_grow(int l) {
    uint32_t c;
    if (ta_used - ta_nfree >= ta_lim) return NULL;          /* the streamed scene's budget (ta_free_chunks) */
    if (ta_nfree) c = ta_freec[--ta_nfree];
    else if (ta_used < TA_NCHUNKS) c = ta_used++;
    else return NULL;
    ta_chunk[l][ta_cnt[l] >> TA_CHUNK_SHIFT] = (uint16_t)c;     /* ta_cnt[l] is a multiple of TA_CHUNK here */
    uint32_t *p = (uint32_t *)(ta_pool + (c << (TA_CHUNK_SHIFT + 5)));
    ta_wp[l] = p; ta_we[l] = p + 8 * TA_CHUNK;
    return p;
}

/* ---------------- kick guard ----------------
 * Every PVR render this backend starts goes through ta_open .. ta_close. The guard checks the kick against what the
 * hardware needs and reports each violation on serial as a "PVR-GUARD:" line (tests: expect_absent, so a Flycast run
 * that would hang or corrupt a console fails):
 *  - bad target: a render-to-texture kick without a buffer, with a zero size or a stride below the width / not a
 *    multiple of 4 px. KOS pvr_scene_begin_rtt refuses those WITHOUT starting a scene (the previous scene's list state
 *    stays and the data would go to a closed scene); the scene is not kicked (ta_open returns 0, nothing sent);
 *  - render timeout: pvr_wait_ready gave up (100 ms) - the PVR did not finish / start the previous render;
 *  - YUV overlap: a render started while the movie YUV converter was converting a frame. STARTRENDER resets the
 *    converter on hardware (Flycast models it since 2026-02, 805d014b5): the rest of the frame lands from the texture
 *    base again. ta_yuv_begin / ta_yuv_end keep the PVR idle around every conversion; the movie player reports a
 *    frame the converter did not complete (ta_yuv_end(0)) and a kick from another thread while a conversion runs is
 *    held back until it ends.
 * Lines: the first 8 of each kind, then every 64th (counts in the line). */
static uint32_t g_bad, g_tmo, g_yuv, g_hold;
uint32_t ta_guard_n;
static void guard_line(uint32_t n, const char *what, uint32_t a, uint32_t b, uint32_t c) {
    ta_guard_n++;
    if (n <= 8 || !(n & 63)) printf("PVR-GUARD: %s #%lu (%lu %lu %lu)\n", what, (unsigned long)n, (unsigned long)a, (unsigned long)b, (unsigned long)c);
}
volatile int ta_yuv_busy;                   /* a movie frame is being converted (ta_yuv_begin .. ta_yuv_end) */
static kthread_t *volatile yuv_thd;
static int wait_ready(void) {               /* pvr_wait_ready with the timeout reported */
    uint32_t t0 = (uint32_t)timer_us_gettime64();
    int r = pvr_wait_ready();
    dc_perf_add(DCP_PVR, (uint32_t)timer_us_gettime64() - t0);   /* perf line (src/prof/dc_hud.c) */
    if (r >= 0) return 0;
    dc_perf_rtmo++;
    guard_line(++g_tmo, "render timeout", ta_last.lbytes[0], ta_last.lbytes[1], ta_last.lbytes[2]);
    return -1;
}
/* Before the movie player feeds the YUV converter: no render may start until ta_yuv_end. Renders start in the PVR
 * interrupt once a scene's lists are in (ta_busy) and the previous render is done / flipped; so the last kicked scene
 * must have started (pvr_wait_ready) and finished (pvr_wait_render_done). With a scene open here (list streaming:
 * its lists are not complete, its render cannot start before ta_close) only the earlier render is waited for. Kicks
 * from other threads wait in ta_open until ta_yuv_end. */
void ta_yuv_begin(void) {
    yuv_thd = thd_get_current();
    ta_yuv_busy = 1;
    if (!ta_is_open) wait_ready();
    uint32_t t0 = (uint32_t)timer_us_gettime64();
    pvr_wait_render_done();
    dc_perf_add(DCP_PVR, (uint32_t)timer_us_gettime64() - t0);
}
void ta_yuv_end(int complete) {
    ta_yuv_busy = 0; yuv_thd = NULL;
    if (!complete) guard_line(++g_yuv, "YUV frame cut by a render start", 0, 0, 0);
}

/* ---------------- object pointers ----------------
 * The renderer's bound (gs_pvr.c opb_ok). Sent data: the TA's own position, exact. KOS programs the next block's
 * address in words (<< 2); a value outside the overflow area is ignored (Flycast: never advances). */
uint32_t ta_opb_sent(void) {
    const uint32_t init = PVR_GET(PVR_TA_OPB_INIT), pos = PVR_GET(PVR_TA_OPB_POS) << 2;
    return pos > init && pos <= PVR_GET(PVR_TA_OPB_END) ? (pos - init) >> 2 : 0;
}
/* Data in the pool: per chunk one run of OPB_RUN entries is cut into objects as the TA does (<= 6 triangles, the tiles
 * of the object's box) and scaled to the chunk. A full pool reads 384 of its 4096 entries. The user clip is not applied
 * (estimate too high there). */
#define OPB_RUN 12u
uint16_t ta_opb_tile[TA_NLISTS][TA_TILES], ta_opb_pool[TA_NLISTS][TA_TILES];
uint32_t ta_opb_est(int l, uint32_t s, uint32_t e) {
    uint32_t sum = 0;
    while (s < e) {
        uint32_t n = TA_CHUNK - (s & (TA_CHUNK - 1));
        if (n > e - s) n = e - s;
        const uint32_t m = n < OPB_RUN ? n : OPB_RUN;
        const uint32_t *p = ta_entry(l, s + (n - m) / 2);
        const uint16_t k = (uint16_t)(4u * n / m);                  /* quarter pointers a sampled one stands for */
        uint32_t t = 0; int nv = 0;
        float x0 = 0, y0 = 0, x1 = 0, y1 = 0, qx = 0, qy = 0;       /* box; previous vertex */
        for (uint32_t i = 0; i < m; i++, p += 8) {
            const uint32_t w = p[0];
            const int vtx = (w >> 29) == 7;
            if (vtx) {
                const float x = ((const float *)p)[1], y = ((const float *)p)[2];
                if (!nv) { x0 = x1 = x; y0 = y1 = y; }
                else { if (x < x0) x0 = x; if (x > x1) x1 = x; if (y < y0) y0 = y; if (y > y1) y1 = y; }
                nv++;
            }
            const int full = nv == 8;
            if (nv >= 3 && (full || !vtx || (w & (1u << 28)) || i + 1 == m)) {
                if (x1 >= 0 && y1 >= 0 && x0 < 640.0f && y0 < 480.0f) {
                    const int a = x0 > 0 ? (int)x0 >> 5 : 0, b = y0 > 0 ? (int)y0 >> 5 : 0;
                    const int c = x1 < 639.0f ? (int)x1 >> 5 : 19, d = y1 < 479.0f ? (int)y1 >> 5 : 14;
                    t += (uint32_t)((c - a + 1) * (d - b + 1));
                    for (int v = b; v <= d; v++) { uint16_t *h = &ta_opb_pool[l][20 * v]; for (int u = a; u <= c; u++) h[u] += k; }
                }
                if (full && !(w & (1u << 28))) {                    /* the next object repeats the last two vertices */
                    const float x = ((const float *)p)[1], y = ((const float *)p)[2];
                    nv = 2; x0 = x < qx ? x : qx; x1 = x < qx ? qx : x; y0 = y < qy ? y : qy; y1 = y < qy ? qy : y;
                } else nv = 0;
            }
            if (!vtx || (w & (1u << 28))) nv = 0;
            else { qx = ((const float *)p)[1]; qy = ((const float *)p)[2]; }
        }
        sum += m == n ? t : t * n / m;
        s += n;
    }
    return sum;
}
/* A tile's list of n pointers and its end mark: the first block holds B - 1 of them and the link, every further block of
 * B words B - 1 more (chk_close counts the same way). */
static inline uint32_t opb_tile_words(uint32_t q, uint32_t B) {
    const uint32_t n = (q + 3) / 4;
    return n < B ? 0 : (n - 1) / (B - 1) * B;
}
uint32_t ta_opb_words(uint32_t k, uint32_t *sent) {
    uint32_t a = 0, w = 0;
    for (int l = 0; l < TA_NLISTS; l++) for (uint32_t t = 0; t < TA_TILES; t++) {
        const uint32_t s = ta_opb_tile[l][t], e = (s + ta_opb_pool[l][t]) * k >> 8;
        if (l == TA_PT) { a += opb_tile_words(s, TA_OPB_PT); w += opb_tile_words(e, TA_OPB_PT); }
        else { a += opb_tile_words(s, TA_OPB_OP); w += opb_tile_words(e, TA_OPB_OP); }
    }
    *sent = a;
    return w;
}
_Static_assert(TA_OPB_OP == TA_OPB_TR, "ta_opb_words");

/* ---------------- TA stream check (dev builds; compiled out with DC_NOSTATS, the dist profile) ----------------
 * Parses every 32-byte entry a sampled scene sends (one in TA_CHK_STRM of the streamed scenes, one in TA_CHK_EVERY of
 * the others: counted apart and odd, a streamed frame is always stream + present) the way the TA does and flags what the
 * real CLX2 handles differently from Flycast (Flycast's TA keeps everything in host memory and its GL rasterizer clips
 * any float). PVR-GUARD lines (pads fail on them):
 *  - bad vertex: x / y / z not finite, or z = 1/w <= 0 (the ISP's depth / perspective planes are then meaningless);
 *  - far vertex: |x| or |y| > TA_XY_LIM, beyond any GS coordinate (the VU1 direct paths once sent unclipped packets with
 *    whole FTOI4 words: millions of pixels; the CLX2 bins / rasterizes them wrongly, Flycast clips them);
 *  - short strip: end-of-strip after fewer than 3 vertices; header inside an open strip; list ended inside a strip;
 *    a list (of a scene) starting with a vertex (the TA has no polygon type for it);
 *  - list type: the first global parameter of a list names another list (the TA latches the list type from it);
 *  - texture: mipmapped non-square (the TSP mip offsets assume u = v), stride + twiddled / mipmapped / paletted,
 *    texture outside the 8 MiB VRAM;
 *  - OPB: object pointers of the scene (one per strip object, header strip length, per tile its box touches, + end of list)
 *    need more overflow blocks than pvr_init gave (opb_overflow_count x the per-tile bins). The TA then drops objects
 *    from tiles (TA_OL_LIMIT); Flycast has no limit;
 *  - vertex buffer: estimated parameter bytes (12 per unit + 16..28 per stored vertex) past the vertex buffer.
 * PVR-CHECK lines (every 512 frames, not an error): scenes / vertices checked, zero-area triangles (|det| <
 * TA_CULL_DET: the ISP draws them as one-scanline spans unless culled, see gs_pvr.c TA_CULL_DET), the largest
 * |x| / |y| / z, peak OPB overflow use and peak estimated vertex-buffer bytes of one scene.
 * PVR-PEAK line (with it, and when the stage changes): peaks since the stage began, per CGameSetting stage id: overflow
 * words exact (checker) / from the TA's register (console only) of TA_OPB_CAP, of the largest streamed scene the exact
 * pointers and the renderer's estimate, vertex buffer, streamed scenes checked, scenes ended by the pointer bound. */
#ifndef DC_NOSTATS
#define TA_CHK_EVERY 7u
#define TA_CHK_STRM 3u
#define TA_TW 20
#define TA_TH 15
static const uint8_t chk_bin[TA_NLISTS] = { TA_OPB_OP, TA_OPB_PT, TA_OPB_TR };     /* words per tile block */
static const uint8_t chk_ltype[TA_NLISTS] = { 0, 4, 2 };                          /* PCW list type of OP, PT, TR */
static uint16_t chk_tiles[TA_NLISTS][TA_TW * TA_TH];
static struct {
    int on;                                   /* this scene is checked */
    uint32_t frame, nscene;
    int hdr_seen[TA_NLISTS];
    int nv, vsize;                            /* vertices in the open strip of the list being sent; stored vertex bytes */
    int sprite;                               /* sprite header: 64-byte vertices (not parsed) */
    int clip, cx0, cy0, cx1, cy1;             /* user clip mode (2 inside) and its tile rectangle */
    float ux0, uy0, ux1, uy1;                 /* open strip unit's box */
    int unit_tris, unit_max;                  /* triangles in the open object / the header's strip length */
    float px[2], py[2];
    uint32_t vbytes;
    /* window stats */
    uint32_t scenes, verts, degen, opb_peak, vb_peak;
    uint32_t tmax, tmax_at, ptrs_peak;        /* most object pointers in one tile (list << 16 | y << 8 | x), most in a scene */
    float xmax, ymax, zmax;
    int strm; uint32_t nstrm, reg;            /* a streamed scene; streamed scenes seen; TA_NEXT_OPB use of this scene */
} ck;
static struct { uint32_t stage, ovf, reg, vb, sptr, sest, ns, any; } pk = { .stage = ~0u };   /* PVR-PEAK */
uint32_t ta_strm_open, ta_strm_est, ta_strm_ref;
static uint32_t pk_ref0;
extern uint32_t dc_game_stage(void) __attribute__((weak));   /* src/platform/dc_gamecut.c */
static uint32_t gc_vtx, gc_strip, gc_hdr, gc_list, gc_tex, gc_opb, gc_vb, gc_far;
/* No GS vertex lies beyond: X / Y are 16-bit 12.4 words (0..4096 px) less XYOFFSET, times the screen scale (<= 2) */
#define TA_XY_LIM 16384.0f
static int chk_finite(float f) { uint32_t u; memcpy(&u, &f, 4); return ((u >> 23) & 0xFF) != 0xFF; }
static void chk_unit_close(int l) {           /* bin the finished strip unit into the tiles its box touches */
    if (ck.unit_tris <= 0) { ck.unit_tris = 0; return; }
    int tx0 = (int)ck.ux0 >> 5, ty0 = (int)ck.uy0 >> 5, tx1 = (int)ck.ux1 >> 5, ty1 = (int)ck.uy1 >> 5;
    if (ck.ux0 < 0) tx0 = 0;
    if (ck.uy0 < 0) ty0 = 0;
    if (ck.ux1 < 0) tx1 = -1;
    if (ck.uy1 < 0) ty1 = -1;
    if (tx1 >= TA_TW) tx1 = TA_TW - 1;
    if (ty1 >= TA_TH) ty1 = TA_TH - 1;
    if (ck.clip == 2) {
        if (tx0 < ck.cx0) tx0 = ck.cx0;
        if (ty0 < ck.cy0) ty0 = ck.cy0;
        if (tx1 > ck.cx1) tx1 = ck.cx1;
        if (ty1 > ck.cy1) ty1 = ck.cy1;
    }
    for (int y = ty0; y <= ty1; y++) for (int x = tx0; x <= tx1; x++) { uint16_t *t = &chk_tiles[l][y * TA_TW + x]; if (*t != 0xFFFF) (*t)++; }
    ck.unit_tris = 0;
}
static void chk_box(float x, float y) {
    if (x < ck.ux0) ck.ux0 = x;
    if (x > ck.ux1) ck.ux1 = x;
    if (y < ck.uy0) ck.uy0 = y;
    if (y > ck.uy1) ck.uy1 = y;
}
static void chk_entries(int l, const uint32_t *e, uint32_t n) {
    for (; n; n--, e += 8) {
        const uint32_t pcw = e[0], type = pcw >> 29;
        if (type == 7) {
            if (ck.sprite) { ck.sprite ^= 2; continue; }   /* (sprites: not used by this backend; 2 entries a vertex) */
            if (!ck.hdr_seen[l]) { guard_line(++gc_hdr, "vertex before the list's first header", (uint32_t)l, pcw, 0); ck.hdr_seen[l] = 1; ck.vsize = 28; ck.unit_max = 2; }
            float x, y, z; memcpy(&x, &e[1], 4); memcpy(&y, &e[2], 4); memcpy(&z, &e[3], 4);
            ck.verts++;
            if (!chk_finite(x) || !chk_finite(y) || !chk_finite(z) || !(z > 0.0f))
                guard_line(++gc_vtx, "bad vertex (x y z*1e6)", (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)(int32_t)(z * 1e6f));
            float ax = x < 0 ? -x : x, ay = y < 0 ? -y : y;
            if (ax > TA_XY_LIM || ay > TA_XY_LIM) guard_line(++gc_far, "vertex beyond the GS range (x y list)", (uint32_t)(int32_t)x, (uint32_t)(int32_t)y, (uint32_t)l);
            if (ax > ck.xmax) ck.xmax = ax;
            if (ay > ck.ymax) ck.ymax = ay;
            if (z > ck.zmax) ck.zmax = z;
            if (ck.nv == 0) { ck.ux0 = ck.ux1 = x; ck.uy0 = ck.uy1 = y; ck.vbytes += 12; }
            else chk_box(x, y);
            if (ck.nv >= 2) {
                float det = (ck.px[1] - ck.px[0]) * (y - ck.py[0]) - (ck.py[1] - ck.py[0]) * (x - ck.px[0]);
                if (!(det > TA_CULL_DET || det < -TA_CULL_DET)) ck.degen++;
                if (++ck.unit_tris >= ck.unit_max) {                 /* a full unit: the next one repeats the last 2 vertices */
                    chk_unit_close(l);
                    ck.ux0 = ck.ux1 = x; ck.uy0 = ck.uy1 = y; chk_box(ck.px[1], ck.py[1]);
                    ck.vbytes += 12 + 2 * ck.vsize;
                }
            }
            ck.vbytes += ck.vsize;
            ck.px[0] = ck.px[1]; ck.py[0] = ck.py[1]; ck.px[1] = x; ck.py[1] = y;
            ck.nv++;
            if (pcw & (1u << 28)) {                        /* end of strip */
                if (ck.nv < 3) guard_line(++gc_strip, "strip < 3 vertices", (uint32_t)ck.nv, (uint32_t)l, 0);
                chk_unit_close(l);
                ck.nv = 0;
            }
        } else if (type == 4 || type == 5) {
            if (ck.nv) { guard_line(++gc_hdr, "header inside an open strip", (uint32_t)ck.nv, (uint32_t)l, pcw); chk_unit_close(l); ck.nv = 0; }
            if (!ck.hdr_seen[l]++ && ((pcw >> 24) & 7) != chk_ltype[l])
                guard_line(++gc_list, "list type of the first header", (pcw >> 24) & 7, (uint32_t)l, pcw);
            ck.sprite = type == 5;
            ck.clip = (pcw >> 16) & 3;
            { static const uint8_t sl[4] = { 1, 2, 4, 6 }; ck.unit_max = sl[(pcw >> 18) & 3]; }
            const int tex = (pcw >> 3) & 1, off = (pcw >> 2) & 1, uv16 = pcw & 1;
            ck.vsize = 12 + 4 + (tex ? (uv16 ? 4 : 8) : 0) + (off ? 4 : 0);
            if (tex) {
                const uint32_t tsp = e[2], tcw = e[3], us = (tsp >> 3) & 7, vs = tsp & 7, fmt = (tcw >> 27) & 7;
                const int mip = (int)(tcw >> 31), vq = (tcw >> 30) & 1, pal = fmt == 5 || fmt == 6;
                const int stride = !pal && ((tcw >> 25) & 1), nontw = !pal && ((tcw >> 26) & 1);
                const uint32_t addr = (tcw & 0x1FFFFF) << 3;
                const uint32_t bpp4 = fmt == 5 ? 1 : fmt == 6 ? 2 : 4;   /* 4-bit units per texel (VQ: below) */
                uint32_t bytes = vq ? ((8u << us) * (8u << vs)) / 4 : ((8u << us) * (8u << vs) * bpp4) / 2;
                if (mip) bytes += bytes / 3 + 8;           /* the smaller levels precede the top level */
                if (vq) bytes += 2048;
                if ((mip && us != vs) || (stride && (!nontw || mip)) || (nontw && mip) || (vq && nontw) || addr + (stride ? 0 : bytes) > (8u << 20))
                    guard_line(++gc_tex, "texture word (tsp tcw)", tsp, tcw, (uint32_t)l);
            }
        } else if (type == 1) {                            /* user tile clip */
            ck.cx0 = (int)(e[4] & 63); ck.cy0 = (int)(e[5] & 31); ck.cx1 = (int)(e[6] & 63); ck.cy1 = (int)(e[7] & 31);
        }
    }
}
static void chk_open(void) {
    ck.strm = ta_strm_open != 0; ta_strm_open = 0; ck.reg = 0;
    ck.on = ck.strm ? (ck.nstrm++ % TA_CHK_STRM) == 0 : (ck.nscene++ % TA_CHK_EVERY) == 0;
    if (!ck.on) return;
    memset(chk_tiles, 0, sizeof chk_tiles);
    memset(ck.hdr_seen, 0, sizeof ck.hdr_seen);
    ck.nv = 0; ck.vbytes = 0; ck.sprite = 0; ck.unit_tris = 0;
}
static void chk_list_end(int l, int keep_open) {
    if (ck.on) { const uint32_t r = ta_opb_sent(); if (r > ck.reg) ck.reg = r; }   /* list still open: this scene's */
    if (!ck.on || keep_open) return;
    if (ck.nv) { guard_line(++gc_strip, "list ends inside a strip", (uint32_t)ck.nv, (uint32_t)l, 0); chk_unit_close(l); ck.nv = 0; }
}
static void chk_close(void) {
    if (!ck.on) return;
    uint32_t ovf = 0, init = 0, ptrs = 0;             /* overflow words used / initial bin words / object pointers */
    for (int l = 0; l < TA_NLISTS; l++) {
        const uint32_t B = chk_bin[l];
        init += B * TA_TW * TA_TH;
        for (int t = 0; t < TA_TW * TA_TH; t++) {
            const uint32_t n = chk_tiles[l][t] + 1u;  /* + end of list */
            ptrs += n - 1;
            if (n - 1 > ck.tmax) { ck.tmax = n - 1; ck.tmax_at = (uint32_t)l << 16 | (uint32_t)(t / TA_TW) << 8 | (uint32_t)(t % TA_TW); }
            if (n > B) ovf += (n - B + B - 2) / (B - 1) * B;
        }
    }
    const uint32_t cap = init * TA_OPB_OVF;
    const uint32_t pct = (uint32_t)((uint64_t)ovf * 100u / cap);
    if (pct > ck.opb_peak) ck.opb_peak = pct;
    if (ptrs > ck.ptrs_peak) ck.ptrs_peak = ptrs;
    pk.any = 1;
    if (ovf > pk.ovf) pk.ovf = ovf;
    if (ck.reg > pk.reg) pk.reg = ck.reg;
    if (ck.vbytes > pk.vb) pk.vb = ck.vbytes;
    if (ck.strm) { pk.ns++; if (ptrs > pk.sptr) { pk.sptr = ptrs; pk.sest = ta_strm_est; } }
    if (ovf > cap) guard_line(++gc_opb, "OPB overflow (words cap)", ovf, cap, 0);
    if (ck.vbytes > ck.vb_peak) ck.vb_peak = ck.vbytes;
    if (ck.vbytes > TA_VBUF_BYTES) guard_line(++gc_vb, "vertex buffer overflow (est bytes)", ck.vbytes, TA_VBUF_BYTES, 0);
    ck.scenes++;
}
static void pk_line(void) {
    if (!pk.any) return;
    printf("PVR-PEAK: stage 0x%02lX OPB overflow %lu%% (words %lu, TA reg %lu, cap %u) streamed max pointers %lu est %lu, "
           "vbuf %lu of %u KiB, streamed checked %lu, ended by pointer bound %lu\n", (unsigned long)pk.stage,
           (unsigned long)(pk.ovf * 100u / TA_OPB_CAP), (unsigned long)pk.ovf, (unsigned long)pk.reg, (unsigned)TA_OPB_CAP,
           (unsigned long)pk.sptr, (unsigned long)pk.sest, (unsigned long)(pk.vb >> 10), (unsigned)(TA_VBUF_BYTES >> 10),
           (unsigned long)pk.ns, (unsigned long)(ta_strm_ref - pk_ref0));
}
static void chk_frame(void) {
    const uint32_t stg = dc_game_stage ? dc_game_stage() : 0;
    if (pk.stage == ~0u) pk.stage = stg;                /* first frame */
    if (stg != pk.stage) { pk_line(); memset(&pk, 0, sizeof pk); pk.stage = stg; pk_ref0 = ta_strm_ref; }
    if ((ck.frame++ % 512u) == 0 && ck.scenes) {
        pk_line();
        printf("PVR-CHECK: %lu scenes %lu verts, zero-area tris %lu, max |x| %d |y| %d z %d, OPB overflow peak %lu%% (pointers %lu, "
               "tile max %lu list %lu at %lu,%lu), vbuf est peak %lu KiB\n",
               (unsigned long)ck.scenes, (unsigned long)ck.verts, (unsigned long)ck.degen, (int)ck.xmax, (int)ck.ymax, (int)ck.zmax,
               (unsigned long)ck.opb_peak, (unsigned long)ck.ptrs_peak, (unsigned long)ck.tmax, (unsigned long)(ck.tmax_at >> 16),
               (unsigned long)(ck.tmax_at & 255), (unsigned long)(ck.tmax_at >> 8 & 255), (unsigned long)(ck.vb_peak >> 10));
        ck.scenes = ck.verts = ck.degen = ck.opb_peak = ck.vb_peak = ck.tmax = ck.tmax_at = ck.ptrs_peak = 0; ck.xmax = ck.ymax = ck.zmax = 0;
    }
}
#define CHK_ENTRIES(l, p, n) do { if (ck.on) chk_entries((l), (const uint32_t *)(const void *)(p), (n)); } while (0)
#else
#define CHK_ENTRIES(l, p, n) ((void)0)
#define chk_open() ((void)0)
#define chk_list_end(l, k) ((void)0)
#define chk_close() ((void)0)
#define chk_frame() ((void)0)
#endif

/* TA ranges >= TA_DMA_MIN bytes go through the shared DMA queue (src/dma: SH-4 DMAC ch2, FIFO with texture uploads);
 * smaller ones by store queues. Queued TA transfers reach the TA in submission order, so consecutive DMA ranges are
 * not waited for; anything written to the TA by the CPU (SQ range, pvr_list_finish) first waits for the last one. */
#define TA_DMA_MIN 4096u
static dc_dma_ticket ta_pending;
static void ta_sync(void) {
    if (ta_pending) { uint64_t t = DC_STAT_NS(); dc_dma_wait(DC_DMA_PVR, ta_pending); ta_pending = 0; ta_cur.dmawait_ns += DC_STAT_NS() - t; }
}
static void send_bytes(const uint8_t *src, uint32_t bytes) {
    ta_cur.bytes += bytes; ta_cur.xfers++;
    if (ta_mode == TA_SUBMIT_DMA && bytes >= TA_DMA_MIN) {
        dc_dma_ticket t = dc_dma_pvr(src, 0, bytes, DC_DMA_TA, 0, NULL, NULL);   /* writes the range back from cache */
        if (t) { ta_pending = t; ta_cur.dma_xfers++; return; }
        /* rejected: store queues keep the frame complete */
    }
    ta_sync();
    pvr_prim(src, bytes);
}
/* Entries [s,e) of list l: one transfer per run of chunks that follow each other in the pool. */
static void send_range(int l, uint32_t s, uint32_t e) {
    while (s < e) {
        uint32_t c = ta_chunk[l][s >> TA_CHUNK_SHIFT], n = TA_CHUNK - (s & (TA_CHUNK - 1));
        const uint8_t *src = ta_pool + (c << (TA_CHUNK_SHIFT + 5)) + ((s & (TA_CHUNK - 1)) << 5);
        while (s + n < e && ta_chunk[l][(s + n) >> TA_CHUNK_SHIFT] == ++c) n += TA_CHUNK;
        if (n > e - s) n = e - s;
        CHK_ENTRIES(l, src, n);
        send_bytes(src, 32 * n);
        s += n;
    }
}

static uint64_t open_t0, open_t1;
static uint32_t open_b0;
static uint32_t tmo, last_rtt, lw, lh, ls;  /* hang report: the scene whose render is awaited */
/* Hang report line (dc_hwwatch.c): render timeouts, the scene whose render was last awaited (render target WxH /
 * stride, or the framebuffer), TA bytes per list (opaque / punch-through / translucent) of the last frame. */
int dc_pvr_diag(char *b, int n) {
    int o = snprintf(b, (size_t)n, "pvr tmo%lu ", (unsigned long)g_tmo);
    if (last_rtt) o += snprintf(b + o, (size_t)(n - o), "rtt%lux%lu/%lu", (unsigned long)lw, (unsigned long)lh, (unsigned long)ls);
    else o += snprintf(b + o, (size_t)(n - o), "fb");
    return o + snprintf(b + o, (size_t)(n - o), " TA op%lu pt%lu tr%lu", (unsigned long)ta_last.lbytes[0],
                        (unsigned long)ta_last.lbytes[1], (unsigned long)ta_last.lbytes[2]);
}
/* "depth kept over a mid-frame flush" (below) */
static pvr_ptr_t zk_cur, zk_key;            /* the open scene's capture; the capture the kept entries belong to */
static uint32_t zk_n;                       /* kept entries */
/* 1: scene open (send its lists, then ta_close); 0: not kicked (bad target, reported): send nothing. */
int ta_open(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride) {
    if (rtt ? (rw == 0 || rh == 0 || stride < rw || (stride & 3)) : (rw | rh | stride) != 0) {
        guard_line(++g_bad, "bad target", rw, rh, stride);
        return 0;
    }
    while (ta_yuv_busy && yuv_thd != thd_get_current()) {   /* a conversion runs on another thread */
        if (!g_hold++) printf("PVR-NOTE: kick held while a YUV conversion runs (another thread)\n");
        thd_pass();
    }
    open_t0 = DC_STAT_NS(); open_b0 = ta_cur.bytes;
    DC_CRUMB(CR_TA, 0xA, (uint32_t)(uintptr_t)rtt);
    if (wait_ready() < 0) {                 /* previous scene's TA data handed to the renderer; < 0: render timed out */
        if (++tmo == 20 && dc_hw_report) {  /* PVR hung (hardware rejects something Flycast accepts): the hang report
                                             * (dc_hwwatch.c) now, its pvr line (dc_pvr_diag) names the awaited scene */
            static const char *const l[1] = { "PVR HANG: 20 render timeouts" };
            dc_hw_report(l, 1);
        }
    }
    last_rtt = rtt != 0; lw = rw; lh = rh; ls = stride;
    chk_open();
    open_t1 = DC_STAT_NS();
    if (rtt ? pvr_scene_begin_rtt(rtt, rw, rh, stride) < 0 : (pvr_scene_begin(), 0)) {   /* (checked above: not reached) */
        guard_line(++g_bad, "bad target (KOS refused)", rw, rh, stride);
        return 0;
    }
    ta_is_open = 1;
    zk_cur = rtt;
    if (rtt && rtt == zk_key) zk_n = 0;     /* the capture is drawn anew: its masks are in this scene's TR list, or gone (a clear) */
    return 1;
}
/* ---------------- 2D depth ties ----------------
 * The GS compares integer Z exactly: 2D layers drawn at one Z with ZTST GEQUAL and Z write (CSD boxes, text, icons, HUD)
 * always pass against their own earlier pieces. The CLX2 computes the depth of a pixel from a plane set up per triangle
 * with truncated arithmetic on absolute screen coordinates, so a polygon whose vertices all hold one 1/w is stored a few
 * units (2^-20 .. 2^-17 relative) off it, by an amount that differs from triangle to triangle: a later layer of equal (or
 * minimally larger) depth fails GEQUAL in whole triangles of the layer below. Console, Chip talk box: the text, the name
 * tab and the A icon missing in one triangle of the box's middle quad. Flycast interpolates such a depth exactly.
 * Before an OP or TR list goes to the TA, a run (one header and its strips) with test GEQUAL (GREATER) whose strips all have
 * one constant depth at or above (strictly above) everything written before them in the scene gets the test ALWAYS: nothing
 * stored can fail it, so the picture is the GS one, without a tie left to the hardware. Written so far: the background
 * plane (0) and the Z-writing strips in the PVR's order OP, PT, TR (punch-through always writes depth). A list sent
 * before an earlier one is complete (a streamed PT / TR list) stays as it is.
 * Depths are compared as integers: the order of non-negative floats (a NaN counts as the largest: nothing passes it).
 * A strip of varying depth (3D: z = Q, not taken from the GS Z) counts TZ_ULP float steps lower: near-plane vertices round
 * to a step above the 2D depth of the same GS Z (seen: 0x40D55556 / 0x40D55555), at a vertex or edge only.
 * Cost: every TR entry is read (about 35 cycles each, estimate); an OP / PT list over TZ_SMALL entries (3D) only while
 * depth-writing 2D strips were seen in the last TZ_HOLD scenes, else its depth counts as unknown and nothing changes (the
 * first frame of a box over a 3D scene is left to the hardware). */
#ifndef TZ_SMALL
#define TZ_SMALL 256u
#endif
#define TZ_HOLD 64
#define TZ_ULP 4
static int32_t tz_max;                      /* largest depth (float bits) written so far in the open scene */
static uint8_t tz_hold;                     /* scenes left in which large OP / PT lists are read */
static uint8_t tz_done, tz_w[TA_NLISTS];    /* lists completely sent (bits); Z write of a streamed list's current run */
#ifndef DC_NOSTATS
static uint32_t tz_fix, tz_left, tz_scn;
#endif
static inline void tz_run(uint32_t *h, int q, uint32_t ties) {   /* end of a run: h its header (NULL: sent before), q qualifies */
    if (h && q > 0) h[1] |= 7u << 29;
#ifndef DC_NOSTATS
    if (q > 0) tz_fix++; else tz_left += ties;
#else
    (void)ties;
#endif
}
/* ---------------- depth kept over a mid-frame flush ----------------
 * A scene that ends early goes on in a new one that starts from a copy of its colour; the PVR cannot load a depth buffer.
 * What the GS picture then misses first is the depth 2D code writes without colour: a full-screen quad of alpha 0, ZTST
 * ALWAYS, at the nearest Z (it hides every depth-tested draw behind it that follows), the alpha 0 window mask of the
 * Werehog radar. Those strips of the TR list - Z write, and either nothing visible (untextured, vertex alpha 0) or test
 * ALWAYS (they set the depth, visible or not) - are copied here as the list is sent, as alpha 0 strips; the next scene of
 * the same target starts its TR list with them (gs_pvr.c seg_ensure) and they are recorded again when that one is sent.
 * Belongs to one capture (zk_key), empty again at the end of the frame. Full: the rest is not kept (zk_over). */
#define ZK_MAX 96u
static uint32_t zk_e[ZK_MAX][8];
static uint32_t zk_h[8], zk_c[8];           /* the run's header (as an invisible, untextured one); the last user clip */
static uint8_t zk_on, zk_hd, zk_new = 1;        /* run: 1 its alpha 0 strips, 2 every strip; header stored; scene stored none yet */
#ifndef DC_NOSTATS
static uint32_t zk_over;
#endif
static void zk_header(const uint32_t *p, uint32_t f, int w) {
    const uint32_t b = p[2] >> 26;          /* blend: source << 3 | destination */
    zk_hd = 0;
    zk_on = !w ? 0 : f == PVR_DEPTHCMP_ALWAYS || b == (PVR_BLEND_ZERO << 3 | PVR_BLEND_ONE) ? 2
          : !(p[0] & 8) && (b == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) || b == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_ONE)) ? 1 : 0;
    if (!zk_on) return;
    memcpy(zk_h, p, 32);
    zk_h[0] &= ~(8u | 4u);                  /* no texture, no offset colour */
    zk_h[2] = (p[2] & 0x03FFFFFFu) | (uint32_t)(PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) << 26;
    zk_h[1] &= ~(1u << 25);                 /* (KOS's texture bit) */
    zk_h[3] = 0;
}
static __attribute__((noinline)) void zk_strip(uint32_t s, uint32_t e) {   /* TR entries [s, e): one strip */
    if (zk_new) { zk_new = 0; zk_n = 0; zk_key = zk_cur; }
    const uint32_t c = (zk_h[0] >> 16 & 3) != 0;
    if (zk_n + (zk_hd ? 0 : 1 + c) + (e - s) > ZK_MAX) {
#ifndef DC_NOSTATS
        if (!zk_over++) printf("PVR-NOTE: more than %u depth-only entries in a scene: not all kept over a flush\n", (unsigned)ZK_MAX);
#endif
        return;
    }
    if (!zk_hd) { if (c) memcpy(zk_e[zk_n++], zk_c, 32); memcpy(zk_e[zk_n++], zk_h, 32); zk_hd = 1; }
    for (; s < e; s++) { memcpy(zk_e[zk_n], ta_entry(TA_TR, s), 32); zk_e[zk_n][6] = 0; zk_e[zk_n++][7] = 0; }
}
uint32_t ta_zkeep(pvr_ptr_t capture, const uint32_t **e) { *e = zk_e[0]; return zk_key == capture ? zk_n : 0; }
static void tz_pass(int l, const ta_seg_t *seg, int nseg, int keep_open) {
    const int track = l == TA_PT || (tz_done & ((1u << l) - 1)) != (1u << l) - 1;   /* depth only, no change */
    if (l != TA_TR && !tz_hold) {
        uint32_t n = 0;
        for (int i = 0; i < nseg; i++) if (seg[i].e[l] > seg[i].s[l]) n += seg[i].e[l] - seg[i].s[l];
        if (n > TZ_SMALL) tz_max = INT32_MAX;       /* unknown for the rest of the scene */
    }
    if (tz_max == INT32_MAX && l != TA_TR) { if (!keep_open) tz_done |= 1u << l; return; }
    uint32_t *h = NULL, ties = 0;
    int q = 0, first = 1;                   /* q: 1 the run qualifies so far, 0 no; first: next vertex starts a strip */
    int32_t gt = 0, w = l == TA_PT || tz_w[l], z0 = 0, zm = 0, dz = 0, max = tz_max;
    uint32_t col = 0, st = 0;               /* the strip: OR of its colours, first entry */
    for (int i = 0; i < nseg; i++) {
        uint32_t s = seg[i].s[l], e = seg[i].e[l];
        while (s < e) {
            uint32_t *p = ta_entry(l, s), n = TA_CHUNK - (s & (TA_CHUNK - 1));
            if (n > e - s) n = e - s;
            s += n;
            for (; n; n--, p += 8) {
                __builtin_prefetch(p + 16);
                const uint32_t c = p[0];
                if (c >> 29 == 7) {
                    const int32_t z = (int32_t)p[3];
                    if (first) { z0 = zm = z; dz = 0; first = 0; col = p[6]; st = s - n; }
                    else { dz |= z ^ z0; if (z > zm) zm = z; col |= p[6]; }
                    if (c & (1u << 28)) {   /* end of strip */
                        if (q && (dz || z0 < max || (gt && z0 - TZ_ULP <= max))) q = 0;
                        if (h && !dz && z0 == max) ties++;
                        if (dz) zm -= TZ_ULP;
                        else if (w && h && l == TA_TR) tz_hold = TZ_HOLD;
                        if (w && zm > max) max = zm;
                        if (l == TA_TR && zk_on && (zk_on == 2 || !(col >> 24))) zk_strip(st, s - n + 1);
                        first = 1;
                    }
                } else if (c >> 29 == 4) {
                    tz_run(h, q, ties);
                    const uint32_t f = p[1] >> 29;
                    h = !track && (f == PVR_DEPTHCMP_GEQUAL || f == PVR_DEPTHCMP_GREATER) ? p : NULL;
                    q = h != NULL; gt = f == PVR_DEPTHCMP_GREATER; ties = 0;
                    w = l == TA_PT || !((p[1] >> 26) & 1);
                    if (l == TA_TR) zk_header(p, f, w);
                } else if (c >> 29 == 1 && l == TA_TR) memcpy(zk_c, p, 32);
            }
        }
    }
    tz_run(h, keep_open ? 0 : q, ties);     /* (the last run of a streamed part may go on in the next part) */
    if (!first && w && zm > max) max = zm;
    tz_max = max; tz_w[l] = (uint8_t)w;
    if (!keep_open) tz_done |= 1u << l;
}
static void tz_scene_end(void) {
    if (tz_hold) tz_hold--;
    tz_max = 0; tz_done = 0; memset(tz_w, 0, sizeof tz_w);
    zk_new = 1; zk_on = 0; zk_hd = 0;
#ifndef DC_NOSTATS
    if (!(++tz_scn & 1023)) { printf("PVR-NOTE: depth ties: %lu runs sent with ALWAYS, %lu strips left to the PVR (1024 scenes)\n", (unsigned long)tz_fix, (unsigned long)tz_left); tz_fix = tz_left = 0; }
#endif
}

uint32_t ta_send_list(int l, const ta_seg_t *seg, int nseg, int keep_open) {
    uint64_t t0 = DC_STAT_NS();
    uint32_t b0 = ta_cur.bytes;
    ta_cur.lbytes[l] -= b0;
    tz_pass(l, seg, nseg, keep_open);       /* before any byte of the list goes, and before the store queues are locked */
    pvr_list_begin(list_id[l]);             /* same list still open: continues it (store queues locked again) */
    uint32_t rs = 0, re = 0; int open = 0;
    for (int i = 0; i < nseg; i++) {
        uint32_t s = seg[i].s[l], e = seg[i].e[l];
        if (e <= s) continue;
        if (open && s == re) { re = e; continue; }     /* adjacent: one transfer */
        if (open) send_range(l, rs, re);
        rs = s; re = e; open = 1;
    }
    if (open) send_range(l, rs, re);
    ta_sync();
    chk_list_end(l, keep_open);
    if (keep_open) sq_unlock();             /* list left open: no end-of-list; pvr_list_begin locks again */
    else pvr_list_finish();                 /* blank header if empty + end-of-list */
    if (keep_open) ta_cur.submit_ns += DC_STAT_NS() - t0;   /* outside ta_open..ta_close timing */
    ta_cur.lbytes[l] += ta_cur.bytes;
    return ta_cur.bytes - b0;
}
void ta_close(void) {
    DC_CRUMB(CR_TA, 0xC, ta_cur.bytes);
    { dc_dma_ticket t = dc_dma_last(DC_DMA_PVR); if (t) dc_dma_wait(DC_DMA_PVR, t); }   /* texture uploads of this scene */
    pvr_scene_finish();
    ta_is_open = 0;
    chk_close();
    if (ta_cur.bytes == open_b0) {          /* nothing but KOS's blank list headers: measured, not an error */
        static uint32_t ne;
        if (++ne <= 4 || !(ne & 255)) printf("PVR-NOTE: empty scene kicked #%lu (rtt %lu)\n", (unsigned long)ne, (unsigned long)last_rtt);
    }
    uint64_t t2 = DC_STAT_NS();
    ta_cur.wait_ns += open_t1 - open_t0; ta_cur.submit_ns += t2 - open_t1; ta_cur.scene_ns += t2 - open_t0; ta_cur.scenes++;
    if (ta_cur.bytes - open_b0 > ta_cur.scene_peak) ta_cur.scene_peak = ta_cur.bytes - open_b0;
    tz_scene_end();
}
void ta_scene(pvr_ptr_t rtt, uint32_t rw, uint32_t rh, uint32_t stride, const ta_seg_t *seg, int nseg) {
    if (!ta_open(rtt, rw, rh, stride)) return;   /* not kicked (guard line printed) */
    for (int l = 0; l < TA_NLISTS; l++) ta_send_list(l, seg, nseg, 0);
    ta_close();
}
/* Released chunks (list streaming) are handed out again in ascending pool order (free list kept sorted descending,
 * ta_grow pops the end): a list growing after a spill gets adjacent chunks, so send_range keeps long runs (few large
 * DMA transfers; >= DC_DMA_WBACK_ALL_MIN one whole-cache writeback instead of one OCBWB per 32 bytes). Unsorted, the
 * LIFO handed them out in descending order: every chunk its own 4 KiB transfer (stress stg061: 324 transfers/frame
 * instead of ~31, +7 ms of per-line cache writeback). */
void ta_release(int l) {
    if (ta_wp[l]) {
        uint32_t incur = (uint32_t)(ta_wp[l] - (ta_we[l] - 8 * TA_CHUNK)) >> 3;   /* entries in the current chunk */
        uint32_t nch = (ta_cnt[l] - incur) / TA_CHUNK + 1;
        for (uint32_t k = 0; k < nch; k++) {
            uint16_t c = ta_chunk[l][k]; uint32_t j = ta_nfree++;
            while (j && ta_freec[j - 1] < c) { ta_freec[j] = ta_freec[j - 1]; j--; }
            ta_freec[j] = c;
        }
    }
    ta_cnt[l] = 0; ta_wp[l] = ta_we[l] = NULL;
}

void ta_frame_end(void) {
    zk_n = 0;                               /* (depth is kept within a frame only) */
    chk_frame();
    pool_reset();
    ta_last = ta_cur;
    memset(&ta_cur, 0, sizeof ta_cur);
}
void ta_flush(void) { ta_cur.flushes++; pool_reset(); }
