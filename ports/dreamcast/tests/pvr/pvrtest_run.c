/* An ordinary strip run's own calls (gs_pvr_vu_run / run_open / the short close, src/platform/dc_strip_s.h) against the calls they stand for, both with the real backend:
 * corpora of tests/vu1 drawn by the strips (dc_strip.c, dc_skin.c) into the TA lists, in random states: blending, alpha tests (opaque with a lowest alpha, punch-through with
 * its table), decal, fixed alpha, fog off, user clip, two targets (new scenes), culling (corpora with and without), cameras moved, at the near plane and orthographic, GIF
 * strips between them (one goes on with the vertices before it), pools that run full (the lists stream, further passes, flushes).
 * One line a mesh: the entries and what the parser and the scene keep; one a list sent.  Two builds must print the same ones: tests/pvr/run_eq.sh (BASE: the sources before).
 * This file holds gs_pvr.c, for its statics. */
#ifdef RUN_BREAK        /* tests/pvr/run_break.sh: RUN_BREAK parts broken one after the other, 12 frames each, then 4 as they are */
static int brk;
#define READS (brk == 10 ? 3 : 0)
#define RUN_FRAMES (16 * RUN_BREAK)
#endif
#ifdef RUN_VFOG          /* the fog always in the vertices: which mesh opens a scene or a batch makes no difference then */
#include "ta_fog.h"
#undef TA_FOG_OK
#define TA_FOG_OK(a, b) 0
#endif
#ifdef RUN_FLIPS
static unsigned run_flips;
#endif
#ifdef RUN_VFOG          /* the fog always in the vertices: which mesh opens a scene or a batch makes no difference then */
#include "ta_fog.h"
#undef TA_FOG_OK
#define TA_FOG_OK(a, b) 0
#endif
#include <malloc.h>
#include "gs_pvr.c"
#include "vmc.h"
#include "dc_vu1.h"
#include "dc_sd.h"
#include "dc_strip.h"
/* src/platform/dc_quad.c is not linked: the recorded packets hold no quads (one would end the run here) */
__attribute__((weak)) void dc_quads_one(const uint32_t *w, uint32_t i, uint32_t *o) { (void)w; (void)i; (void)o; printf("PVRRUN: a quads packet\n"); abort(); }
KOS_INIT_FLAGS(INIT_DEFAULT);
const dc_vu1_prog_t dc_vu0_progs[1];
const unsigned dc_vu0_nprogs = 0;
float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i;
uint32_t dc_vu0_vi[32];
extern uint8_t run_c0[], run_c1[], run_c2[], run_c3[], run_c4[];          /* the corpora, one after the other: run_c4 the end */
void dc_vu1_ta_close(void);

static uint64_t gp[2 * 256] __attribute__((aligned(32)));
static uint32_t pq, adt;                                                     /* adt: 1 + place of the A+D tag that is still open */
void dc_gif_stream(const uint64_t *p, uint32_t qwc) { dc_gs_gif_stream(p, qwc); }
static void qw(uint64_t lo, uint64_t hi) { adt = 0; gp[2 * pq] = lo; gp[2 * pq + 1] = hi; pq++; }
static void flush(void) { if (pq) dc_gs_gif_stream(gp, pq); pq = adt = 0; }
/* registers in a row: one tag, as the game's materials (behind a second tag the parser runs the kept meshes) */
static void ad1(uint32_t reg, uint64_t v) { uint32_t t = adt; if (t) gp[2 * (t - 1)]++; else { qw(1 | (1ull << 60), 0xE); t = pq; } qw(v, reg); adt = t; }
static uint32_t rr, rs2;
static uint32_t rn(uint32_t n) { rr ^= rr << 13; rr ^= rr >> 17; rr ^= rr << 5; return rr % n; }
#ifndef READS
#define READS 0
#endif
#define N_(p) ((p)[0] >> 29 == 4 ? 4 : 8)   /* (a header's words 4 to 7 are not the PVR's: an address of the program's) */
#define FNV(h, x) (((h) ^ (uint32_t)(x)) * 16777619u)
/* entry p under a header with first word hd, the words the TA does not read as 0 (cut vertices leave there what was on the stack): no texture 4, 5 and 7; 16-bit UV 5; no offset colour 7 */
static const uint32_t *read_(const uint32_t hd, const uint32_t *p) {
    static uint32_t q[8];
    if (p[0] >> 29 != 7) return p;
    memcpy(q, p, 32);
    if (!(hd & 8)) q[4] = q[5] = q[7] = 0;
    if (hd & 1) q[5] = 0;
    if (!(hd & 4)) q[7] = 0;
    return q;
}

/* ---- what is drawn */
static uint32_t nsent, hsent, fsent, anew;                  /* lists sent, their hash, sent before this frame; whole scenes were: the lists begin again */
/* a header like the one before it in its list: the old calls write one after a run with a culling of its own that drew nothing.  Not counted (last: twice) */
static int again(uint32_t *o, const uint32_t *p) {
    if (p[0] >> 29 != 4) return 0;
    const int e = !memcmp(o, p, 16); memcpy(o, p, 16); return e;
}
/* what a frame shows, wherever its lists and scenes were cut: a list's vertices in the order sent, each with the header and the clip it lies under (a header twice, one that draws
 * nothing and ta_none's strips do not count), fr_[l]; g: the same but for where the fog comes from (vertices or table: which one hangs on the first mesh of a scene and on an open batch); and all of them without order, list and depth, fall */
