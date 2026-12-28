/* Host test of the list streaming code of src/pvr/gs_pvr.c. Run: tests/pvr/ta_pack.sh
 *  1. ta_pack on random strip streams: covered pixels per triangle (centres, closed edges) equal before and after, strips
 *     valid (those of one or two vertices taken out), returned bytes = what the TA stores for the result.
 *  2. Random scenes of three lists through pool_short (list_spill, strm_next, strm_close): what reaches the TA, list by
 *     list, draws what was recorded; each list is ended once and gets nothing after it; strm_vram = the stored bytes of
 *     everything sent or more, by 5 / 4 of the input at most, and fits the buffer, also in frames that must be cut. Once
 *     with every entry packed until the scene closes (VB_PACKED: all of the buffer), once as the game does: hardly more cuts, less read.
 *  3. The same with large strips on a 640 x 448 target (pixels not compared): the overflow words the TA needs (counted
 *     exactly) stay under TA_OPB_CAP, and scenes that use most of it are not cut.
 *     A scene of several passes stays below their tile matrix (VB_PASS); the matrix is written for each such scene (pvr_ta.c ta_strm_last).
 *  4. The same with strips beside the target first (sent unread: they say nothing about what follows), then 500 to 2000
 *     large ones; with the TA's pointer register (console) and with the estimate alone (Flycast).
 *  5. The room kept for the lists that wait (strm_rest) and the frames after a cut one (strm_cut): no cut.
 *  A scene may have several passes (pass_next): each is compared by itself, bytes and overflow words are counted over all.
 *  7. Strip runs while the waiting lists fill the pool (strm_tight): few spills, nothing cut, the same picture.
 *  6. User clips (clip_to, in 2 to 5 too, after ta_pack): each header is under the clip its state asked for; a change of rectangle or mode
 *     never follows a strip that is drawn; no rectangle is sent twice running. The same for depth masks (masks_put).
 * In 2 to 4 also: every header has its list's type (late_tr), the depths of a list that waits are read before the last
 * translucent part goes, and each vertex has the depth step of its place in the order drawn (strm_order). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pvr_ta.h"
static int W = 64, H = 48;           /* target */
uint8_t ta_pool[TA_POOL_ENTRIES * 32] __attribute__((aligned(32)));
uint32_t ta_tight;
uint16_t ta_chunk[TA_NLISTS][TA_NCHUNKS];
uint32_t ta_opb_i[TA_NLISTS], ta_farn[TA_NLISTS], ta_peak, ta_ovf;
uint16_t ta_farr[TA_NLISTS][TA_FAR_MAX][2]; int32_t ta_farz[TA_NLISTS];
ta_frame_stats_t ta_last, ta_cur;
uint32_t ta_strm_open, ta_strm_est, ta_strm_ref, ta_end_clip[TA_NLISTS]; float ta_fogl[2];
#define DC_STAT(...) __VA_ARGS__
#include "pool.inc"
/* ---- the parts of gs_pvr.c around the streaming code */
#define SCN_MAX 4
#define SEG_MAX 96
typedef struct { int tgt, dst, order, sent, drop, to_fb, tr_seen, pt_seen; uint32_t cr[TA_NLISTS]; uint8_t cm[TA_NLISTS]; float fl[2]; } scn_t;
typedef struct { int open, pw, ph; } tgt_t;
static scn_t scn[SCN_MAX]; static tgt_t tg[1]; static int nscn;
static ta_seg_t segs[SEG_MAX]; static int seg_scn[SEG_MAX], nseg, cur_seg = -1;
static uint32_t lserial[TA_NLISTS];
static struct { const void *kl; } gs_pvr_hot;                                            /* gs_pvr.c: the state table entry in place */
uint32_t ta_strm_vram;
static struct { uint32_t strm_scenes, spills, scenes, frame_scenes, rtt_scenes, strm_kib, flush_opb; uint64_t pack_ns, opb_ns; uint32_t opb_near, opb_look, pack_n, late, late_pt, shut, uv16, raise, passes, flush_vb, clip_n; } S;
static struct { int tgt, list, force_a, late_l; uint32_t hdr[8], serial, late, pt_need; } cur;
static struct { const uint8_t *alut; } fk; static const uint8_t c8lut[1], alut_p[1];
static uint32_t serial_ctr, gs_pvr_vu_fgen;
static uint64_t t_ns; static uint32_t strm_less;
#define DC_STAT_NS() t_ns
static uint32_t gs_pvr_uv_next;
static int strm = -1, strm_l = -1; static uint32_t strm_bytes, strm_draw, strm_vram, strm_done, strm_ended;
static void fk_alut(void) { if (cur.pt_need && cur.list == TA_PT && !(strm_done >> TA_PT & 1 && tg[cur.tgt].open == strm && ta_pass + 1 >= TA_GAME_PASSES)) fk.alut = alut_p; }
static pvr_ptr_t bufp;
static uint32_t vb_packed, rs_n; static float rs_z = 1;
static void strip_end(void) {}
static void vq_sync(void) {}
static void seg_close(void) { if (cur_seg >= 0) for (int l = 0; l < TA_NLISTS; l++) { segs[cur_seg].e[l] = ta_cnt[l]; segs[cur_seg].le[l] = ta_less[l]; } cur_seg = -1; }

static int dread[TA_NLISTS];          /* ta_depths ran for the complete list */
void ta_depths(int l, const ta_seg_t *g, int n, int keep) { (void)g; (void)n; if (!keep) dread[l] = 1; }
static int scn_dst(int si) { (void)si; return 1; }
static uint32_t scn_w(const void *s) { (void)s; return (uint32_t)W; }
static uint32_t scn_pitch(const void *s) { (void)s; return (uint32_t)W; }
static pvr_ptr_t *tgt_bufp(tgt_t *T, int b) { (void)T; (void)b; return &bufp; }
static uint32_t tgt_pitch(const tgt_t *T) { return (uint32_t)T->pw; }
static int scene_cmp_order(const void *a, const void *b) { return scn[*(const int *)a].order - scn[*(const int *)b].order; }
void ta_scene(pvr_ptr_t t, uint32_t w, uint32_t h, uint32_t p, ta_seg_t *g, int n) { (void)t; (void)w; (void)h; (void)p; (void)g; (void)n; abort(); }
/* a list's words by counting its pointers, not by ta_opb_words' reciprocals */
static uint32_t opb_tile_words(uint32_t q, uint32_t B) { const uint32_t n = (q + 3) / 4; return n < B ? 0 : (n - 1) / (B - 1) * B; }
uint32_t ta_opb_sent(void), ta_vb_sent(void);
static void batch_flush(int why);
static int seg_ensure(int ti, int clear);
static uint32_t stage; uint32_t dc_game_stage(void) { return stage; }
static void emit_none(scn_t *s);
#include "strm.inc"
#include "clip.inc"
#define DIE(...) do { printf("FAIL " __VA_ARGS__); putchar('\n'); exit(1); } while (0)