static struct { uint32_t n, h, hd[4], cl[4], g; } fr_[TA_NLISTS]; static uint32_t fall, fn_; static int curf;
#ifdef RUN_SEEN          /* triangles that could be seen: inside the picture and the clip, in front, not turned away, an area above 0.01 (and 0.5): how many, and their sum in any order; what the others are */
static struct { uint32_t n, s, n5, s5, out, back, turn, area, px, mask; } see;
/* gs_pvr.c px_cell's rule: a triangle whose box holds no pixel centre's column or row draws nothing; ta_pack takes such ones off a strip's ends, which ones hangs on where chunks end */
static int cell_(float v, int hi) { int a = v < 0 ? 0 : v > hi ? hi << 16 : (int)(v * 65536.0f + 32768.0f); if (a < 1) a = 1; if (a > hi << 16) a = hi << 16; return ((a - 1) >> 16) + (a >> 16); }
#define SAME_(m, hi) (cell_(q[l][0].m, hi) == cell_(q[l][1].m, hi) && cell_(q[l][1].m, hi) == cell_(q[l][2].m, hi))
/* (u v rounded to their 16-bit form, as ta_pack does it: which scenes it does that in hangs on how full the pool and the PVR's vertex memory were) */
static void seen_tri(int l, const uint32_t *p) {
    uint32_t uv_[8]; memcpy(uv_, p, 32);
    if (fr_[l].hd[0] & 8) { const uint32_t s = fr_[l].hd[0] & 1; uv_[4] = s ? p[4] & 0xFFFF0000u : (p[4] + 0x8000u) & 0xFFFF0000u; uv_[5] = s ? p[4] << 16 : (p[5] + 0x8000u) & 0xFFFF0000u; }
    p = uv_;
    static struct { float x, y, z; uint32_t h; } q[TA_NLISTS][3]; static uint32_t c[TA_NLISTS];
    uint32_t h = 2166136261u; for (int j = 1; j < 8; j++) h = FNV(h, p[j]);
    q[l][0] = q[l][1]; q[l][1] = q[l][2]; q[l][2].x = *(const float *)(p + 1); q[l][2].y = *(const float *)(p + 2); q[l][2].z = *(const float *)(p + 3); q[l][2].h = h;
    const uint32_t i = c[l]++; if (p[0] >> 28 & 1) c[l] = 0;
    if (i < 2) return;
    float x0 = 0, y0 = 0, x1 = 640, y1 = 480; const uint32_t *const cl = fr_[l].cl;
    if ((fr_[l].hd[0] >> 16 & 3) == 2) { x0 = 32.0f * cl[0]; y0 = 32.0f * cl[1]; x1 = 32.0f * cl[2] + 32; y1 = 32.0f * cl[3] + 32; }
    int lx = 1, gx = 1, ly = 1, gy = 1, b = 1;
    for (int j = 0; j < 3; j++) { lx &= q[l][j].x < x0; gx &= q[l][j].x > x1; ly &= q[l][j].y < y0; gy &= q[l][j].y > y1; b &= !(q[l][j].z > 0); }
    if (b) { see.back++; return; }
    if (lx | gx | ly | gy) { see.out++; return; }
    float a = (q[l][1].x - q[l][0].x) * (q[l][2].y - q[l][0].y) - (q[l][2].x - q[l][0].x) * (q[l][1].y - q[l][0].y); if (i & 1) a = -a;
    const uint32_t cu = fr_[l].hd[1] >> 27 & 3;
#ifdef RUN_FLAT
    if (!cu) return;                                           /* (no culling: the flat rings) */
#endif
    if ((cu == 2 && a < 0) || (cu == 3 && a > 0)) { see.turn++; return; }
    if (!(a > 0.01f || a < -0.01f)) { see.area++; return; }
    if (SAME_(x, 640) || SAME_(y, 480)) { see.px++; return; }
    /* ta_zkeep's depth masks: no texture, alpha blending, every colour word 0: no pixel changes its colour.  They are drawn once more after each cut of a scene, so how many there are hangs on where the pool ran full */
    if (l == TA_TR && !(fr_[l].hd[0] & 8) && !fr_[l].hd[3] && fr_[l].hd[2] >> 26 == (PVR_BLEND_SRCALPHA << 3 | PVR_BLEND_INVSRCALPHA) && !(p[6] | p[7])) { see.mask++; return; }
    h = FNV(FNV(FNV(q[l][0].h, q[l][1].h), q[l][2].h), fr_[l].hd[1] ^ fr_[l].hd[2]); h ^= h >> 15;
    see.n++; see.s += h; if (a > 0.5f || a < -0.5f) { see.n5++; see.s5 += h; }
}
#endif
static void shown(int l, const uint32_t *p) {
    const uint32_t c = p[0] >> 29;
    if (c == 4) { memcpy(fr_[l].hd, p, 16); return; }
    if (c == 1) { memcpy(fr_[l].cl, p + 4, 16); return; }
    if (fr_[l].hd[1] >> 29 == 0) return;                       /* (PVR_DEPTHCMP_NEVER) */
    p = read_(fr_[l].hd[0], p);
    const int in = (fr_[l].hd[0] >> 16 & 3) != 0; uint32_t h = 2166136261u, a = h;
    for (int j = 0; j < 4; j++) { h = FNV(h, fr_[l].hd[j]); a = FNV(a, j ? fr_[l].hd[j] : fr_[l].hd[0] & ~(7u << 24)); if (in) { h = FNV(h, fr_[l].cl[j]); a = FNV(a, fr_[l].cl[j]); } }
    for (int j = 0; j < 8; j++) { h = FNV(h, p[j]); if (j && j != 3) a = FNV(a, p[j]); }
#ifdef RUN_SHOWN         /* a frame: its headers and clips with the vertex they start at, and a sum of every 8 vertices (their command words apart) */
    if (curf == RUN_SHOWN) {
        static struct { uint32_t hd[4], cl[4], a, b; } o[TA_NLISTS]; const uint32_t n = fr_[l].n, x = in ? ~0u : 0;
        if (memcmp(o[l].hd, fr_[l].hd, 16) || (in && memcmp(o[l].cl, fr_[l].cl, 16))) { memcpy(o[l].hd, fr_[l].hd, 32);
            printf("RV %d %lu hd %08lx %08lx %08lx %08lx cl %lx,%lx,%lx,%lx\n", l, (unsigned long)n, (unsigned long)fr_[l].hd[0], (unsigned long)fr_[l].hd[1], (unsigned long)fr_[l].hd[2], (unsigned long)fr_[l].hd[3],
                (unsigned long)(fr_[l].cl[0] & x), (unsigned long)(fr_[l].cl[1] & x), (unsigned long)(fr_[l].cl[2] & x), (unsigned long)(fr_[l].cl[3] & x)); }
        for (int j = 0; j < 8; j++) o[l].b = FNV(o[l].b, p[j] * (uint32_t)(j != 0));
        o[l].a = FNV(o[l].a, p[0]);
        if ((n & 7) == 7) { printf("RV %d %lu %08lx %08lx\n", l, (unsigned long)n, (unsigned long)o[l].a, (unsigned long)o[l].b); o[l].a = o[l].b = 0; }
    }
#endif
    uint32_t g = FNV(FNV(FNV(2166136261u, fr_[l].hd[0] & ~4u), fr_[l].hd[1]), FNV(fr_[l].hd[2] & ~0xC00000u, fr_[l].hd[3]));
    for (int j = 0; j < 7; j++) g = FNV(g, j < 4 && in ? FNV(p[j], fr_[l].cl[j]) : p[j]);
    fr_[l].g = FNV(fr_[l].g, g);
#ifdef RUN_SEEN
    seen_tri(l, p);
#endif
    fr_[l].h = FNV(fr_[l].h, h); fr_[l].n++; fall += a ^ a >> 15; fn_++;
}
static void sent(const char *w, int l, const ta_seg_t *s, int n) {
    static uint32_t lh[TA_NLISTS];                              /* (a streamed list goes in pieces) */
    uint32_t h = 2166136261u, c = 0, o[4] = { 0 };
    for (int i = 0; i < n; i++) for (uint32_t e = s[i].s[l]; e < s[i].e[l]; e++) { const uint32_t *p = ta_entry(l, e); shown(l, p); if (p[0] >> 29 == 4) lh[l] = p[0]; if (again(o, p)) continue; c++; p = read_(lh[l], p); for (int j = 0; j < N_(p); j++) h = FNV(h, p[j]); }
    nsent++; hsent = FNV(FNV(hsent, h), c);
    if (c) printf("RS %s %d %lu %08lx\n", w, l, (unsigned long)c, (unsigned long)h);
}
__typeof__(ta_scene) __real_ta_scene, __wrap_ta_scene; __typeof__(ta_send_list) __real_ta_send_list, __wrap_ta_send_list;
void __wrap_ta_scene(pvr_ptr_t r, uint32_t w, uint32_t h, uint32_t st, ta_seg_t *s, int n) { for (int l = 0; l < TA_NLISTS; l++) sent("scene", l, s, n); anew = 1; __real_ta_scene(r, w, h, st, s, n); }
uint32_t __wrap_ta_send_list(int l, const ta_seg_t *s, int n, int o) { sent("list", l, s, n); return __real_ta_send_list(l, s, n, o); }

/* ---- every second frame: some of the runs go back to the calls they stand for */
static uint32_t mix, took, left_, copen, ccull, cclip, ctab, cavm, cgone, corth, cflat, cread, cend, clate, cstep;
#ifdef DC_STRIP_S_H
int __real_gs_pvr_vu_run(uint32_t prim, dc_strip_s_t *s, int need); void __real_gs_pvr_vu_run_open(dc_vu1_ta_t *k, dc_strip_s_t *s);
static int rmin = 1 << 28;
int __wrap_gs_pvr_vu_run(uint32_t prim, dc_strip_s_t *s, int need) {
#ifdef RUN_RUNS
    if (curf >= 52) { if (mix && (gs.c[0].tex1 & 0x40)) return 0; } else             /* (runs of meshes: any mesh of a run, by a register of its own) */
#endif
    if (mix && rs2 >> 30 == 0) return 0;                                             /* (rs2: one draw a mesh, so that two builds that ask another number of times choose the same) */
    const int r = __real_gs_pvr_vu_run(prim, s, need); if (r) { took++; if (r < rmin) rmin = r; } else { left_++; } return r;
}
void __wrap_gs_pvr_vu_run_open(dc_vu1_ta_t *k, dc_strip_s_t *s) {
    __real_gs_pvr_vu_run_open(k, s);
    copen++; ccull += s->r->cull != PVR_CULLING_SMALL; cclip += cur.clip_en; ctab += s->at != NULL; cavm += s->av != 0; cgone += strm >= 0; corth += s->r->orth; cflat += !cur.textured; cread += cur.reads != 0; cend += strm_done != 0; clate += cur.late != 0; cstep += rs_z != 1.0f;
}
#endif

/* the kept meshes (dc_strip_s.h dc_tp_t), by the length of their queue */
#ifdef DC_TP_MAX
static uint32_t nkept, klen[DC_TP_MAX + 1], krun;
void __real_dc_strip_go(const dc_tp_t *q);
void __wrap_dc_strip_go(const dc_tp_t *q) { if (q == tpq) { klen[krun]++; krun = 0; } krun++; nkept++; __real_dc_strip_go(q); }
#endif
/* ---- a white texture: with alpha 0x80 (its state's alpha test cannot fail), another with none known (punch-through) */
static void textures(void) {
    static struct { pvtx_hdr_t h; pvtx_rec_t r[2]; uint16_t t[2][256] __attribute__((aligned(32))); } pack __attribute__((aligned(32)));
    static uint64_t px[128];
    const uint32_t at = (uint32_t)((uintptr_t)pack.t - (uintptr_t)&pack);
    pack.h = (pvtx_hdr_t){ PVTX_MAGIC, PVTX_VERSION, 2, sizeof(pvtx_hdr_t), at, sizeof pack.t, 2, 0 };
    memset(pack.t, 255, sizeof pack.t);
    uint64_t key[2];
    for (int i = 0; i < 2; i++) { memset(px, i ? 0x11 : 0xFF, sizeof px); key[i] = pvr_hash(px, sizeof px); }
    const int sw = key[0] > key[1];                                                    /* (sorted by the key) */
    for (int i = 0; i < 2; i++) pack.r[i ^ sw] = (pvtx_rec_t){ .hhi = (uint32_t)(key[i] >> 32), .hlo = (uint32_t)key[i], .off = i * (uint32_t)sizeof pack.t[0], .usize = sizeof px, .twth = 4 | 4 << 4,
        .kind = PVTX_TEX, .flags = (uint8_t)((i ? 0 : 2) << PVTX_FL_AMIN_SHIFT), .fmt = PVR_TXRFMT_RGB565, .size = sizeof pack.t[0] };
    if (gs_pvr_attach_pack(&pack, sizeof pack)) printf("PVRRUN: pack rejected\n");
    for (int i = 0; i < 2; i++) {
        ad1(0x50, ((0x3800ull + 64u * (uint32_t)i) << 32) | (1ull << 48)); ad1(0x51, 0); ad1(0x52, 16 | (16ull << 32)); ad1(0x53, 0);
        qw(64 | (1ull << 15) | (2ull << 58), 0); for (int j = 0; j < 64; j++) qw(i ? 0x1111111111111111ull : ~0ull, i ? 0x1111111111111111ull : ~0ull);
        flush();
    }
}
/* a register of context 1 and its pair of context 2 (a second layer's: PRMODE.CTXT) */
static void ad2(uint32_t reg, uint64_t v) { ad1(reg, v); ad1(reg + 1, v); }
static void target(uint32_t t) {
    ad2(0x4C, (t ? 140u : 0u) | (10ull << 16)); ad2(0x4E, 280 | (1ull << 24)); ad2(0x18, (1728 * 16) | ((uint64_t)(1824 * 16) << 32)); ad2(0x40, (639ull << 16) | (447ull << 48));
}
static uint32_t cfix;                                                                /* PRMODE bits the frame changes */
#define ad3(r, v) do { const uint64_t v_ = (v); if (both == 2) ad2(r, v_); else ad1((r) + x2, v_); } while (0)
static void state(void) {
    const uint32_t both = rn(3), x2 = both == 1;                 /* of one context or of both */
    switch (rn(8)) {
    case 0: { static const uint64_t A[4] = { 0x44, 0x48, 0x64 | 0x60ull << 32, 0x68 | 0x20ull << 32 }; ad3(0x42, A[rn(4)]); } break;
    case 1: { static const uint8_t R[5] = { 0, 1, 64, 128, 200 }; const uint32_t zt = 1 + rn(3), a = rn(3);       /* off, GEQUAL (its reference), GREATER */
              ad3(0x47, (a ? 1u | (4u + a) << 1 | (uint32_t)R[rn(5)] << 4 : 0u) | 1ull << 16 | (uint64_t)zt << 17); } break;
    case 2: if (rn(5 - READS) == 0) { ad3(0x06, (rn(3) ? 4480ull : 0ull) | (10ull << 14) | (10ull << 26) | (9ull << 30) | (uint64_t)rn(2) << 34); break; }   /* the other target's picture, or its own */
            ad3(0x06, (0x3800ull + 64u * rn(2)) | (1ull << 14) | (4ull << 26) | (4ull << 30) | (uint64_t)(rn(4) != 0) << 34 | (uint64_t)(rn(4) == 0) << 35); break;
    case 3: { const uint32_t x = 32 * rn(10), y = 32 * rn(7), f = rn(2); ad3(0x40, f ? (639ull << 16) | (447ull << 48) : x | (uint64_t)(x + 200) << 16 | (uint64_t)y << 32 | (uint64_t)(y + 150) << 48); } break;
    case 4: ad3(0x4E, 280 | (1ull << 24) | (uint64_t)(rn(3) == 0) << 32); break;
    case 5: cfix = rn(4) << 5 | (uint32_t)(rn(4) == 0) << 4 | (uint32_t)(rn(3) == 0) << 9; break;                   /* FGE, ABE; TME; CTXT */
    default: break;
    }
}
/* One projection for all that a frame draws, as a scene of the game has: z = 16777215 ZN / w (its near plane at ZN), the strips above and every mesh (one_z). The corpora give each model a
 * camera of its own, with near planes from 0.013 to 84. Then depths lie on many lines, and whether vu_zmerge refuses a batch hangs on how batches are grouped, not on what is drawn.
 * RUN_MIX: so it was until 2026-12-28 */