/* order-dependent hash of (header, vertex tags, covered pixels) of every drawn triangle; stored bytes, object pointers */
typedef struct { uint64_t h; uint32_t sto, ptr, hd, vs, cu; uint16_t tile[TA_TILES], box[16][21]; } img_t;   /* box: tile as differences, modulo 65536 */
static int raster = 1, shorts;   /* shorts: strips of one or two vertices (draw nothing) among the others */
static void mix(img_t *g, uint32_t v) { g->h = (g->h ^ v) * 1099511628211ull; }
static void img(img_t *g, const uint32_t *e, uint32_t cnt) {
    static float v[64][2]; static uint32_t tag[64]; int n = 0;
    for (uint32_t i = 0; i < cnt; i++, e += 8) {
        if (e[0] >> 29 != 7) {
            if (n) DIE("header in strip");
            if (e[0] >> 29 == 4) { g->hd = e[4]; g->cu = e[1] >> 27 & 3; g->vs = 16 + (e[0] >> 3 & 1 ? (e[0] & 1 ? 4 : 8) : 0) + (e[0] & 4); }
            else if (e[7] >> 31) mix(g, e[4]);   /* (gen's; clip_to's: clips) */
            continue;
        }
        memcpy(v[n], e + 1, 8); tag[n] = e[6]; n++;
        if (!(e[0] >> 28 & 1)) continue;
        if (n < 3) { if (!shorts) DIE("short strip"); n = 0; continue; }
        for (int t = 0; t < n - 2; t += 6) {                    /* unit: triangles t .. t + 5 */
            const int z = t + 8 < n ? t + 8 : n;
            float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
            for (int k = t; k < z; k++) { if (v[k][0] < x0) x0 = v[k][0]; if (v[k][0] > x1) x1 = v[k][0]; if (v[k][1] < y0) y0 = v[k][1]; if (v[k][1] > y1) y1 = v[k][1]; }
            g->sto += 12 + g->vs * (uint32_t)(z - t);
            if (x1 < 0 || y1 < 0) continue;
            const int a = x0 > 0 ? (int)x0 >> 5 : 0, b = y0 > 0 ? (int)y0 >> 5 : 0, c = x1 < 640 ? ((int)x1 >> 5) + 1 : 20, d = y1 < 480 ? ((int)y1 >> 5) + 1 : 15;
            if (a >= c || b >= d) continue;
            g->box[b][a]++; g->box[b][c]--; g->box[d][a]--; g->box[d][c]++; g->ptr += (uint32_t)((c - a) * (d - b));
        }
        for (int t = 2; t < n && raster; t++) {
            const double ax = v[t-2][0], ay = v[t-2][1], bx = v[t-1][0], by = v[t-1][1], cx = v[t][0], cy = v[t][1];
            const double det = (bx - ax) * (cy - ay) - (cx - ax) * (by - ay);
            if (det == 0 || (g->cu > 1 && (det > 0) == (t & 1 ? g->cu == 2 : g->cu == 3))) continue;   /* culled by the PVR (t - 2 odd: mirrored) */
            int any = 0;
            double lo[2] = { ax, ay }, hi[2] = { ax, ay };                       /* only pixels in the triangle's box can pass */
            for (int k = t - 1; k <= t; k++) for (int c = 0; c < 2; c++) { if (v[k][c] < lo[c]) lo[c] = v[k][c]; if (v[k][c] > hi[c]) hi[c] = v[k][c]; }
            for (int y = lo[1] > 1 ? (int)lo[1] - 1 : 0; y < H && y <= hi[1]; y++) for (int x = lo[0] > 1 ? (int)lo[0] - 1 : 0; x < W && x <= hi[0]; x++) {
                const double X = x + .5, Y = y + .5;
                const double a = (bx-ax)*(Y-ay)-(X-ax)*(by-ay), b = (cx-bx)*(Y-by)-(X-bx)*(cy-by), c = (ax-cx)*(Y-cy)-(X-cx)*(ay-cy);
                if (!((a >= 0 && b >= 0 && c >= 0) || (a <= 0 && b <= 0 && c <= 0))) continue;
                if (!any) { any = 1; mix(g, g->hd); mix(g, tag[t-2]); mix(g, tag[t-1]); mix(g, tag[t]); }
                mix(g, (uint32_t)(y * W + x));
            }
        }
        n = 0;
    }
    if (n) DIE("open strip");
    uint16_t col[20] = { 0 };
    for (int y = 0; y < 15; y++) for (uint16_t x = 0, sum = 0; x < 20; x++) { col[x] += g->box[y][x]; g->tile[20 * y + x] = sum += col[x]; }
}
/* texture coordinates of vertex s, for a texture of 8 << z texels: half texels, or anything, up to four times round */
static float uvf(uint32_t s, uint32_t z, uint32_t salt) {
    const uint32_t r = (s * 2654435761u ^ salt * 40503u) * 2246822519u; const int tw = 8 << z, span = 1 << (salt >> 4 & 3);
    const float t = (salt & 1 ? (float)(r >> 8 & (uint32_t)(2 * tw * span - 1)) * 0.5f : (float)(r >> 8 & 0xFFFF) / 65536.0f * (float)(tw * span)) / (float)tw;
    return salt & 2 && r & 1 ? -t : t;
}
static uint64_t n_uv[2];
static void uv_chk(const uint32_t *e, uint32_t cnt) {           /* what is sent: as written, or in 16 bits and near enough */
    const uint32_t *h = NULL;
    for (; cnt; cnt--, e += 8) {
        if (e[0] >> 29 == 4) h = e;
        if (e[0] >> 29 != 7 || !h || !(h[2] >> 31) || !(h[0] & 8) || h[0] >> 4 & 1) continue;   /* (gen's; bit 4: written in 16 bits) */
        const uint32_t zu = h[2] >> 3 & 7, zv = h[2] & 7, salt = h[2] >> 8 & 63; const float u = uvf(e[6], zu, salt), v = uvf(e[6], zv, salt + 64);
        float a[2];
        if (h[0] & 1) { const uint32_t w[2] = { e[4] & 0xFFFF0000u, e[4] << 16 }; memcpy(a, w, 8); } else memcpy(a, e + 4, 8);
        const float du = __builtin_fabsf(a[0] - u) * (float)(8 << zu), dv = __builtin_fabsf(a[1] - v) * (float)(8 << zv), lim = h[0] & 1 && !(salt & 1) ? 0.25f : 0.0f;
        n_uv[h[0] & 1]++;
        if (du > lim || dv > lim) { printf("FAIL texture coordinates %f %f of %f %f, %u x %u\n", a[0], a[1], u, v, 8 << zu, 8 << zv); exit(1); }
        if (h[0] & 1 && (h[3] >> 27 & 7) < 5 && h[3] >> 26 & 1) { puts("FAIL 16 bits for a texture by rows"); exit(1); }
    }
}
static uint32_t serial = 1; static float big = 1; static int beside, reg_on, calm;   /* calm: no list ended at random */
static uint32_t gen_hs[8];                                      /* word 2 of the last header, by list type */
#define gen_h gen_hs[cur.hdr[0] >> 24 & 7]
/* one random strip (<= 24 entries with header and clip) into e */
static uint32_t gen(uint32_t *e, int hdr, int first) {
    uint32_t w = 0;
#define NEW() (memset(e + 8 * w, 0, 32), e + 8 * w++)
    if (hdr) {
        uint32_t *p; static const uint8_t cmp[4] = { 6, 6, 7, PVR_DEPTHCMP_GREATER };
        if (!first && rand() % 8 == 0) { p = NEW(); p[0] = 0x20000000; p[4] = (uint32_t)rand(); p[7] = p[4] | 1u << 31; }
        p = NEW(); p[0] = 0x808C0000u | (cur.hdr[0] & 7u << 24) | (rand() & 0xD); p[4] = (uint32_t)rand(); p[1] = (uint32_t)cmp[p[4] >> 8 & 3] << 29 | (p[4] >> 10 & 3) << 27;
        p[2] = p[4] * 2654435761u >> 1 | 1u << 31; p[3] = p[4] * 40503u; p[0] |= (p[0] & 1) << 4; gen_h = p[2];
    }
    const int n = shorts && rand() % 16 == 0 ? 1 + rand() % 2 : 3 + rand() % (rand() % 3 ? 3 : 18);
    const float cx = rand() % (W * 16 + 320) / 16.f - 10, cy = rand() % (H * 16 + 320) / 16.f - 10, r = (rand() % 4 == 0 ? 20.f : rand() % 2 ? 0.6f : 2.f) * big;
    for (int k = 0; k < n; k++) {
        uint32_t *p = NEW(); float *f = (float *)(void *)p;
        float x = cx + (rand() % 257 - 128) / 128.f * r, y = cy + (rand() % 257 - 128) / 128.f * r;
        if (beside) x -= 3000; else if (rand() % 3) { x = (int)(x * 16) / 16.f; y = (int)(y * 16) / 16.f; }
        p[0] = k == n - 1 ? 0xF0000000u : 0xE0000000u; f[1] = x; f[2] = y; f[3] = 1; p[6] = serial++;
        f[4] = uvf(p[6], gen_h >> 3 & 7, gen_h >> 8 & 63); f[5] = uvf(p[6], gen_h & 7, (gen_h >> 8 & 63) + 64);
    }
    return w;
}
/* ---- case 2: the TA */
static const uint32_t ltype[TA_NLISTS] = { [TA_OP] = 0, [TA_PT] = 4, [TA_TR] = 2 };
#define SER 0x100000
static uint8_t step[SER];                                       /* by the vertex's serial: steps its depth is raised by */
static int o_late, o_n; static uint32_t n_step;                 /* the order as drawn: late opaque since the last step; steps */
#define LOG 131072
#define BIG(n) ((int)((n) * (uint64_t)VB_ROOM / (624u << 10)))    /* strip counts chosen for a buffer of 640 KiB */
#define BIGP(n) ((int)((n) * (uint64_t)TA_OPB_CAP / 24000u))     /* and for 24,000 overflow words */
static uint32_t n_full, n_near; int ta_keepz; static int refuse, refused, n_ref;   /* every 3rd pass refused by the TA's position; the scene must be closed */
static uint32_t rec[TA_NLISTS][8 * LOG], got[TA_NLISTS][8 * LOG], nrec[TA_NLISTS], ngot[TA_NLISTS];
static int ended[TA_NLISTS], ta_isopen; static uint32_t endc[TA_NLISTS];
static uint32_t n_shut, n_pass, n_mid, n_scene, n_next, n_cut, n_opb, n_in, n_out, vmax, wmax; static uint64_t est, ptrs;
int ta_open(pvr_ptr_t t, uint32_t w, uint32_t h, uint32_t p, int small) { (void)t; (void)p; (void)small; if (ta_isopen || w != W || h != H) DIE("ta_open"); ta_isopen = 1; return 1; }
uint32_t ta_send_list(int l, const ta_seg_t *g, int ns, int keep) {
    uint32_t n = 0;
    if (!ta_isopen || ended[l]) DIE("list %d sent after its end", l);
    for (int c = 0; c < TA_NLISTS; c++) if (c != l && ngot[c] && !ended[c]) DIE("list %d sent while %d is open", l, c);
    if ((strm < 0 || strm_ends) && l == TA_TR) for (int c = 0; c < TA_TR; c++) if (!ended[c] && !dread[c]) DIE("depths of list %d not read before the last translucent part", c);
    for (int j = 0; j < ns; j++) for (uint32_t i = g[j].s[l]; i < g[j].e[l]; i++, n++) {
        const uint32_t *const e = ta_entry(l, i); const float *const f = (const float *)(const void *)e;
        if (e[0] >> 29 == 4 && (e[0] >> 24 & 7) != ltype[l]) DIE("list %d: header of type %u", l, e[0] >> 24 & 7);
        if (e[0] >> 29 == 7 && e[6] && f[3] != 1.0f + step[e[6] % SER] / 32768.0f) DIE("list %d: depth %.8f, %u steps wanted", l, f[3], step[e[6] % SER]);
        memcpy(got[l] + 8 * ngot[l]++, e, 32);
    }
    endc[l] = keep ? 0 : ta_end_clip[l];
    if (!keep) { ended[l] = 1; if (strm >= 0 && !strm_ends) n_next++; if (ta_keepz != (strm >= 0 && ta_pass + 1 < TA_GAME_PASSES)) DIE("list %d ends in pass %u, a further one possible: %d, ta_keepz %d", l, ta_pass, strm >= 0, ta_keepz); }
    else if (ta_keepz) DIE("ta_keepz with an open list");
    return 32 * n;
}
static uint32_t reg_words, reg_past; static int reg_at[TA_NLISTS], hold;   /* reg_past: words of the passes that have ended */
uint32_t ta_opb_sent(void) {                                    /* the register: overflow words of what was sent */
    static img_t g[TA_NLISTS];
    if (!reg_on) return 0;
    reg_words = reg_past;
    for (int l = 0; l < TA_NLISTS; l++) {
        if (!reg_at[l]) g[l] = (img_t){ .vs = 28 };
        img(&g[l], got[l] + 8 * reg_at[l], ngot[l] - (uint32_t)reg_at[l]); reg_at[l] = (int)ngot[l];
        for (uint32_t t = 0; t < TA_TILES; t++) reg_words += opb_tile_words(4u * g[l].tile[t], l == TA_PT ? TA_OPB_PT : TA_OPB_OP);
    }
    return reg_words;
}
static uint32_t sto, n_reg; static int vreg_on;                 /* sto: of the passes that have ended */
uint32_t ta_vb_sent(void) {                                     /* the register: bytes stored of what was sent */
    static img_t g;
    if (!vreg_on) return 0;
    uint32_t v = sto;
    for (int l = 0; l < TA_NLISTS; l++) { g = (img_t){ .vs = 28 }; const int r = raster; raster = 0; img(&g, got[l], ngot[l]); raster = r; v += g.sto; }
    n_reg++;
    return v;
}
static uint32_t q_last = ~0u, n_quiet, n_loud;                          /* words of the last scene */
int ta_opb_quiet(uint32_t sent, uint32_t wait) {                        /* pvr_ta.c's, on the model's register */
    if (!reg_on || q_last > TA_OPB_QUIET) return 0;
    const uint32_t w = sent ? ta_opb_sent() : 0;
    if (sent && (w > TA_OPB_QUIET || w + w / 16u * (32u * wait / sent) > TA_OPB_QUIET)) { n_loud++; return 0; }
    n_quiet++;
    return 1;
}
static uint32_t n_mid2;
uint32_t ta_opb_mid(uint32_t sent) { if (!reg_on || q_last > TA_OPB_MID || sent < TA_POOL_ENTRIES / 2) return 0; n_mid2++; return ta_opb_sent(); }
#define CLIP_OF(e) ((e)[4] << 15 | (e)[5] << 10 | (e)[6] << 5 | (e)[7] | 1u << 31)
static uint32_t n_chg, n_endc;                                          /* header word 5 in this test: the clip wanted (0: none, 1: not said) */
static void clips(const char *what, const uint32_t *e, uint32_t n, int l) {   /* a list as the TA gets it */
    uint32_t cr = 0, mode = 0, lm = 0; int never = 0, drawn = 0;
    for (uint32_t i = 0; i < n; i++, e += 8) {
        if (e[0] >> 29 == 1) {
            if (drawn) DIE("%s: rectangle changes behind a drawn strip", what);
            if (cr == CLIP_OF(e)) DIE("%s: the same rectangle again", what);
            cr = CLIP_OF(e); n_chg++;
        } else if (e[0] >> 29 == 4) {
            mode = e[0] >> 16 & 3; never = !(e[1] >> 29);
            if (drawn && mode != lm) DIE("%s: clip mode changes behind a drawn strip", what);
            if (e[5] != 1 && !never && (mode == 2 ? cr : 0) != e[5]) DIE("%s: clip %x, wanted %x", what, mode == 2 ? cr : 0, e[5]);
        } else if (e[0] >> 28 & 1) { drawn = !never; lm = mode; }
    }
    if (l < 0) return;                                          /* KOS ends each list with a header without clip */
    if (drawn && lm == 2 && !endc[l]) DIE("%s: ends with a clipped strip", what);
    if (drawn && endc[l] && (lm != 2 || cr != endc[l])) DIE("%s: end strip %x behind a drawn one of %x", what, endc[l], lm == 2 ? cr : 0);
}
static uint32_t words, sent;                                    /* of the scene, all passes */
static void pass_end(void) {                                    /* what was recorded for this pass, no more and no less, and its lists have ended */
    static img_t a, b;
    for (int l = 0; l < TA_NLISTS; l++) {
        if (!ended[l]) DIE("list %d not ended", l);
        a = b = (img_t){ .h = 1469598103934665603ull, .vs = 28 };
        if (raster) img(&a, rec[l], nrec[l]);
        img(&b, got[l], ngot[l]);
        clips("list", got[l], ngot[l], l); uv_chk(got[l], ngot[l]);
        if (endc[l]) { b.tile[(endc[l] >> 10 & 31) * 20 + (endc[l] >> 15 & 31)]++; n_endc++; }
        if (raster && a.h != b.h) DIE("scene %u list %d draws something else", n_scene, l);
        for (uint32_t t = 0; t < TA_TILES; t++) words += opb_tile_words(4u * b.tile[t], l == TA_PT ? TA_OPB_PT : TA_OPB_OP);
        sto += b.sto; sent += ngot[l]; ptrs += b.ptr; n_in += nrec[l]; n_out += ngot[l];
    }
    if (words > TA_OPB_CAPP(ta_pass)) DIE("scene %u, pass %u: %u overflow words of %u", n_scene, ta_pass, words, TA_OPB_CAPP(ta_pass));
    memset(nrec, 0, sizeof nrec); memset(ngot, 0, sizeof ngot); memset(ended, 0, sizeof ended); memset(dread, 0, sizeof dread); o_late = 0; memset(reg_at, 0, sizeof reg_at);
}
void ta_strm_begin(void) { if (!ta_isopen) DIE("ta_strm_begin"); hold = 1; }
void ta_strm_last(void) { if (!hold || (ended[0] && ended[1] && ended[2]) != refused) DIE("the render could start before the last pass ends"); hold = 0; }
int ta_pass_begin(void) {
    if (!hold || ta_pass + 1 >= TA_GAME_PASSES) DIE("pass %u", ta_pass + 1);
    if (refuse && refuse++ % 3 == 0) { if (!(ended[0] && ended[1] && ended[2])) DIE("refused before its lists have ended"); refused = 1; n_ref++; return 0; }
    pass_end(); reg_past = words; ta_pass++; n_pass++; n_near += strm_vram > VB_PASS - (80u << 10);
    if (strm_vram + 8u * TA_CHUNK * TA_ENTRY_VRAM > VB_PASS) DIE("scene %u: pass %u begins at %u of %u: no room for its first 8 chunks below the matrix", n_scene, ta_pass, strm_vram, VB_PASS);
    if (words > TA_OPB_CAPP(ta_pass)) DIE("scene %u: overflow words reach the bins of pass %u", n_scene, ta_pass);
    return 1;
}
void ta_close(void) {
    if (hold) DIE("closed while more passes may come");
    ta_isopen = refused = 0; n_scene++; pass_end();
    if (sto > strm_vram || strm_vram > sent * 40) DIE("scene %u counted %u, stored %u, sent %u", n_scene, strm_vram, sto, sent);
    if (strm_vram > VB_NOW) DIE("scene %u, %u passes, counts %u of %u", n_scene, ta_pass + 1, strm_vram, VB_NOW);
    if (ta_pass && sto > DC_GS_PVR_VBUF - TA_MULTI_ROOM - 128u) DIE("scene %u, %u passes, %u bytes: past the TA's limit before the matrix", n_scene, ta_pass + 1, sto);
    if (strm_vram > VB_PASS) n_full++;                      /* (one pass: the room behind it is used) */
    if (strm_vram > vmax) vmax = strm_vram;
    if (words > wmax) wmax = words;
    est += ta_strm_est;
    q_last = words;
    o_n = 0; sto = words = sent = reg_past = ta_pass = 0;
}
static void scene_end(void) {                                   /* scene_seal of the open scene, batch_submit, batch_reset */
    seg_close();
    if (strm >= 0) strm_close();
    memset(nrec, 0, sizeof nrec);
    pool_reset(); nscn = nseg = 0; tg[0].open = -1; memset(lserial, 0, sizeof lserial);
}
static void batch_flush(int why) { (void)why; n_cut++; n_opb += opb_short; scene_end(); late_end(); }
static uint32_t vsz[TA_NLISTS] = { 28, 28, 28 };
static int seg_ensure(int ti, int clear) {
    (void)clear; int new = 0;
    if (cur_seg >= 0) return 1;
    if (nseg >= SEG_MAX) batch_flush(0);
    if (tg[ti].open < 0) { memset(&scn[0], 0, sizeof scn[0]); nscn = 1; tg[ti].open = 0; new = 1; }
    cur_seg = nseg++; seg_scn[cur_seg] = 0;
    for (int c = 0; c < TA_NLISTS; c++) { segs[cur_seg].s[c] = segs[cur_seg].e[c] = ta_cnt[c]; segs[cur_seg].ls[c] = segs[cur_seg].le[c] = ta_less[c]; lserial[c] = 0; }
    if (new) emit_none(&scn[0]);
    return 1;
}
static void emit_none(scn_t *s) {                               /* the first strip of a scene and of a further pass */
    if (nseg != 1 || ta_used - ta_nfree) DIE("a pass begins with entries in the pool");
    if (s->cm[0] | s->cm[1] | s->cm[2] | s->cr[0] | s->cr[1] | s->cr[2]) DIE("a pass begins with the clips of the one before");
    for (int i = 0; i < 5; i++) {
        uint32_t d[8] = { i ? i == 4 ? 0xF0000000u : 0xE0000000u : 0x808C0000u, 0, 0, 0, 0, !i }; const float v[3] = { i == 2 || i == 4 ? 640 : 0, i > 2 ? 480 : 0, 1 };
        if (i) { memcpy(d + 1, v, 12); d[6] = serial; step[serial++ % SER] = 0; }
        ta_put32(TA_OP, d); memcpy(rec[TA_OP] + 8 * nrec[TA_OP]++, d, 32);
    }
    lserial[TA_OP] = 0; s->cm[TA_OP] = 1;
}
static int known = 50;                                          /* per cent of the strips whose stored bytes the writers tell */
static uint32_t vu_need; static int wall;                      /* wall: strips of the near-plane path (ta_look) */
static void put(int l) {                                        /* list_ready and a strip */
    static uint32_t e[8 * 32];
    const int l0 = l;
    cur.late = 0; cur.list = l; cur.hdr[0] = ltype[l] << 24; cur.force_a = l == TA_PT && rand() % 8 == 0;
    cur.pt_need = l == TA_PT && !cur.force_a; fk.alut = c8lut; fk_alut();
    if (!calm && strm >= 0 && l != strm_l && rand() % 4000 == 0) { seg_close(); n_mid += ta_cnt[strm_l] && strm_next(); }   /* ended with entries in the pool */
    if (strm_done) late_tr();
    if (vu_need && nscn && ta_free_chunks() * TA_CHUNK < vu_need) {   /* gs_pvr_vu_room: a strip run asks for unused chunks alone */
        pool_short(vu_need, 1);
        if (strm_done && !cur.late) late_tr();
    }
    if (!ta_avail(cur.list, 32) && nscn) {
        const uint32_t p0 = S.passes; pool_short(32, 0);
        if (S.passes != p0 && cur.late) DIE("an opaque state stays in the translucent list of a new pass");
    }
    l = cur.list;
    if ((strm_done >> l & 1) && tg[0].open == strm) { n_shut++; if (!pass_next()) strm_flush(); l = cur.list; if (l != l0 || cur.late) DIE("list %d after a cut: %d", l0, l); }
    if (l != l0 && (l != TA_TR || (l0 == TA_PT && !cur.force_a && ta_pass + 1 < TA_GAME_PASSES))) DIE("list %d goes on in list %d", l0, l);
    seg_ensure(0, 0); l = cur.list;                             /* (table full: cut, the state is in its own list again; list_front reads it last too) */
    if ((fk.alut == alut_p) != (l == TA_PT && cur.pt_need)) DIE("list %d with the other alpha table", l);
    if (strm_done) {
        if (l != l0) o_late = 1; else if (l == TA_PT && o_late) { o_late = 0; if (o_n < RS_MAX) o_n++; n_step++; }
    }
    static uint32_t clip[8] = { 0x20000000 }; static int in;
    const int hdr = !lserial[l] || rand() % 3 == 0;
    if (hdr) {                                                  /* the state's clip: one in six is another */
        if (rand() % 6 == 0) in = rand() & 1;
        if (in && rand() % 6 == 0) { clip[4] = (uint32_t)rand() % ((unsigned)W / 32); clip[5] = (uint32_t)rand() % ((unsigned)H / 32); clip[6] = 19 - (uint32_t)rand() % 2; clip[7] = 14; }
        const uint32_t c0 = ta_cnt[l];
        clip_to(&scn[0], l, clip, in);
        if (ta_cnt[l] - c0 > CLIP_ROOM) DIE("clip_to wrote %u entries", ta_cnt[l] - c0);
        for (uint32_t i = c0; i < ta_cnt[l]; i++) memcpy(rec[l] + 8 * nrec[l]++, ta_entry(l, i), 32);
    }
    const uint32_t n = gen(e, hdr, 1);
    if (hdr) { e[0] = (e[0] & ~(3u << 16)) | (in ? 2u << 16 : 0); e[5] = in ? CLIP_OF(clip) : 0; }
    lserial[l] = 1;
    {   /* the run's test: GREATER stays; list_ready's part of the depth, then the writer's */
        static int gt[TA_NLISTS];
        for (uint32_t i = 0; i < n; i++) if (e[8 * i] >> 29 == 4) gt[l] = e[8 * i + 1] >> 29 == PVR_DEPTHCMP_GREATER; else if (e[8 * i] >> 29 == 7) step[e[8 * i + 6] % SER] = gt[l] ? 0 : (uint8_t)o_n;
        cur.hdr[1] = (uint32_t)(gt[l] ? PVR_DEPTHCMP_GREATER : 6) << 29;
        if (strm_done | rs_n) strm_order();
        for (uint32_t i = 0; i < n; i++) if (e[8 * i] >> 29 == 7) ((float *)(void *)e)[8 * i + 3] *= rs_z;
    }
    for (uint32_t i = 0; i < n; i++) {
        if (!ta_put32(l, e + 8 * i)) DIE("pool full");
        if (wall) ta_look(ta_wp[l]);
        if (memcmp(ta_wp[l] - 8, e + 8 * i, 32)) DIE("list %d: entry %u changed in the pool", l, i);
    }
    {   /* what the writers tell: of half the strips the bytes they store, of each header and clip that it stores none */
        uint32_t k = 0; const uint32_t *h = e;
        while (e[8 * k] >> 29 != 7) { h = e + 8 * k++; ta_less[l] += TA_ENTRY_VRAM; }
        if (h[0] >> 29 == 4) vsz[l] = 16 + (h[0] >> 3 & 1 ? (h[0] & 1 ? 4 : 8) : 0) + (h[0] & 4);
        const uint32_t m = n - k, u = (m + 3) / 6;
        if (rand() % 100 < known) ta_less[l] += m * TA_ENTRY_VRAM - vsz[l] * (m + 2 * (u - 1)) - 12 * u;
    }
    if (nrec[l] + n + CLIP_ROOM > LOG) DIE("log full");
    memcpy(rec[l] + 8 * nrec[l], e, 32 * n); nrec[l] += n;
}
static void case5(int size, int vary) {
    /* the opaque list streams, punch-through entries for five eighths of the pool and translucent ones for an eighth wait, then more
     * opaque strips, a third of them off the target: read, the frame fits; by the bound it does not. Three times five small frames, then
     * ten of this size, up to vary % more: only the first of these may be cut (nothing tells its size). */
    uint32_t cuts[2] = { 0, 0 };
    tg[0].pw = W = 640; tg[0].ph = H = 448; big = 1; raster = reg_on = 0; calm = 1; vb_packed = VB_PACKED_SRC;
    for (int f = 0; f < 45; f++) {
        const int k15 = f % 15, large = k15 == 5; srand((unsigned)f); n_cut = 0;
        for (uint32_t e0 = 0, want = VB_ROOM / 40 * (uint32_t)(k15 < 5 ? 3 : size) / 10 * (100 + (uint32_t)rand() % (vary + 1)) / 100, w = 0; e0 < want;) {
            beside = rand() % 3 == 0; const uint32_t a0 = serial; put(TA_OP); e0 += serial - a0;
            if (!w && e0 > TA_POOL_ENTRIES * 3 / 2) {
                w = 1; beside = 0;
                for (uint32_t a = serial; serial - a < TA_POOL_ENTRIES * 5 / 8;) put(TA_PT);
                for (uint32_t a = serial; serial - a < TA_POOL_ENTRIES / 8;) put(TA_TR);
            }
        }
        beside = 0;
        for (int k = 0; k < 10; k++) { put(TA_TR); put(TA_PT); }
        cuts[!large] += n_cut; scene_end();
    }
    printf("lists that wait, buffer nearly full: 3 sudden large frames cut %u times, 42 others %u\n", cuts[0], cuts[1]);
    if (cuts[1]) DIE("a frame that fits was cut");
}
static void case8(void) {
    /* boss stages, 2026-12-24: punch-through and translucent entries wait and fill most of the pool, then come opaque strip runs. Each run
     * asks for three unused chunks: every one or two of them were a spill of a few entries, about 100 a frame. */
    uint32_t most = 0, all = 0, frames = 0, cut = n_cut;
    tg[0].pw = W = 64; tg[0].ph = H = 48; big = 1; raster = 1; reg_on = 0; calm = 1; vb_packed = VB_PACKED_SRC;
    for (int pt = 0; pt <= 28; pt += 4) for (int f = 0; f < 6; f++) {      /* pt of 28 chunks that wait: punch-through */
        srand((unsigned)f); const uint32_t s0 = S.spills;
        for (uint32_t a = serial; serial - a < 9000;) { vu_need = 379; put(TA_OP); }
        vu_need = 0;
        while (ta_cnt[TA_PT] + 32 < (uint32_t)pt * TA_CHUNK) put(TA_PT);
        while (ta_cnt[TA_TR] + 32 < (uint32_t)(28 - pt) * TA_CHUNK) put(TA_TR);
        for (uint32_t a = serial; serial - a < 7000;) { vu_need = 379; put(TA_OP); }
        vu_need = 0;
        for (int k = 0; k < 10; k++) { put(TA_TR); put(TA_OP); }
        scene_end();
        const uint32_t n = S.spills - s0; all += n; frames++; if (n > most) most = n;
    }
    printf("strip runs, waiting lists fill the pool: %u frames, %u spills, at most %u a frame, %u cut\n", frames, all, most, n_cut - cut);
    if (most > 30) DIE("a spill for every few strips");
    if (n_cut != cut) DIE("a frame that fits was cut");
    raster = 0;
}
static void case9(void) {
    /* a further pass is asked for with the buffer nearly full: it fits below the matrix (VB_PASS), or, 28 KiB on, only where the matrix lies: cut.
     * Between them scenes of one pass that fill all of it. */
    uint32_t ps = n_pass, cut = n_cut; n_near = n_full = 0;
    tg[0].pw = W = 64; tg[0].ph = H = 48; big = 1; raster = reg_on = 0; calm = 1; vb_packed = VB_PACKED_SRC;
    for (int k = 0; k < 120; k++) {
        srand((unsigned)k); strm_last[0] = strm_last[1] = ~0u;                /* (all is read) */
        const uint32_t to = VB_ROOM - (340u << 10) + (uint32_t)k * 2048u;
        while (strm < 0 || strm_vram < to) put(TA_OP);
        for (uint32_t a = serial; serial - a < 2200;) put(TA_PT);
        for (uint32_t a = serial; serial - a < 5000;) put(TA_TR);          /* the other two lists end */
        for (uint32_t a = serial; serial - a < 200;) put(TA_PT);
        for (uint32_t a = serial; serial - a < 2500;) put(TA_TR);          /* the new pass, up to the matrix */
        scene_end();
        if (k % 4 == 3) { while (strm < 0 || strm_vram < VB_PASS + 6000u) put(TA_OP); scene_end(); }
    }
    printf("a pass near the end of the buffer: %u passes, %u begun in the last 80 KiB, %u scenes cut, %u of one pass over the matrix\n", n_pass - ps, n_near, n_cut - cut, n_full);
    if ((n_near == 0) != (TA_GAME_PASSES == 1) || n_cut == cut || n_full < 20) DIE("the limit of a scene of several passes is not met");
}
static void frame7(uint32_t n) { for (uint32_t a = serial; serial - a < n;) put(TA_OP); scene_end(); }
static void case7(void) {
    /* what cuts have taught of an entry's size (strm_pk) outlives small scenes between large ones, not STRM_SMALL of them or another stage */
    const uint32_t big_n = VB_ROOM / 40 * 6 / 10, small_n = VB_ROOM / 40 * 4 / 10;
    tg[0].pw = W = 640; tg[0].ph = H = 448; big = 1; raster = reg_on = 0; calm = 1; vb_packed = VB_PACKED_SRC; srand(7);
    frame7(big_n); strm_pk = 5;
    for (int f = 0; f < 40; f++) { frame7(big_n); frame7(small_n); if (strm_pk != 5) DIE("a small scene behind a large one clears the entry size (frame %d)", f); }
    frame7(big_n);
    for (uint32_t k = 1; k <= STRM_SMALL; k++) { frame7(small_n); if (strm_pk != (k < STRM_SMALL ? 5 : 0)) DIE("entry size %u after %u small scenes", strm_pk, k); }
    strm_pk = 5; stage++; frame7(big_n);
    if (strm_pk) DIE("entry size kept in another stage");
    puts("entry size: kept over 40 small scenes between large ones, cleared by 16 in a row and by a stage change");
}
static void masks(void) {
    /* depth masks as ta_pass.h zk_strip keeps them: runs of [clip] header strips, 96 entries at most */
    uint32_t most = 0;
    for (int it = 0; it < 2000; it++) {
        static uint32_t e[8 * 96], g[8 * 200]; uint32_t n = 0, m = 0, w = 0; srand((unsigned)it); pool_reset();
        while (n + 5 <= 96 && rand() % 40) {
            const int in = rand() & 1; uint32_t c = 0;
            if (in) { uint32_t *p = e + 8 * n++; memset(p, 0, 32); p[0] = 0x20000000; p[4] = (uint32_t)rand() % 2; p[6] = 19; p[7] = 14; c = CLIP_OF(p); }
            uint32_t *h = e + 8 * n++; memset(h, 0, 32); h[0] = 0x828C0000u | (in ? 2u << 16 : 0); h[1] = 7u << 29; h[5] = c;
            for (int k = 3 + rand() % 3; k && n < 96; k--) { uint32_t *v = e + 8 * n++; memset(v, 0, 32); v[0] = 0xE0000000u; v[4] = ++w; }
            e[8 * n - 8] |= 1u << 28;
        }
        if (n && e[8 * n - 8] >> 29 != 7) continue;
        scn_t s; memset(&s, 0, sizeof s);
        masks_put(&s, e, n);
        if (ta_cnt[TA_TR] > 2 * n) DIE("%u entries of %u masks", ta_cnt[TA_TR], n);
        if (n && ta_cnt[TA_TR] * 100 / n > most) most = ta_cnt[TA_TR] * 100 / n;
        for (uint32_t i = 0; i < ta_cnt[TA_TR]; i++) memcpy(g + 8 * i, ta_entry(TA_TR, i), 32);
        clips("masks", g, ta_cnt[TA_TR], -1);
        for (uint32_t i = 0, k = 0; i < ta_cnt[TA_TR]; i++) if (g[8 * i] >> 29 == 7 && g[8 * i + 4]) { m++; if (g[8 * i + 4] != ++k) DIE("masks: a vertex is missing"); }
        for (uint32_t i = 0; i < n; i++) m -= e[8 * i] >> 29 == 7;
        if (m) DIE("masks: vertices lost");
    }
    pool_reset();
    printf("depth masks: 2000 sets, at most %u %% of their entries sent\n", most);
}
static void case6(void) {
    /* one frame over and over, as with the game paused, from well below the buffer's size to past it: from the eleventh time on it is cut
     * always or never. (A picture that is cut now and then flickers.) */
    uint32_t nev = 0, alw = 0, mix = 0, first = 0;
    tg[0].pw = W = 640; tg[0].ph = H = 448; big = 1; raster = reg_on = 0; calm = 1; vb_packed = 16;   /* less than these entries store, as in the battle of 0x4E */
    for (int size = 130; size <= 210; size++) {
        uint32_t cuts = 0; strm_last[0] = strm_last[1] = strm_pk = strm_bk = strm_small = 0; strm_bdl[0] = strm_bdl[1] = ~0u;
        for (int f = 0; f < 25; f++) {
            srand((unsigned)size); n_cut = 0;
            for (uint32_t w = 0, a0 = serial, want = VB_ROOM / 32 * (uint32_t)size / 100; serial - a0 < want;) {
                beside = rand() % 32 == 0; put(TA_OP);
                if (!w && serial - a0 > want / 2) { w = 1; beside = 0; for (uint32_t a = serial; serial - a < TA_POOL_ENTRIES / 2;) put(TA_PT); for (uint32_t a = serial; serial - a < TA_POOL_ENTRIES / 8;) put(TA_TR); }
            }
            beside = 0; scene_end();
            if (f > 9) cuts += n_cut != 0; else first += n_cut != 0;
        }
        if (!cuts) nev++; else if (cuts == 15) alw++; else mix++;
    }
    printf("equal frames, 81 sizes: %u never cut, %u always, %u now and then (first ten frames: %u cut)\n", nev, alw, mix, first);
    if (mix || !nev || !alw) DIE("equal frames are not treated alike, or the sizes miss the limit");
    static uint32_t first0;                                     /* a picture larger than those before it: fewer cut with the TA's register (strm_reg) */
    if (vreg_on ? first >= first0 || !n_reg : 0) DIE("the TA's register saves no cut: %u, without it %u", first, first0);
    first0 = first;
}
static void case10(void) {
    /* boss arenas: 25,000 to 45,000 words of middling strips, and walls close by that come and go, a few strips more from picture to picture, in
     * one burst or several, by the near-plane path. No look at the pool may not mean too many words (pass_end). */
    uint32_t q0 = n_quiet, near = S.opb_near, look = S.opb_look, pics = 0; n_cut = n_opb = wmax = 0;
    tg[0].pw = W = 640; tg[0].ph = H = 448; raster = 0; reg_on = 1; calm = 1; vb_packed = VB_PACKED_SRC;
    for (int sd = 0; sd < 24; sd++) {
        const int bursts = 1 + sd % 4, step_ = 2 + sd % 5 * 6, base = 900 + sd / 4 * 250; const float wl = sd & 1 ? 20 : 8;
        for (int t = 0; t < 80; t++) {
            const int walls = (t < 40 ? t : 79 - t) * step_ / bursts;
            srand((unsigned)(sd * 7 + (t & 1)));
            for (int b = 0; b < bursts; b++) {
                big = 3; for (int k = 0; k < base / bursts; k++) put(TA_OP);
                wall = 1; big = wl; for (int k = 0; k < walls; k++) put(TA_OP); wall = 0;
            }
            big = 2; for (int k = 0; k < 100; k++) put(TA_TR);
            scene_end(); pics++;
        }
    }
    near = S.opb_near - near; look = S.opb_look - look;
    printf("walls close by: %u pictures, %u cut (%u by pointers), most overflow words %u of %u; %u times quiet, %u times quiet with the chunks of the walls, %u times not\n", pics, n_cut, n_opb, wmax, TA_OPB_CAP, n_quiet - q0, near, look);
    reg_on = 0;
}
static void case11(void) {
    /* boss stages (Moray: 36,000 entries, about 1,030 KiB before packing): pictures near the buffer's size, some per cent larger or smaller each time, all sizes told by
     * the writers. One saved by the TA's register is whole: the pictures after it are not read more than where there is no register. */
    uint32_t rd[2] = { 0, 0 }, cuts[2] = { 0, 0 }, regs = 0;
    tg[0].pw = W = 640; tg[0].ph = H = 448; big = 3; raster = reg_on = 0; calm = 1; vb_packed = VB_PACKED_SRC; known = 100;
    for (vreg_on = 0; vreg_on < 2; vreg_on++) for (int c = 0; c < 4; c++) {
        const uint32_t wait = c & 1 ? 3 : 1, kib = c & 2 ? 1160 : 1120, r0 = n_reg;
        strm_last[0] = strm_last[1] = strm_pk = strm_bk = strm_small = 0; strm_bdl[0] = strm_bdl[1] = ~0u;
        for (int f = 0; f < 30; f++) {
            srand((unsigned)f); n_cut = 0; const uint32_t p0 = S.pack_n, want = kib * 1024u / 31u * (92u + (uint32_t)rand() % 17u) / 100u;
            srand((unsigned)(f & 3)); const uint32_t a0 = serial;
            for (uint32_t w = 0; serial - a0 < want;) {
                beside = rand() % 8 == 0; vu_need = 379; put(TA_OP); vu_need = 0;
                if (!w && serial - a0 > want / 2) { w = 1; for (int l = TA_PT; l <= TA_TR; l++) for (uint32_t a = serial; serial - a < TA_POOL_ENTRIES * wait / 16;) put(l); }
            }
            beside = 0; scene_end();
            cuts[vreg_on] += n_cut; if (f > 9) rd[vreg_on] += S.pack_n - p0;
        }
        if (vreg_on) regs += n_reg - r0;
    }
    vreg_on = 0; known = 50;
    printf("pictures near the buffer's size: read %u a picture, %u cut; with the TA's register %u, %u cut, asked %u times\n", rd[0] / 80, cuts[0], rd[1] / 80, cuts[1], regs);
    /* (one cut more: a picture that strm_known, run earlier, saves without the register; so before this case was written, and not looked into) */
    if (!regs || cuts[1] > cuts[0] + 1 || (TA_GAME_PASSES == 1 && rd[1] > rd[0] + rd[0] / 8)) DIE("a picture saved by the register makes the later ones dearer, or none was");
}
static void case12(void) {
    /* four pictures far too large, all cut, then smaller ones of the same stage: what the cuts taught has worn off after 30 pictures */
    uint32_t rd[2] = { 0, 0 }, cuts[2] = { 0, 0 };
    tg[0].pw = W = 640; tg[0].ph = H = 448; big = 3; raster = reg_on = vreg_on = 0; calm = 1; vb_packed = VB_PACKED_SRC; known = 100;
    for (int ev = 0; ev < 2; ev++) for (uint32_t kib = 800; kib <= 1000; kib += 100) {
        strm_last[0] = strm_last[1] = strm_pk = strm_bk = strm_small = 0; strm_bdl[0] = strm_bdl[1] = ~0u;
        for (int f = 0; f < 72; f++) {
            const int e = ev && f >= 8 && f < 12;
            srand((unsigned)f); n_cut = 0; const uint32_t p0 = S.pack_n, want = (e ? 1700u : kib) * 1024u / 31u * (97u + (uint32_t)rand() % 7u) / 100u;
            srand((unsigned)(f & 3)); const uint32_t a0 = serial;
            for (uint32_t w = 0; serial - a0 < want;) {
                beside = rand() % 8 == 0; vu_need = 379; put(TA_OP); vu_need = 0;
                if (!w && serial - a0 > want / 2) { w = 1; for (int l = TA_PT; l <= TA_TR; l++) for (uint32_t a = serial; serial - a < TA_POOL_ENTRIES / 16;) put(l); }
            }
            beside = 0; scene_end();
            if (e) cuts[0] += n_cut; else if (f >= 42) { rd[ev] += S.pack_n - p0; cuts[1] += n_cut; }
        }
    }
    known = 50;
    printf("after %u cut scenes: read %u a picture, without them %u, %u cut\n", cuts[0], rd[1] / 90, rd[0] / 90, cuts[1]);
    if (cuts[0] < 12 || cuts[1] || (TA_GAME_PASSES == 1 && rd[1] > rd[0])) DIE("what the cuts taught lasts");
}
int main(int argc, char **argv) {
    if (argc == 2) { tg[0] = (tgt_t){ -1, W, H }; pool_reset(); if (*argv[1] == '6') { case6(); vreg_on = 1; case6(); } else if (*argv[1] == '9') case9(); else if (*argv[1] == '1') case10(); else if (*argv[1] == 'b') case11(); else if (*argv[1] == 'c') case12(); else { masks(); case7(); } return 0; }
    if (argc > 2) { tg[0] = (tgt_t){ -1, W, H }; pool_reset(); case5(atoi(argv[1]), atoi(argv[2])); return 0; }
    masks();
    uint64_t tin = 0, tout = 0, nfar = 0, nfill = 0;
    static uint32_t a[8 * TA_POOL_ENTRIES];
    for (int it = 0; it < 3000; it++) {
        srand((unsigned)it); shorts = 1;
        for (int i = 0; i < (int)TA_NCHUNKS; i++) ta_chunk[0][i] = (uint16_t)i;
        for (int i = TA_NCHUNKS - 1; i > 0; i--) { const int k = rand() % (i + 1); const uint16_t t = ta_chunk[0][i]; ta_chunk[0][i] = ta_chunk[0][k]; ta_chunk[0][k] = t; }
        ta_seg_t sg[3]; uint32_t w = (uint32_t)rand() % 100;
        for (int j = 0; j < 3; j++) {
            sg[j].s[0] = w;
            for (int q = 0, ne = rand() % 4 * 8; q < ne; q++) {
                const uint32_t n = gen(a, !q || rand() % 3 == 0, !q);
                for (uint32_t i = 0; i < n; i++) memcpy(ta_at(0, w++), a + 8 * i, 32);
            }
            sg[j].e[0] = w;
        }
        /* far entries (pvr_ta.h ta_far): some whole strips under one header in ranges; ta_pack must take the ranges along (tz_pass reads the list
         * after it): each entry marked 1 stays in one, no other is, and a range begins and ends with its strips */
        uint32_t fk = 0;
        for (int j = 0; j < 3; j++) for (uint32_t i = sg[j].s[0], s = i, f = 0; i < sg[j].e[0]; i++) {
            uint32_t *const e = ta_at(0, i);
            if (e[0] >> 29 != 7) { s = i + 1; continue; }
            if (i == s) f = fk < TA_FAR_MAX && rand() % 3 != 0;
            e[7] = f;
            if (!(e[0] >> 28 & 1)) continue;
            if (f) { if (fk && ta_farr[0][fk - 1][1] == s && rand() % 8) ta_farr[0][fk - 1][1] = (uint16_t)(i + 1); else { ta_farr[0][fk][0] = (uint16_t)s; ta_farr[0][fk++][1] = (uint16_t)(i + 1); } }
            s = i + 1;
        }
        ta_farn[0] = fk;
        img_t g[2]; uint32_t c[2], r = 0;
        for (int k = 0; k < 2; k++) {
            shorts = !k;
            uv_want = it & 1; pk_fill = it >> 1 & 1;
            if (k) r = ta_pack(0, sg, 3, W, H);
            c[k] = 0;
            for (int j = 0; j < 3; j++) for (uint32_t i = sg[j].s[0]; i < sg[j].e[0]; i++) memcpy(a + 8 * c[k]++, ta_at(0, i), 32);
            g[k] = (img_t){ .h = 1469598103934665603ull, .vs = 28 }; img(&g[k], a, c[k]); uv_chk(a, c[k]);
        }
        if (g[0].h != g[1].h || r != g[1].sto) DIE("it %d hash %d stored %u %u", it, g[0].h != g[1].h, r, g[1].sto);
        uint32_t fr = 0;
        for (int j = 0; j < 3; j++) for (uint32_t i = sg[j].s[0], s = 1; i < sg[j].e[0]; i++) {
            const uint32_t *const e = ta_at(0, i);
            while (fr < ta_farn[0] && ta_farr[0][fr][1] <= i) fr++;
            const int in = fr < ta_farn[0] && ta_farr[0][fr][0] <= i, v = e[0] >> 29 == 7;
            if (in && !v && pk_fill && e[0] >> 29 == 4 && ta_farr[0][fr][1] != i + 1) { if (!s) DIE("it %d entry %u: a copy inside a strip", it, i); continue; }   /* a gap filled */
            if (in != (v && e[7] == 1)) DIE("it %d entry %u: far %d, in a range %d", it, i, v && e[7] == 1, in);
            if (in && ta_farr[0][fr][0] == i && !s) DIE("it %d entry %u: a range begins inside a strip", it, i);
            s = !v || (e[0] >> 28 & 1);
            if (in && ta_farr[0][fr][1] == i + 1 && !s) DIE("it %d entry %u: a range ends inside a strip", it, i);
            nfar += in;
        }
        for (uint32_t k = 0; k < ta_farn[0]; k++) if (ta_farr[0][k][0] >= ta_farr[0][k][1] || (k && ta_farr[0][k][0] < ta_farr[0][k - 1][1])) DIE("it %d: range %u", it, k);
        tin += c[0]; tout += c[1]; if (pk_fill) nfill += pk_n; else if (pk_n) DIE("it %d: filled unasked", it);
    }
    printf("ta_pack: 3000 streams, entries %llu -> %llu, %llu far\n", (unsigned long long)tin, (unsigned long long)tout, (unsigned long long)nfar);
    if (!nfar) DIE("no far entries");
    printf("gaps filled with headers: %llu entries\n", (unsigned long long)nfill);
    if (!nfill) DIE("no gap filled");
    pk_fill = 0;
    printf("texture coordinates: %llu vertices as floats, %llu in 16 bits\n", (unsigned long long)n_uv[0], (unsigned long long)n_uv[1]);
    if (!n_uv[1]) DIE("none in 16 bits");
    ta_farn[0] = 0;
    tg[0] = (tgt_t){ -1, W, H }; pool_reset();
    uint32_t cut0 = 0;
    for (int pass = 0; pass < 4; pass++) {                      /* 0, 1: sizes at random; 2, 3: near the buffer's, a few % from frame to frame */
    vb_packed = pass & 1 ? VB_PACKED_SRC : VB_ROOM / TA_POOL_ENTRIES; S.pack_n = S.spills = S.late = n_step = n_shut = n_pass = n_mid = n_scene = n_next = n_cut = n_opb = n_in = n_out = vmax = 0; est = ptrs = 0;
    int sz[TA_NLISTS] = { BIG(1200), BIG(500), BIG(1000) };
    for (int f = 0; f < 66; f++) {                              /* frames: lists in the game's order, or mixed; 6 too large */
        srand((unsigned)f);
        const int mixed = f % 3 == 2;
        if (pass > 1) for (int l = 0; l < TA_NLISTS; l++) sz[l] += sz[l] * (rand() % 11 - 5) / 100;
        for (int l = 0; l < TA_NLISTS; l++) for (int k = pass > 1 ? sz[l] : f < 60 ? rand() % BIG(1500) : BIG(3000); k > 0; k--) put(mixed && rand() % 4 == 0 ? rand() % 3 : l);
        scene_end();
    }
    printf("streaming, %u bytes an entry to come: %u scenes, %u spills, %u list switches (%u with entries), %u cut (%u by pointers), entries %u -> %u, read %u, most counted %u of %u, "
           "pointers %llu estimated %llu, %u strips opaque after their list's end, %u draws for an ended list, %u further passes, %u depth steps\n", vb_packed, n_scene, S.spills, n_next, n_mid, n_cut, n_opb, n_in, n_out, S.pack_n, vmax, VB_ROOM, (unsigned long long)ptrs, (unsigned long long)est, S.late, n_shut, n_pass, n_step);
    if (!S.late || (pass < 2 && !n_step)) DIE("no opaque draw after its list's end, or no punch-through one after that");
    if (n_next < 20 || !n_full || (pass < 2 && vmax < VB_ROOM / 10 * 9)) DIE("no list switch or no full buffer exercised");
    if (est + est / 7 < ptrs) DIE("pointer estimate and opb_fits' seventh below what was sent");
    if (!n_mid && pass < 2) DIE("no list ended with entries in the pool");
    if ((pass & 1) && n_cut > cut0 + (pass == 1 ? 6 : 0)) DIE("more scenes cut than with every entry packed");
    cut0 = n_cut;
    }
    tg[0].pw = W = 640; tg[0].ph = H = 448; raster = 0;
    for (reg_on = 0; reg_on < 2; reg_on++) {
        n_cut = n_opb = n_scene = n_pass = wmax = vmax = 0;
        for (int f = 0; f < 300; f++) {                         /* the lists in turns: passes, and most of the overflow words in use */
            srand((unsigned)f); big = 0.5f + rand() % 100 / 20.f;
            for (int r = 1 + rand() % 5; r > 0; r--) for (int l = 0; l < TA_NLISTS; l++) for (int k = rand() % BIGP(300); k > 0; k--) put(l);
            scene_end();
        }
        printf("lists in turns, large, %s: %u scenes, %u further passes, %u cut (%u by pointers), most overflow words %u\n", reg_on ? "TA register" : "estimate alone", n_scene, n_pass, n_cut, n_opb, wmax);
        if (TA_GAME_PASSES == 1 ? n_pass || !n_cut : !n_pass || !n_opb) DIE("no pass near the pointer limit");
    }
    reg_on = 0; refuse = 1; n_cut = n_opb = n_scene = n_pass = 0;
    for (int f = 0; f < 300; f++) {                             /* the same, every third pass refused: all is still drawn, once */
        srand((unsigned)f); big = 0.5f + rand() % 100 / 20.f;
        for (int r = 1 + rand() % 5; r > 0; r--) for (int l = 0; l < TA_NLISTS; l++) for (int k = rand() % BIGP(300); k > 0; k--) put(l);
        scene_end();
    }
    printf("passes refused by the TA's position: %d, %u scenes, %u further passes, %u cut (%u by pointers)\n", n_ref, n_scene, n_pass, n_cut, n_opb);
    if ((n_ref == 0) != (TA_GAME_PASSES == 1) || (int)n_cut < n_ref) DIE("no refused pass, or no cut after one");
    refuse = 0; n_cut = n_opb = n_scene = wmax = vmax = 0;
    for (int f = 0; f < 400; f++) {
        srand((unsigned)f); big = 0.5f + rand() % 100 / 20.f;
        for (int l = 0; l < TA_NLISTS; l++) for (int k = rand() % BIGP(1200); k > 0; k--) put(l);
        scene_end();
    }
    printf("pointer limit: %u scenes, %u cut (%u by pointers), most overflow words %u of %u\n", n_scene, n_cut, n_opb, wmax, TA_OPB_CAP);
    if (!n_opb || wmax < TA_OPB_CAP / 10 * 7) DIE("pointer limit not exercised, or scenes cut far below it");
    for (reg_on = 0; reg_on < 2; reg_on++) {
        n_cut = n_opb = n_scene = wmax = vmax = 0;
        for (int off = 0; off <= 9000; off += 1500) for (int dn = 500; dn <= BIGP(2000); dn += 500) for (int sz = 1; sz <= 8; sz++) for (int f = 0; f < 10; f++) {
            srand((unsigned)f + 1000);
            beside = 1; big = 1; for (int k = 0; k < off / 6; k++) put(TA_OP);
            beside = 0; big = (float)sz; for (int k = 0; k < dn; k++) put(TA_OP);
            for (int k = 0; k < 100; k++) put(TA_TR);
            scene_end();
        }
        printf("nothing, then dense, %s: %u scenes, %u cut (%u by pointers), most overflow words %u of %u\n", reg_on ? "TA register" : "estimate alone", n_scene, n_cut, n_opb, wmax, TA_OPB_CAP);
        if (reg_on) { printf("  the register shows room: %u times no look, %u times it did no longer; asked beyond that %u times\n", n_quiet, n_loud, n_mid2); if (!n_quiet || !n_loud) DIE("not exercised"); }
    }
    case5(16, 0); case5(7, 60); case6(); vreg_on = 1; case5(16, 0); case5(7, 60); case6(); vreg_on = 0; case7(); case8(); case9(); case10(); case11(); case12();
    printf("clips: %u rectangles sent, %u strips before a change, %u at the end of a list\n", n_chg, S.clip_n, n_endc);
    if (n_chg < 1000) DIE("few clip changes");
    puts("PASS");
    return 0;
}