#define ZN 0.013f
#ifdef RUN_MIX
#define Z_AT(q) ((uint32_t)(16777215.0f * (1.0f - (q))))
#else
#define Z_AT(q) ((uint32_t)(16777215.0f * ZN * (q)))
#endif
/* a GIF strip (STQ, RGBAQ, XYZF2); with go the one before goes on: no PRIM write */
static void strip(uint32_t n, int go) {
    qw(n | 1ull << 15 | (go ? 0ull : 1ull << 46 | 0x5Cull << 47) | 3ull << 60, 0x412);
    for (uint32_t i = 0; i < n; i++) {
        union { float f; uint32_t u; } q = { 0.01f + 0.001f * (float)rn(100) };
        qw((uint64_t)q.u << 32 | q.u, q.u); qw(rn(256) | (uint64_t)rn(256) << 32, rn(256) | (uint64_t)rn(256) << 32);
        qw((1728 * 16 + rn(640 * 16)) | (uint64_t)(1824 * 16 + rn(448 * 16)) << 32, (uint64_t)Z_AT(q.f) << 4 | (uint64_t)rn(256) << 36);
    }
    flush();
}
/* the camera and the PRMODE of a mesh, for one kick */
static uint32_t keep[18];
static uint32_t *cs, mw, pw_;
static void one_z(float *const m) {
#ifndef RUN_MIX
    if ((m[3] != 0.0f) | (m[7] != 0.0f) | (m[11] != 0.0f)) { m[2] = m[6] = m[10] = 0.0f; m[14] = ZN; }      /* (w constant: its depth is its Z) */
#endif
}
static void camera(vmc_t *v, uint32_t i, uint32_t how) {
    uint32_t n; cs = vmc_stream(v, v->m[i].s_const, &n); mw = v->m[i].mvp_word; pw_ = v->m[i].prmode_word;
    memcpy(keep, cs + mw, 64); keep[16] = cs[pw_]; keep[17] = cs[mw - 6]; cs[pw_] ^= cfix;
    float *const m = (float *)(void *)(cs + mw); const float w = m[15];
    if (how == 1) m[12] += w * (0.25f * (float)rn(9) - 1.0f);                          /* to the side */
    else if (how == 2) m[15] -= w * 0.1f * (float)rn(11);                              /* nearer, to the near plane and through it */
    else if (how == 3 && w > 0.0f) { for (int c = 0; c < 4; c++) { for (int r = 0; r < 3; r++) m[4 * c + r] /= w; m[4 * c + 3] = c == 3 ? 1.0f : 0.0f; } m[-6] = 0.999f; }   /* (qword 506 w: the near limit, below the 1) */
    else if (how == 4) m[15] += w * (float)(1 + rn(30));                               /* far: small strips */
    one_z(m);
}
#include "dc_nnmesh.h"
#ifdef RUN_REC
static uint32_t nrec, nrec2, nold, nlit, nlitd, nlits;      /* nlit: lit ones behind an init call (new constants); nlitd: of these drawn, nlits: in the same program as the mesh before */
static uint32_t nxtra;                                      /* extra ones of vmc_light.py taken */
static uint32_t ncall;
static int rec(const uint32_t *w, uint32_t n, int anew_) {
    static uint32_t lastp; const uint32_t c0 = ta_cnt[0] + ta_cnt[1] + ta_cnt[2];
    static unsigned vc[0x80], ub, mb; uint32_t cl = 4, wl = 4;
    if (!dc_nnmesh_is(w, n) || (dirty & ~(D_TEX | D_LOOK | D_ZB))) return 0;      /* the walk's mark: the target is the same */
#ifdef RUN_CALL          /* the program start and the mesh as one, as the walk does it at a mark (GP_CALL_NEXTM).  RUN_CALL for the new tree alone: against a build with the start and dc_nnmesh_next */
    if (anew_ == 2) { if (!dc_nnmesh_call(w, n, vc, &ub, &mb, &cl, &wl, 4)) return 0; ncall++; }
    else
#endif
    if (!dc_nnmesh_next(w, n, vc, &ub, &mb, &cl, &wl)) { nold++; return 0; }
    nrec++;
    const uint32_t same = lastp == dc_vu1_cur_prog; lastp = dc_vu1_cur_prog;
    if (anew_ && (((const dc_nm1_t *)w)->fmt & DC_NM1_LIT)) { nlit++; nlits += same; nlitd += dc_vu1_ta_sopen || ta_cnt[0] + ta_cnt[1] + ta_cnt[2] != c0; }
    return 1;
}
#endif
#ifdef RUN_DUMP          /* that frame's meshes one by one */
#define KT(w, i) do { if (curf == RUN_DUMP / 1000) printf("RT %s %lu vn %d so %d last %08lx tri %lu dirty %lx open %lu fgen %lu kept %lu list %d avmin %lu cnt %lu %lu %lu tpc %lu tops %lx rs2 %lx\n", w, (unsigned long)(i), vn, strip_open, (unsigned long)strip_last[0], (unsigned long)frame_prims, (unsigned long)dirty, (unsigned long)dc_vu1_ta_sopen, \
    (unsigned long)gs_pvr_vu_fgen, (unsigned long)dc_tp_n, (int)cur.list, (unsigned long)cur.avmin, (unsigned long)ta_cnt[0], (unsigned long)ta_cnt[1], (unsigned long)ta_cnt[2], (unsigned long)dc_vu1.tpc, (unsigned long)dc_vu1.tops, (unsigned long)rs2 >> 30); } while (0)
#else
#define KT(w, i) ((void)0)
#endif
/* a mesh as the chain walker has it: its init call through dc_vu1_packet (noted, not run: only then dc_strip_plain is asked) */
static void kick(vmc_t *v, uint32_t i) {
    const vmc_mesh_t *const m = &v->m[i];
    uint32_t n, k, cl = 4, wl = 4; const uint32_t *w = vmc_stream(v, m->s_const, &n);
    for (k = n - 3; k && !(w[k] == 0x03000000u && w[k + 1] >> 24 == 2 && w[k + 2] == 0x14000000u); k--) { }
    if (!k) {                /* vmc_light.py's: a qword of constants alone */
#ifdef RUN_REC
        vmc_feed_vif(w, n); w = vmc_stream(v, m->s_mesh, &n);
        if (rec(w, n, 0)) nxtra++; else vmc_feed_vif(w, n);
#else
        vmc_kick(v, i, VMC_PATH_VIF);
#endif
        return;
    }
    if (!v->lib_done) { uint32_t x; const uint32_t *l = vmc_stream(v, m->s_lib, &x); vmc_feed_vif(l, x); v->lib_done = 1; }
    if (v->cur_prog != m->s_prog) { uint32_t x; const uint32_t *l = vmc_stream(v, m->s_prog, &x); vmc_feed_vif(l, x); v->cur_prog = m->s_prog; }
    vmc_feed_vif(w, k);
    const uint32_t c[4] __attribute__((aligned(16))) = { w[k], w[k + 1], w[k + 2], 0 };
#ifdef RUN_CALL
    { uint32_t x; const uint32_t *const l = vmc_stream(v, m->s_mesh, &x); if (rec(l, x, 2)) return; }
#endif
    if (!dc_vu1_packet(c, 1, &cl, &wl)) printf("PVRRUN: init call refused\n");
    w = vmc_stream(v, m->s_mesh, &n);
#ifdef RUN_REC           /* as the walk does it at a marked mesh: dc_nnmesh_next first */
    if (rec(w, n, 1)) return;
#endif
    vmc_feed_vif(w, n);
}
/* the same mesh again, at most another texture: no constants, no init call */
static void kick2(vmc_t *v, uint32_t i) {
#ifdef RUN_REC
    uint32_t n; const uint32_t *w = vmc_stream(v, v->m[i].s_mesh, &n);
    if (rec(w, n, 0)) { nrec2++; return; }
#endif
    kick(v, i);
}
/* a lit mesh again and again as the rings are drawn: the same rotation, another place.  Only the matrix (0x1FC) and the init call go before each */
static uint32_t nring;
/* A copy of a mesh that says which way its batches face (the corpora are older than DC_NM1_DIR): narrow cones along the axes in turn, not the triangles' own.  So whole batches go that could be seen: it is for
 * comparing two builds, that have to leave out the same ones for every ring.  It stays, the kept meshes point to it */
static const uint32_t *faced(const uint32_t *const w, uint32_t *const n) {
    static struct { const uint32_t *w; uint32_t *c; } t[256]; static uint32_t nt;
    const dc_nm1_t *const h = (const dc_nm1_t *)w; const uint32_t nb = h->nb, box = h->fmt & DC_NM1_BOX ? 3 * nb : 0;
    if (h->fmt & DC_NM1_DIR) return w;
    uint32_t k = 0; while (k < nt && t[k].w != w) k++;
    const uint32_t m = *n + (5 * nb + box + 3) / 4;
    if (k == nt) {
        uint32_t *const c = nt < 256 ? memalign(32, 4 * m + 32) : NULL;
        if (!c) { printf("PVRRUN: no room for a mesh with directions\n"); return w; }
        memset(c, 0, 4 * m); memcpy(c, w, 4 * *n);
        dc_nm1_t *const g = (dc_nm1_t *)c; g->nwords = m; g->fmt |= DC_NM1_DIR;
        int8_t *const d = (int8_t *)c + 4 * m - 5 * nb;
        memcpy(d - box, (const uint8_t *)w + 4 * *n - box, box);
        for (uint32_t j = 0; j < nb; j++) { d[5 * j + j % 3] = j / 3 & 1 ? -126 : 126; d[5 * j + 3] = 12; }
        t[nt].w = w; t[nt++].c = c;
    }
    *n = m; return t[k].c;
}
static void rings(vmc_t *v, uint32_t i, uint32_t j) {
    uint32_t n; const uint32_t *w = vmc_stream(v, v->m[i].s_mesh, &n);
    if (!dc_nnmesh_is(w, n) || !(((const dc_nm1_t *)w)->fmt & DC_NM1_LIT)) return;
    if (rn(2)) w = faced(w, &n);
    for (; j; j--) {
        uint32_t a[24] __attribute__((aligned(16))) = { 0, 0, 0x01000404u, 0x6C0401FCu }, cl = 4, wl = 4;
        float *const m = (float *)(void *)(cs + mw); m[12] += m[15] * (0.1f * (float)rn(5) - 0.2f); m[13] += m[15] * (0.1f * (float)rn(5) - 0.2f); m[15] *= 1.0f + 0.05f * (float)rn(4);
        memcpy(a + 4, m, 64); vmc_feed_vif(a, 20);
        uint32_t x, k; const uint32_t *const s = vmc_stream(v, v->m[i].s_const, &x);
        for (k = x - 3; k && !(s[k] == 0x03000000u && s[k + 1] >> 24 == 2 && s[k + 2] == 0x14000000u); k--) { }
        if (!k) return;
        const uint32_t c[4] __attribute__((aligned(16))) = { s[k], s[k + 1], s[k + 2], 0 };
#ifdef RUN_CALL
        if (rec(w, n, 2)) { nring++; continue; }
#endif
        if (!dc_vu1_packet(c, 1, &cl, &wl)) printf("PVRRUN: init call refused\n");
        nring++;
#ifdef RUN_REC
        if (rec(w, n, 1)) continue;
#endif
        vmc_feed_vif(w, n);
    }
}
#ifdef RUN_FLAT          /* small rings (dc_ringflat.h) behind the meshes with an environment map.  0: none; 1: flat, under a header without culling (seen_tri counts them apart, so the others must be 0's);
                         * 2: as the tag dc_quad.h DC_RINGS of that mesh, which is no ring: each is drawn as the mesh; 3: these by their matrices */
#include "dc_quad.h"
#include "dc_ringflat.h"
static uint32_t nflat, nflatno, fchk, fpos, fz, ffog; extern uint8_t glue_[] __asm__("_dc_vu1_glue");   /* [115]: dc_vu1.c dc_vu1_glue.lr */
static __attribute__((unused)) const dc_nm1_t *a_ring(void) {
    static struct { dc_nm1_t h; dc_nnmesh_pk_t t[13]; struct { int16_t uv[2]; float p[3]; int16_t n[4]; } v[104]; } k;
    if (k.h.nv) return &k.h;
    static const float c[13] = { 1, .8660254f, .5f, 0, -.5f, -.8660254f, -1, -.8660254f, -.5f, 0, .5f, .8660254f, 1 }; static const int8_t q[5] = { 1, 0, -1, 0, 1 };
    for (int s = 0, n = 0; s < 4; s++) for (int i = 0; i < 13; i++) for (int j = 0; j < 2; j++, n++) {
        const float x = c[i], y = c[(i + 9) % 12], cb = q[s + j], sb = q[(s + j + 3) & 3], r = 0.245f + 0.0535f * cb;
        k.v[n].p[0] = r * x; k.v[n].p[1] = r * y; k.v[n].p[2] = 0.0535f * sb; k.v[n].n[0] = (int16_t)(4096 * x * cb); k.v[n].n[1] = (int16_t)(4096 * y * cb); k.v[n].n[2] = (int16_t)(4096 * sb);
    }
    k.h.magic = DC_NM1_MAGIC; k.h.nb = 12; k.h.fmt = DC_NM1_LIT | DC_SD_N16 | DC_SD_SHAPE_L | DC_SD_UV16; k.h.grid[3] = 1; k.h.nv = 104;
    return &k.h;
}
static void flats(vmc_t *v, uint32_t i) {
    uint32_t n, cl = 4, wl = 4; const uint32_t *const w = vmc_stream(v, v->m[i].s_mesh, &n), k = 1 + rn(12);
    static uint32_t a[4 + 4 * 12] __attribute__((aligned(16)));
    a[0] = DC_QUADS; a[1] = k; a[2] = DC_RINGS; a[3] = (uint32_t)(uintptr_t)w;
    for (uint32_t j = 0; j < 4 * k; j++) ((float *)a)[4 + j] = j % 4 == 3 ? 0.0f : 0.5f * (float)rn(41) - 10.0f;
    if (!dc_nnmesh_is(w, n) || (((const dc_nm1_t *)w)->fmt & DC_NM1_SKIN) || !(((const dc_nm1_t *)w)->fmt & DC_NM1_LIT)) return;
    static rf_model_t rm;
    if (RUN_FLAT > 1 && rf_model(&rm, (const dc_nm1_t *)w)) return;   /* (2 would draw it flat) */
    /* the mesh once more (whatever RUN_FLAT is): its entries are where the rings' middles belong */
    VU_SCLOSE(); uint32_t c0[TA_NLISTS]; const uint32_t s0 = nsent; memcpy(c0, ta_cnt, sizeof c0);
    vmc_feed_vif(w, n); VU_SCLOSE(); (void)s0; (void)cl; (void)wl;
#if RUN_FLAT == 1
    if (!dc_vu1_noted || dc_vu1_cnew) return;
    uint32_t c1[TA_NLISTS]; memcpy(c1, ta_cnt, sizeof c1);
    const float *const r0 = (const float *)(dc_nm1_batches((const dc_nm1_t *)w) + ((const dc_nm1_t *)w)->nb) + 1; const uint32_t nv = ((const dc_nm1_t *)w)->nv;
    for (uint32_t j = 0; j < k; j++) { const float *const p = r0 + 6 * rn(nv); for (int x = 0; x < 3; x++) ((float *)a)[4 + 4 * j + x] = p[x]; }
    if (!dc_strip_rings(&dc_vu1, glue_[115], a_ring(), (const float *)a + 4, k)) { nflatno += k; return; }
    nflat += k; VU_SCLOSE();
    if (nsent != s0) return;
    for (int l = 0; l < TA_NLISTS; l++) {
        if (ta_cnt[l] < c1[l] + 18 * k || c1[l] < c0[l]) continue;
        for (uint32_t j = 0; j < k; j++) {
            float x = 0, y = 0; const uint32_t at = ta_cnt[l] - 18 * (k - j); const uint32_t *const e0 = ta_entry(l, at);
            for (uint32_t i = 0; i < 16; i++) { const float *const e = (const float *)ta_entry(l, at + i); x += e[1] * 0.0625f; y += e[2] * 0.0625f; }
            float best = 1e9f, bq = 0; uint32_t bf = 0;
            for (uint32_t i = c0[l]; i < c1[l]; i++) { const uint32_t *const e = ta_entry(l, i); if (e[0] >> 29 != 7) continue; const float *const f = (const float *)e;
                const float m = __builtin_fabsf(f[1] - x) + __builtin_fabsf(f[2] - y); if (m < best) { best = m; bq = f[3] / ((const float *)e0)[3] - 1.0f; bf = (e[7] >> 24) - (e0[7] >> 24); } }
            fchk++; if (best < 0.1f + 0.0005f * (__builtin_fabsf(x) + __builtin_fabsf(y))) { fpos++; if (__builtin_fabsf(bq) < 1e-3f) fz++; if (bf + 1 < 3) ffog++; }
        }
    }
#elif RUN_FLAT == 2
    if (dc_vu1_packet(a, 1 + k, &cl, &wl)) nflat += k;
#elif RUN_FLAT == 3
    float m[16], b[16];
    memcpy(b, dc_vu1.mem[508].f, 64); memcpy(m, b, 64);
    for (uint32_t j = 0; j <= k; j++) {
        const float *const d = (const float *)a + 4 + 4 * j;
        uint32_t o[20] __attribute__((aligned(16))) = { 0, 0, 0x01000404u, 0x6C0401FCu };
        if (j < k) for (int c = 0; c < 4; c++) m[12 + c] = b[c] * d[0] + b[4 + c] * d[1] + b[8 + c] * d[2] + b[12 + c]; else memcpy(m, b, 64);
        memcpy(o + 4, m, 64); vmc_feed_vif(o, 20);
        if (j < k) { dc_vu1_call(0); vmc_feed_vif(w, n); nflat++; }
    }
#endif
}
#endif
static void uncamera(void);
/* tests/vu1/vmc_light.py's extra meshes have no matrix and no init call (mvp_word 0): one qword of constants, then the mesh again.  They go only behind the mesh they were made from, under its camera
 * (alone the camera was written over their VIF codes: garbage in VU memory, and nothing drawn for whole frames) */
static uint32_t base(const vmc_t *const v, uint32_t i) { while (!v->m[i].mvp_word) i--; return i; }
/* n meshes of one corpus in a row, at most another texture or place before each and nothing between them: only these fill the queue of kept meshes (DC_TP_MAX) */
static void row(vmc_t *const c, uint32_t n) {
    for (uint32_t i = 0, m = base(c, rn(c->h->nmesh)); n; n--, i++) {
        if (rn(3) == 0) { ad1(0x06, (0x3800ull + 64u * rn(2)) | (1ull << 14) | (4ull << 26) | (4ull << 30) | 1ull << 34); flush(); }
        camera(c, base(c, m), rn(3) ? 1 : 0); kick(c, m); uncamera();
        if (++m == c->h->nmesh) m = 0;
    }
}
#ifdef RUN_RUNS          /* meshes that differ from the one before in registers alone: 1: as single tags, 2: as a GP_MESHES_CODE tag.  Both builds must print the same lines */
static uint32_t nruns, nrunm;
static void runs(vmc_t *const c) {
    static uint32_t e[64 * 16] __attribute__((aligned(16)));
    static unsigned vc[0x80], ub, mb; uint32_t cl = 4, wl = 4, k = 0, n = 0, q[14];
    const uint32_t m = base(c, rn(c->h->nmesh)), want = 1 + rn(24);
    camera(c, m, rn(5)); kick(c, m); VU_SCLOSE(); flush();
    for (uint32_t t = 0; t < 400 && n < want; t++) {
        const uint32_t x = rn(c->h->nmesh); uint32_t nw, p = 0, j = 0; const uint32_t *const w = vmc_stream(c, c->m[x].s_mesh, &nw);
        if (c->m[x].s_prog != c->m[m].s_prog || !dc_nnmesh_is(w, nw)) continue;
#define PUT(k_, v_) do { const uint64_t v = (v_); p |= 1u << (k_); q[j++] = (uint32_t)v; q[j++] = (uint32_t)(v >> 32); } while (0)
        if (rn(5)) PUT(0, (0x3800ull + 64u * rn(2)) | (1ull << 14) | (4ull << 26) | (4ull << 30) | (uint64_t)(rn(4) != 0) << 34);
        if (!rn(4)) PUT(1, rn(2) * 5);
        if (!rn(3)) PUT(2, rn(4) * 0x20);
        if (!rn(12)) PUT(4, rn(2) ? 0x44 : 0x48);
        if (!rn(12)) PUT(5, 5ull << 16 | (rn(2) ? 1u | 5u << 1 | 64u << 4 : 0));
        nrunm++; n++;
#if RUN_RUNS == 1
        if (p) gs_pvr_regset(p, q);
        if (!dc_nnmesh_next(w, nw, vc, &ub, &mb, &cl, &wl) && !dc_nnmesh_call(w, nw, vc, &ub, &mb, &cl, &wl, 0)) { dc_vu1_call(0); dc_nnmesh_run(w, nw, vc, &ub, &mb, &cl, &wl); }
#else
        e[k++] = p; e[k++] = (uint32_t)(uintptr_t)w; memcpy(e + k, q, 4 * j); k += j;
#endif
    }
#if RUN_RUNS == 2
    if (n) dc_nnmesh_many(e, n, vc, &ub, &mb, &cl, &wl);
#endif
    (void)e; (void)k; nruns++; uncamera();
}
#endif
static void uncamera(void) { memcpy(cs + mw, keep, 64); cs[pw_] = keep[16]; cs[mw - 6] = keep[17]; }

static uint32_t was[TA_NLISTS], wsent, hd[TA_NLISTS][4], twice[TA_NLISTS], ntwice; static uint16_t twl[TA_NLISTS][2048];
/* entry i of list l, those headers not counted */
static uint32_t at_(int l, uint32_t i) { uint32_t n = 0; while (n < twice[l] && twl[l][n] < i) n++; return i - n; }
static void line(int f, uint32_t i, uint32_t key) {
    if (dirty) { build_state(); prim_reset(); }                                                      /* (a mesh that does not show may leave it unbuilt) */
    uint32_t h = 2166136261u, s = h, e = 0;
    for (int l = 0; l < TA_NLISTS; l++) {
#ifdef RUN_DUMP          /* frame * 1000 + mesh: its entries */
        if (f * 1000 + (int)i == RUN_DUMP && wsent == nsent) for (uint32_t j = was[l]; j < ta_cnt[l]; j++) { const uint32_t *p = ta_entry(l, j);
            printf("RD %d %lu %08lx %08lx %08lx %08lx %08lx %08lx %08lx %08lx\n", l, (unsigned long)j, (unsigned long)p[0], (unsigned long)p[1], (unsigned long)p[2], (unsigned long)p[3], (unsigned long)p[4], (unsigned long)p[5], (unsigned long)p[6], (unsigned long)p[7]); }
        if (f * 1000 + (int)i == RUN_DUMP) { printf("RD list %d: %lu entries, less %lu, far", l, (unsigned long)ta_cnt[l], (unsigned long)ta_less[l]); for (uint32_t j = 0; j < ta_farn[l]; j++) printf(" %u-%u", ta_farr[l][j][0], ta_farr[l][j][1]); printf("\n"); }
        if (l == 0 && f * 1000 + (int)i <= RUN_DUMP) printf("RD vn %d open %d last %08lx on %d end %lu list %d\n", vn, strip_open, strip_open ? (unsigned long)strip_last[0] : 0ul, vb.on, (unsigned long)vq_end, vq_list);
#endif
        const int now = wsent == nsent, on = ta_cnt[l] >= was[l] && (now || (!anew && l != strm_l && was[l]));   /* on: the list only grew, though another one may have been sent */
        if (on) for (uint32_t j = was[l]; j < ta_cnt[l]; j++) { const uint32_t *p = ta_entry(l, j); if (again(hd[l], p)) { if (twice[l] < 2048) twl[l][twice[l]++] = (uint16_t)j; ntwice++; continue; } if (now) { e++; p = read_(hd[l][0], p); for (int x = 0; x < N_(p); x++) h = FNV(h, p[x]); } }
        else { memset(hd[l], 0, 16); if (anew || ta_cnt[l] < was[l]) twice[l] = 0; }   /* (a new list) */
        was[l] = ta_cnt[l]; s = FNV(FNV(s, ta_cnt[l] - twice[l]), ta_less[l] - twice[l] * TA_ENTRY_VRAM);
        uint32_t to = ~0u;
        for (uint32_t j = 0; j < ta_farn[l]; j++) { const uint32_t b = at_(l, ta_farr[l][j][0]); if (b != to) s = FNV(FNV(s, to), b); to = at_(l, ta_farr[l][j][1]); }
        s = FNV(s, to);
    }
    wsent = nsent; anew = 0;
    uint32_t g = 2166136261u, q = g, z = g;
    { union { float f; uint32_t u; } a = { gs.s }, b = { gs.t }, c = { gs.q }; g = FNV(FNV(FNV(g, a.u), b.u), c.u); }
    g = FNV(FNV(FNV(FNV(FNV(FNV(g, gs.r), gs.g), gs.b), gs.a), gs.fog), gs.prim);
    q = FNV(FNV(FNV(FNV(q, vn), strip_open), strip_open ? strip_last[0] : 0), vb.on);
    if (vn >= 3 && vq_end) q = FNV(FNV(q, vq_end - twice[vq_list]), vq_list);
    if (strip_open) for (int j = 1; j < 8; j++) q = FNV(q, strip_last[j]);
    for (uint32_t j = 0; j < sizeof zc / 4; j++) z = FNV(z, ((const uint32_t *)(const void *)&zc)[j]);
    uint32_t c = FNV(FNV(FNV(FNV(FNV(2166136261u, cur.list), cur.ok), cur.avmin), pt_lock), cur.tgt);
    for (int k = 0; k < nscn; k++) { const scn_t *const p = &scn[k]; c = FNV(FNV(FNV(FNV(FNV(c, p->tr_seen), p->pt_seen), p->self), p->reads), p->sent);
        for (int l = 0; l < TA_NLISTS; l++) c = FNV(FNV(c, p->cm[l]), p->cm[l] ? p->cr[l] : 0); }
    c = FNV(FNV(FNV(FNV(c, cur_seg), strm), strm_done), rs_n); c = FNV(FNV(c, ta_used - ta_nfree), nsent - fsent);
    printf("RM %d %lu %08lx %lu %08lx cnt %08lx gs %08lx vq %08lx z %08lx scn %08lx tri %lu\n", f, (unsigned long)i, (unsigned long)key, (unsigned long)e, (unsigned long)h, (unsigned long)s, (unsigned long)g, (unsigned long)q,
           (unsigned long)z, (unsigned long)c, (unsigned long)frame_prims);
}
#ifdef RUN_PERF
volatile uint32_t run_upd;
#endif
#if !defined RUN_FRAMES && defined RUN_RUNS
#define RUN_FRAMES 76
#endif
#ifndef RUN_FRAMES
#define RUN_FRAMES 52         /* the last four: static meshes in rows (row) */
#endif
int main(int argc, char **argv) {
    (void)argc; (void)argv;
    dc_gs_pvr_init();
    static uint64_t priv[0x400];
    priv[0x80 >> 3] = (2559ull << 32) | (447ull << 44) | (3ull << 23);
    dc_gs_pvr_priv_write(0x12000080, priv);
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    const uint8_t *const at[5] = { run_c0, run_c1, run_c2, run_c3, run_c4 };
    static vmc_t v[4]; uint32_t nc = 0;
    for (int i = 0; i < 4; i++) if (at[i + 1] != at[i]) { if (vmc_open(&v[nc], at[i], (uint32_t)(at[i + 1] - at[i]))) printf("PVRRUN: corpus rejected\n"); else nc++; }
    dc_vu1_ta_on = 1; dc_vu1_init(); memset(dc_vu1.mem, 0, sizeof dc_vu1.mem);
    textures();
    uint32_t meshes = 0, streams = 0;
#ifdef RUN_PERF          /* the corpora's meshes in their order, again and again, nothing else: for the cache simulator (run_eq.sh perf) */
    extern volatile uint32_t run_upd;
    for (;;) {
        run_upd++;
        target(0); ad1(0x1A, 0); ad2(0x42, 0x44); ad2(0x47, 5ull << 16); ad2(0x06, 0x3800ull | (1ull << 14) | (4ull << 26) | (4ull << 30) | 1ull << 34); ad2(0x14, 0); ad2(0x08, 0); flush();
        for (uint32_t c = 0; c < nc; c++) {
            for (uint32_t j = 0; j < 4; j++) if (j != c) v[j].cur_prog = ~0u;
            for (uint32_t m = 0; m < v[c].h->nmesh; m++) { if (m % 5 == 4) { ad1(0x42, m % 10 == 4 ? 0x48 : 0x44); flush(); } kick(&v[c], m); }
        }
        VU_SCLOSE(); dc_gs_pvr_flip();
    }
#endif
    for (int f = 0; f < RUN_FRAMES; f++) {
#ifdef RUN_BREAK
        brk = f % 16 < 12 ? f / 16 + 1 : 0;
#endif
        rr = 77u + (uint32_t)(f / 2) * 7919u; mix = f & 1; rs2 = (uint32_t)f;
        curf = f; target(0); cfix = 0;
        ad1(0x1A, 0); ad2(0x42, 0x44); ad2(0x47, 5ull << 16); ad2(0x06, 0x3800ull | (1ull << 14) | (4ull << 26) | (4ull << 30) | 1ull << 34); ad2(0x14, 0); ad2(0x08, 0); flush();
        for (int l = 0; l < TA_NLISTS; l++) { was[l] = ta_cnt[l]; twice[l] = 0; memset(hd[l], 0, 16); }
        wsent = fsent = nsent;
        const uint32_t n = f % 8 < 2 ? 12 : f % 8 < 4 ? 40 : f % 8 < 6 ? 90 : 160, ch = f % 8 < 2 ? 1 : 2 + rn(3), tg2 = rn(3) == 0;
        for (uint32_t i = 0; i < n; i++, meshes++) {
#ifdef RUN_RUNS
            if (f >= 52) {
                const uint32_t w = rn(nc); if (rn(3) == 0) { state(); flush(); } if (tg2 && rn(12) == 0) { target(rn(2)); flush(); }
                for (uint32_t j = 0; j < 4; j++) if (j != w) v[j].cur_prog = ~0u;
                runs(&v[w]); if (rn(2)) VU_SCLOSE();
                if (strm < 0 && rn(4) == 0) strip(3 + rn(4), 0);
                VU_SCLOSE(); line(f, i, FNV(FNV(dc_vu1.tpc, dc_vu1.tops), dc_vu1.itop)); continue;
            }
#endif
            if (f >= 48) {
                for (uint32_t j = 0; j < 4; j++) if (j != (uint32_t)f % 2) v[j].cur_prog = ~0u;
                row(&v[f % 2], 5 + rn(30)); VU_SCLOSE(); line(f, i, 0); continue;
            }
            vmc_t *const c = &v[rn(nc)]; const uint32_t m = rn(c->h->nmesh), h = rn(12);
            if (rn(ch) == 0) { state(); if (rn(2)) state(); flush(); }
            if (tg2 && rn(12) == 0) { target(rn(2)); flush(); }
            if (rn(10) == 0) { strip(3 + rn(12), 0); if (rn(2)) { state(); flush(); } if (rn(2)) strip(1 + rn(4), 1); }
            for (uint32_t j = 0; j < 4; j++) if (&v[j] != c) v[j].cur_prog = ~0u;       /* (another corpus' program is in the VU) */
            uint32_t b = base(c, m); camera(c, b, h < 5 ? h : 0); rs2 = rs2 * 1664525u + 1013904223u;
            KT("one", i); for (; b < m; b++) kick(c, b); kick(c, m); KT("two", i);
            for (uint32_t j = rn(4) == 0 ? 1 + rn(3) : 0; j; j--) { if (rn(3)) { ad1(0x06, (0x3800ull + 64u * rn(2)) | (1ull << 14) | (4ull << 26) | (4ull << 30) | 1ull << 34); flush(); } kick2(c, m); KT("again", i); }
            rings(c, base(c, m), 1 + rn(6)); KT("rings", i);
#ifdef RUN_FLAT
            flats(c, m);
#endif
            uncamera();
            streams += strm >= 0;
            if ((f & 2) && rn(8)) continue;                                           /* many meshes in a row: the queue fills */
            if (rn(3) == 0) { VU_SCLOSE(); }                                         /* the batch ends: as a register write does it, */
            else if (rn(3) == 0) { ad1(0x42, gs.c[0].alpha); flush(); dc_vu1_ta_close(); }
            else if (rn(3) == 0) { VU_SCLOSE(); strip(1 + rn(3), 1); }                /* or a strip that goes on with its last vertices, */
            else continue;                                                            /* or the next mesh joins it, or does not */
            VU_SCLOSE();                                                              /* (behind register writes meshes may wait) */
            line(f, i, c->m[m].chunk);
        }
        VU_SCLOSE(); line(f, 999, 0);
        dc_gs_pvr_flip();
        printf("RF %d", f); for (int l = 0; l < TA_NLISTS; l++) printf(" %lu %08lx", (unsigned long)fr_[l].n, (unsigned long)fr_[l].h);
        printf(" all %lu %08lx\n", (unsigned long)fn_, (unsigned long)fall);
#ifdef RUN_SEEN
        printf("RW %d %lu %08lx %lu %08lx | out %lu back %lu turned %lu area %lu nopixel %lu mask %lu\n", f, (unsigned long)see.n, (unsigned long)see.s, (unsigned long)see.n5, (unsigned long)see.s5, (unsigned long)see.out, (unsigned long)see.back, (unsigned long)see.turn, (unsigned long)see.area, (unsigned long)see.px, (unsigned long)see.mask); memset(&see, 0, sizeof see);
#endif
        printf("RG %d", f); for (int l = 0; l < TA_NLISTS; l++) printf(" %08lx", (unsigned long)fr_[l].g); printf("\n"); memset(fr_, 0, sizeof fr_); fall = fn_ = 0;
    }
    printf("PVRNEW: lit meshes again at another place %lu\n", (unsigned long)nring);
    printf("PVRRUN: frames %d meshes %lu hash %08lx lists sent %lu\n", RUN_FRAMES, (unsigned long)meshes, (unsigned long)hsent, (unsigned long)nsent);
    printf("PVRNEW: runs %lu, left to the old calls %lu, opened %lu: culled %lu, clipped %lu, alpha table %lu, lowest alpha %lu, streaming %lu, orthographic %lu, untextured %lu, the screen's copy %lu; meshes behind a stream %lu, flushes %lu, headers twice %lu\n", (unsigned long)took,
           (unsigned long)left_, (unsigned long)copen, (unsigned long)ccull, (unsigned long)cclip, (unsigned long)ctab, (unsigned long)cavm, (unsigned long)cgone, (unsigned long)corth, (unsigned long)cflat, (unsigned long)cread, (unsigned long)streams, (unsigned long)(S.flush_scn + S.flush_pool + S.flush_opb + S.flush_vb + S.flush_vram), (unsigned long)ntwice);
#ifdef DC_TP_MAX
    klen[krun]++; printf("PVRNEW: kept %lu, queues of 1 to %u:", (unsigned long)nkept, (unsigned)DC_TP_MAX); for (int i = 1; i <= (int)DC_TP_MAX; i++) printf(" %lu", (unsigned long)klen[i]); printf("\n");
#endif
    printf("PVRNEW: opened with a list ended %lu, of these in the translucent list instead of their own %lu; with a depth step %lu; room given, at the least %d\n", (unsigned long)cend, (unsigned long)clate, (unsigned long)cstep, rmin);
#ifdef RUN_REC
    printf("PVRNEW: by dc_nnmesh_next %lu, of these without an init call %lu, refused %lu\n", (unsigned long)nrec, (unsigned long)nrec2, (unsigned long)nold);
#endif
#ifdef RUN_FLIPS         /* build_state's changes of context without state_full (the count is put into a copy of gs_pvr.c) */
    printf("PVRNEW: contexts changed on the short way %lu\n", (unsigned long)run_flips);
#endif
#ifdef RUN_REC
    printf("PVRNEW: start and mesh as one %lu\n", (unsigned long)ncall);
    printf("PVRNEW: extra lit ones by dc_nnmesh_next %lu\n", (unsigned long)nxtra);
    printf("PVRNEW: by dc_nnmesh_next %lu, of these without an init call %lu, refused %lu; lit behind an init call %lu, drawn %lu, program of the mesh taken before %lu\n", (unsigned long)nrec, (unsigned long)nrec2, (unsigned long)nold, (unsigned long)nlit, (unsigned long)nlitd, (unsigned long)nlits);
#endif
#ifdef RUN_FLAT
    printf("PVRNEW: small rings %lu, refused %lu; middles looked for %lu, at a vertex of the mesh %lu, with its depth %lu, its fog %lu\n", (unsigned long)nflat, (unsigned long)nflatno, (unsigned long)fchk, (unsigned long)fpos, (unsigned long)fz, (unsigned long)ffog);
#endif
#ifdef RUN_RUNS
    printf("PVRNEW: runs of meshes %lu, meshes in them %lu\n", (unsigned long)nruns, (unsigned long)nrunm);
#endif
    dc_strip_report();
    printf("PVRRUN: done\n");
    for (;;) thd_sleep(100);
    return 0;
}
