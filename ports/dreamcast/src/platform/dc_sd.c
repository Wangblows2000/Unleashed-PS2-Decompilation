/* Stream-direct prelit batches (dc_sd.h; docs/VU1.md "Stream-direct batches").  c7a466da (uv ITOF12) and d8dd38e2:
 * the native kernel's work (dc_vu1_native.c batch_k, prelit, direct path) on the three VIF streams in place.
 * Every float operation is the kernel's pass 2 (pass2_c / native_sh4.s vu1n_p2_P*), in its order, under the VU FPSCR,
 * so the GIF packet at TOP+112, the registers and the kick are the kernel's (tests/vu1/sdcmp.c: GIF, registers and VU
 * memory outside the batch input identical to the per-code path).  Decisions as batch_k:
 *   - entry pc not 24 / 96, n outside 1-26, header != n * 208, TOP > 806, a guard-band constant outside gb_ok,
 *     VF0.w != 1: declined (the kernel hands those back);
 *   - batch_k would first ask the off-target query (its guess): the same query; consumed: the registers it leaves;
 *   - library mode first (its guess): the library's decisions below;
 *   - a vertex with w outside (VF16.w, VF17.w): the library's output (sd_near) with the direct TA path on, else
 *     declined before anything is written (the kernel's library path); every vertex behind (lib_behind's margin):
 *     the library's exit before its triangle loop (sd_behind: the empty packet, the registers it leaves);
 *   - direct TA path (rx_on): batch_k's post-pass drop (dc_vu1n_sd_drop); x / y beyond the guard band: the TA, else
 *     declined (library);
 *   - TA off: x / y beyond the guard band declined (library), else XGKICK.
 * Skinned 51e3322a / 3c86d23c (shape S): the native kernel on the VIF source (dc_vu1n_sd_skin). */
#pragma GCC optimize("fp-contract=off")
#include <math.h>
#include "../pvr/dc_stats.h"
#include <stdio.h>
#include <string.h>
#include "dc_sd.h"
#include "dc_nnmesh.h"
#include "dc_vu1_rt.h"
#include "dc_vu1_ta.h"

/* dc_vu1_native.c's dc_vu1n_sd_guess / dc_vu1n_sd_offc / dc_vu1n_sd_done inline (the same statements on its variables,
 * exported there as aliases): three calls per batch were ~110 cycles of the flycast model (tests/vu1/fcost.py) */
extern uint8_t dc_vu1n_off_guess[34], dc_vu1n_lib_guess[8];
extern uint32_t dc_vu1n_ta_offc;
static inline __attribute__((always_inline)) int sd_guess(int fl, uint32_t top) {
    return (dc_vu1n_off_guess[fl] ? 1 : 0) | (dc_vu1n_lib_guess[fl] && top <= 528 ? 2 : 0);
}
static inline __attribute__((always_inline)) uint32_t sd_offc(void) { return dc_vu1n_ta_offc; }
static inline __attribute__((always_inline)) void sd_done(int fl, uint32_t offc0, int lib) {
    dc_vu1n_off_guess[fl] = dc_vu1n_ta_offc != offc0;
    if (lib) dc_vu1n_lib_guess[fl] = lib > 0;
}

#ifndef DC_VU1_TA
#define DC_VU1_TA 1
#endif
#if DC_VU1_NATIVE
dc_sd_stats_t dc_sd_stats;
#ifdef DC_SD_TEST
void (*dc_sd_taken_hook)(uint32_t top, uint32_t n);
void (*dc_sd_iv_hook)(uint32_t lo, uint32_t hi);
int dc_sd_off;                        /* tests: every batch declined (the per-code path) */
#endif
extern __typeof__(gs_pvr_vu_begin) gs_pvr_vu_begin __attribute__((weak));

#define SD_NV 26                  /* the kernels' vertex limit (NV_MAX) */
#define FMIN_N 1.17549435e-38f
#define AI static inline __attribute__((always_inline))
enum { F_ITOF = 1, F_GEN = 2, F_UV16 = 4, F_CUSN = 8 };   /* F_GEN: stream formats from b->fmt at run time, else F_UV16 / F_CUSN */

AI float rcp(float b) { return fabsf(b) < FMIN_N ? vu_u2f((vu_f2u(b) & 0x80000000u) | VU_MAXF_BITS) : 1.0f / b; }
AI float vmax(float a, float b) { return a > b ? a : b; }
AI float vmin(float a, float b) { return a < b ? a : b; }
AI int gb_ok(float g) {           /* dc_vu1_native.c gb_ok without a branch: x <= c as (x == x) & !(x > c) (NaN: 0), as
                                   * gcc emits <= / >= with a branch between FCMP/GT and FCMP/EQ */
    const float a = fabsf(g);
    return (a == a) & !(a > 67108864.0f) & (!(7.88860905e-31f > a) | (vu_f2u(g) == 0u));
}

/* constants: dc_vu1_native.c kc_build's K2 (prelit part, same layout: native_sh4.s / sd_sh4.s read it as FMOV.D pairs),
 * rebuilt when dc_vu1_kgen moved; 29 / 31 / 33 = VF16 x y w per batch */
#define KMVP(i, j) (4 + 8 * ((i) >> 1) + 2 * (j) + ((i) & 1))   /* coefficient j (x y z 1) of clip lane i */
static struct {
    float K[44] __attribute__((aligned(32)));
    uint32_t gen; int ok;
    uint32_t okgen;                       /* gen when ok, else gen - 1 (sd_fast: one test for both) */
    float wn;                             /* |clip lane 3's x y z coefficients|, rounded up (the sphere test in sd_prelit) */
} sk = { .gen = ~0u };
static __attribute__((noinline)) void sk_build(const dc_vu1_t *v) {
    const float *M = v->vf[1], *f24 = v->vf[24], *f25 = v->vf[25], *f26 = v->vf[26], *f27 = v->vf[27], *f17 = v->vf[17];
    float *K = sk.K;
    K[0] = 0.000244140625f; K[1] = vu_u2f(VU_MAXF_BITS); K[2] = FMIN_N; K[3] = 0.0f;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) K[KMVP(i, j)] = M[4 * j + i];
    K[20] = f25[0]; K[21] = f24[0]; K[22] = f25[1]; K[23] = f24[1];
    K[24] = f26[0]; K[25] = f27[0]; K[26] = f26[1]; K[27] = f27[1]; K[28] = f26[3];
    K[30] = f17[0]; K[32] = f17[1]; K[34] = f17[3];
    K[35] = f26[2]; K[36] = f27[2]; K[37] = f25[3]; K[38] = f24[3]; K[39] = 255.0f; K[40] = 16.0f; K[41] = FMIN_N;
    K[42] = 2147483648.0f; K[43] = 0.0f;
    sk.ok = gb_ok(K[30]) && gb_ok(K[32]) && gb_ok(K[34]) && v->vf[0][3] == 1.0f;
    sk.wn = sqrtf(K[KMVP(3, 0)] * K[KMVP(3, 0)] + K[KMVP(3, 1)] * K[KMVP(3, 1)] + K[KMVP(3, 2)] * K[KMVP(3, 2)]) * 1.0001f;
    sk.gen = dc_vu1_kgen;
    sk.okgen = sk.ok ? sk.gen : sk.gen - 1u;
}
#if defined(DC_VU_SH4) && !defined(DC_SD_ASM)
#define DC_SD_ASM 1
#endif
#if defined(DC_VU_SH4) && DC_SD_ASM
/* the pass in assembly (sd_sh4.s -> dc_sd_sh4.c): the game's two formats */
typedef struct {
    const float *K; const uint32_t *pos, *uv; dc_vq_t *out; uint32_t n; const uint32_t *col; uint32_t pad[2];
    float h[8];                       /* a0 a1 a2 b0 b1 b2 cs q, in and out */
} dc_sd_p2_t;
/* dc_sd_p2_PI / P / PIv / Pv: K and out must be 8-byte aligned (FMOV pairs); pos / uv / col may be 4-byte aligned */
void dc_sd_p2_PI(dc_sd_p2_t *a); void dc_sd_p2_P(dc_sd_p2_t *a);
/* the compact pass with sd_prelit's w test in it: 1 = every w inside (K[33], K[34]), the packet and h[] written;
 * 0 = a vertex outside: out is scratch (untouched when vertex 0 is outside), h[] not valid */
uint32_t dc_sd_p2_PIv(dc_sd_p2_t *a); uint32_t dc_sd_p2_Pv(dc_sd_p2_t *a);
#ifdef DC_SD_TEST
int dc_sd_use_c;                      /* tests (SH-4 asm vs C): the C pass */
#endif
#endif

/* raw uv words of vertex i (the UNPACK's lanes 0 / 1) */
AI void uv_raw(const dc_sd_batch_t *b, const int fl, uint32_t i, uint32_t *u, uint32_t *t) {
    typedef uint16_t __attribute__((may_alias)) u16a;
    typedef int16_t __attribute__((may_alias)) s16a;
    if (!(fl & F_GEN)) {
        if (fl & F_UV16) { const s16a *h = (const s16a *)b->uv + 2 * i; *u = (uint32_t)(int32_t)h[0]; *t = (uint32_t)(int32_t)h[1]; }
        else { *u = b->uv[2 * i]; *t = b->uv[2 * i + 1]; }
    } else if (b->fmt & DC_SD_UV16) {
        const u16a *h = (const u16a *)b->uv + 2 * i;
        if (b->fmt & DC_SD_UV_USN) { *u = h[0]; *t = h[1]; }
        else { *u = (uint32_t)(int32_t)(int16_t)h[0]; *t = (uint32_t)(int32_t)(int16_t)h[1]; }
    } else { *u = b->uv[2 * i]; *t = b->uv[2 * i + 1]; }
}

#if DC_VU1_TA
AI int rx_on(const dc_vq_t *m) {
    return (dc_vu1_ta_on != 0) & (gs_pvr_vu_begin != 0) & ((m[220].u[0] & m[221].u[0] & 0xFFFF) != 0);
}
#endif

AI int kc_hit(const uint32_t lo, const uint32_t hi) { return (hi >= 218) & ((lo <= 219) | ((lo <= 731) & (hi >= 730)) | (hi >= 1008)); }
static uint32_t sd_iv[8 * SD_NV] __attribute__((aligned(32)));   /* the compact packet (dc_vu1.h) */
#if DC_VU1_TA
AI uint32_t le0(const float d) { const uint32_t u = vu_f2u(d); return (u >> 31) | (((u >> 23) & 255) == 0); }   /* MAC S | Z */
AI void itof4_x(float *d, const dc_vq_t *x, const float zc) {   /* dc_vu1_native.c */
    d[0] = (float)(int32_t)x->u[0] * 0.0625f - zc; d[1] = (float)(int32_t)x->u[1] * 0.0625f - zc; d[2] = (float)(int32_t)x->u[2] * 0.0625f;
}
AI uint32_t clipj(const float *p, const float wl) {
    return (p[0] > wl) | (p[0] < -wl) << 1 | (p[1] > wl) << 2 | (p[1] < -wl) << 3 | (p[2] > wl) << 4 | (p[2] < -wl) << 5;
}
AI void vldq(float *d, const dc_vq_t *s) { const float a = s->f[0], b = s->f[1], c = s->f[2], e = s->f[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
/* one GS vertex (12 words) into the near packet; adc: the triangle it ends is not drawn */
AI uint32_t *nslot(uint32_t *d, const uint32_t *w, const uint32_t adc) {
    for (int j = 0; j < 11; j++) d[j] = w[j];
    d[11] = w[11] | adc;
    return d + 12;
}
#define SD_NSLOT (6 * (SD_NV - 2))    /* per triangle at most a piece start (3) or a clipped quad (6) */
static uint32_t nbuf[12 * SD_NSLOT] __attribute__((aligned(32)));
/* A batch with a vertex outside (VF16.w, VF17.w), direct TA path on (the library would be the relaxed one: only the
 * w plane clipped, x / y left to the PVR).  The library's output (dc_vu1_native.c lib_path -> lib_emit -> near_fast)
 * as ONE strip packet joining the open strip batch: per strip triangle in order, a run of triangles with every vertex
 * in front (w >= VF16.w) is a strip piece (its vertices as the program wrote them, the first two marked ADC: the piece
 * restarts the strip), a triangle with every vertex behind is dropped, any other is clipped against w = VF16.w as
 * near_fast clips it (same arithmetic, window-plane reject, winding cull) and its polygon's fan triangles
 * (v0, v[j-1], v[j]) follow as 3-vertex pieces.  dc_vu1_ta.h's strip rules then give the library's TA
 * entries (a piece's EOL comes from the next piece's ADC restart instead of a packet end).  Not sent: the library's
 * empty XGKICK when the last triangle is not a piece (closes the batch; draws nothing).  Registers, TOP+110 and the
 * tag's NLOOP word as lib_path / lib_emit leave them; the library's piece buffers (TOP+224..) are not written.
 * 0 = declined with nothing sent (a polygon vertex with |Q| >= 2^60: lib_clip; the TA refused the packet). */
static __attribute__((noinline)) int sd_near(dc_vu1_t *v, const dc_sd_batch_t *b, const float *wa, const float q, const float cs,
                                             const int kf) {
    dc_vq_t *const m = v->mem;
    const uint32_t n = b->n, top = b->top, P = top + 112;
    const float *const K = sk.K;
    const float g0 = K[29], g1 = K[31], g3 = K[33];
    const dc_vq_t *const g = &m[P + 1];
    const float qn = 1.0f / g3, zn = m[730].f[2] * qn + m[731].f[2];
    const uint32_t fn = vu_f2u(vu_ftoi(m[220].f[3], 16.0f));
    const float wl = fabsf(m[731].f[3]), zc = v->vf[17][2], lo = zc - wl, hi = zc + wl, cus = m[506].f[2];
    const int cull = ((vu_f2u(cus) >> 23) & 255) != 0;
    uint32_t fr[SD_NV], oc[SD_NV] = { 0 }, nf = 0;             /* (zeroed: -Wmaybe-uninitialized) */
    float cq[SD_NV][4];                                   /* clip x y (* VF26) per vertex, as pass 2's clip array */
    for (uint32_t i = 0; i < n; i++) {
        fr[i] = !(vu_f2u(wa[i] - g3) >> 31); oc[i] = fr[i] ? 0 : 16; nf += fr[i];
        const float *Pp = (const float *)(b->pos + 3 * i);
        const float px = Pp[0], py = Pp[1], pz = Pp[2];
        cq[i][0] = (((K[KMVP(0, 0)] * px + K[KMVP(0, 1)] * py) + K[KMVP(0, 2)] * pz) + K[KMVP(0, 3)]) * K[24];
        cq[i][1] = (((K[KMVP(1, 0)] * px + K[KMVP(1, 1)] * py) + K[KMVP(1, 2)] * pz) + K[KMVP(1, 3)]) * K[26];
        cq[i][2] = 0.0f; cq[i][3] = wa[i];
    }
    uint32_t *d = nbuf, cnt = 0, t0 = 0, tl = 0, any = 0, np = 0;
    /* lib_emit's drop (every output vertex beyond one edge of the drawn area, the fit left alone): no triangle loop */
    const int lcull = dc_vu1n_sd_libcull(v, top, (const float (*)[4])cq, oc, n, nf, g3, K);
    if (lcull) {
        for (uint32_t t = 0; t + 2 < n; t++) if (!(fr[t] & fr[t + 1] & fr[t + 2])) { tl = t; any = 1; }
    } else
    for (uint32_t t = 0; t + 2 < n; t++) {
        if (fr[t] & fr[t + 1] & fr[t + 2]) { if (!cnt) { t0 = t; cnt = 2; } else cnt++; continue; }
        if (cnt) {                                        /* the piece ends: vertices t0 .. t0 + cnt */
            const uint32_t *w = g[3 * t0].u;
            d = nslot(d, w, 0x8000); d = nslot(d, w + 12, 0x8000);
            for (uint32_t i = 2; i <= cnt; i++) d = nslot(d, w + 12 * i, 0);
            cnt = 0;
        }
        tl = t; any = 1;
        if (!(fr[t] | fr[t + 1] | fr[t + 2])) continue;  /* every vertex behind */
        /* near_fast: the polygon (front vertices as written, a new vertex per crossing edge) */
        float sv[3][2], xy[4][2];
        uint32_t pw[4][12] __attribute__((aligned(8))), no = 0;
        for (int k = 0; k < 3; k++) {
            const dc_vq_t *const st = &g[3 * (t + k)];
            const float Q = st->f[2];
            if (!(fabsf(Q) < 0x1p60f)) { DC_STAT(dc_sd_stats.d_near++); return 0; }
            sv[k][0] = st->f[0] / Q; sv[k][1] = st->f[1] / Q;
        }
        for (int k = 0; k < 3; k++) {
            const int k1 = k == 2 ? 0 : k + 1;
            const uint32_t ia = t + k, ib = t + k1;
            if (fr[ia]) {
                const uint32_t *w = g[3 * ia].u;
                for (int j = 0; j < 11; j++) pw[no][j] = w[j];
                pw[no][11] = w[11] & 0x3FFF;               /* no ADC: as near_fast / the library's clip setup */
                const float Q = g[3 * ia].f[2];
                xy[no][0] = cq[ia][0] * Q + K[25]; xy[no][1] = cq[ia][1] * Q + K[27];
                no++;
            }
            if (fr[ia] != fr[ib]) {
                const uint32_t a = fr[ia] ? ia : ib, bb = fr[ia] ? ib : ia;
                const int ka = fr[ia] ? k : k1, kb = fr[ia] ? k1 : k;
                const float Aw = wa[a], Bw = wa[bb];
                const float u = (Aw - g3) / (Aw - Bw);
                const float c0 = cq[a][0] + (cq[bb][0] - cq[a][0]) * u, c1 = cq[a][1] + (cq[bb][1] - cq[a][1]) * u;
                const float x = c0 * qn + K[25], y = c1 * qn + K[27];
                const float ss = sv[ka][0] + (sv[kb][0] - sv[ka][0]) * u, tt = sv[ka][1] + (sv[kb][1] - sv[ka][1]) * u;
                uint32_t *o = pw[no];
                o[0] = vu_f2u(ss * qn); o[1] = vu_f2u(tt * qn); o[2] = vu_f2u(qn); o[3] = g[3 * a].u[3];
                for (int j = 0; j < 4; j++) {
                    const float ca = (float)(int32_t)g[3 * a + 1].u[j], cb = (float)(int32_t)g[3 * bb + 1].u[j];
                    o[4 + j] = (uint32_t)(int32_t)(ca + (cb - ca) * u);
                }
                o[8] = vu_f2u(vu_ftoi(x, 16.0f)); o[9] = vu_f2u(vu_ftoi(y, 16.0f)); o[10] = vu_f2u(vu_ftoi(zn, 16.0f)); o[11] = fn;
                xy[no][0] = x; xy[no][1] = y;
                no++;
            }
        }
        np++;
        {   /* every vertex beyond one window plane */
            uint32_t and_ = 15;
            for (uint32_t k = 0; k < no; k++)
                and_ &= (uint32_t)(xy[k][0] < lo) | (uint32_t)(xy[k][0] > hi) << 1 | (uint32_t)(xy[k][1] < lo) << 2 | (uint32_t)(xy[k][1] > hi) << 3;
            if (and_) continue;
        }
        if (cull) {   /* the clipper's winding cull: first three polygon vertices, cullsign mem[506].z, odd t flipped */
            const float e = (xy[1][0] - xy[0][0]) * (xy[2][1] - xy[0][1]) - (xy[2][0] - xy[0][0]) * (xy[1][1] - xy[0][1]);
            if (le0(e * ((t & 1) ? -cus : cus))) continue;
        }
        for (uint32_t j = 2; j < no; j++) {               /* ta_fan: (v0, v[j-1], v[j]); no polygon vertex is ADC */
            d = nslot(d, pw[0], 0x8000); d = nslot(d, pw[j - 1], 0x8000); d = nslot(d, pw[j], 0);
        }
    }
    const uint32_t last = !(any && tl == n - 3);         /* the last triangle ends a piece (else the empty packet) */
    if (cnt) {
        const uint32_t *w = g[3 * t0].u;
        d = nslot(d, w, 0x8000); d = nslot(d, w + 12, 0x8000);
        for (uint32_t i = 2; i <= cnt; i++) d = nslot(d, w + 12 * i, 0);
    }
    const uint32_t ns = (uint32_t)(d - nbuf) / 12, offc0 = sd_offc();
    if (ns) {
        const uint32_t tag[4] __attribute__((aligned(8))) = { ns | 0x8000u, b->tag[1], b->tag[2], b->tag[3] };
        if (!dc_vu1n_ta_packet(v, tag, nbuf, ns, 1)) { DC_STAT(dc_sd_stats.d_near++); return 0; }
    }
    /* lib_emit / lib_path: TOP+110, the empty packet's NLOOP word, registers */
    m[top + 110].u[0] = P & 0xFFFF; m[top + 110].u[1] = (n - 2) & 0xFFFF;
    if (any) m[top + 110].u[2] = (n - 2 - tl) & 0xFFFF;
    const uint32_t tag0 = m[P].u[0];
    if (!last) m[P].u[0] = 0x8000;
    float (*f)[4] = v->vf;
    {
        float X[3];
        itof4_x(X, &g[3 * (n - 2) + 2], zc); const uint32_t ja = clipj(X, wl);
        itof4_x(X, &g[3 * (n - 1) + 2], zc); const uint32_t jb = clipj(X, wl);
        v->clip = (ja << 18 | jb << 6) & 0xFFFFFF;
    }
    itof4_x(f[13], &g[2], zc); itof4_x(f[14], &g[5], zc); itof4_x(f[15], &g[3 * n - 1], zc);
    if (any && tl == n - 3 && (fr[n - 3] | fr[n - 2] | fr[n - 1])) f[15][1] = m[220].f[1];   /* lastclip */
    f[18][3] = m[731].f[3];
    f[19][0] = vu_u2f(tag0); f[19][1] = m[P].f[1]; f[19][2] = m[P].f[2]; f[19][3] = m[P].f[3];
    for (int k = 0; k < 3; k++) { vldq(f[20 + k], &g[3 * n - 9 + k]); vldq(f[28 + k], &g[3 * n - 3 + k]); }
    f[16][0] = g0; f[16][1] = g1; f[16][2] = cs; f[16][3] = g3;
    if (kc_hit(top + 110, P + 3 * n) || kc_hit(top + 224, top + 495)) dc_vu1_kgen++;
    vldq(f[26], &m[730]); vldq(f[27], &m[731]); vldq(f[24], &m[218]); vldq(f[25], &m[219]);
    v->q = q; v->i = vu_u2f(0x437F0000u);
    v->vi[6] = 506; v->vi[7] = 730; v->vi[8] = 218;
    v->tpc = 96;
    DC_STAT(dc_vu1_stats.native_lib++; dc_vu1_stats.lib_clip += np);
    sd_done(kf, offc0, 1);
    DC_STAT(dc_sd_stats.taken++); DC_STAT(dc_sd_stats.verts += n); DC_STAT(dc_sd_stats.near++); DC_STAT(dc_sd_stats.polys += np);
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(top, n);
#endif
    return -1;
}
#endif

/* the batch: -1 done, 0 declined (nothing changed) */
/* every vertex behind the w plane with lib_behind's margin (direct TA path, clipping on, n >= 3, NLOOP n, TOP <= 528):
 * batch_k's library path (its guess, or pass 2's guard-band exit) leaves through lib_path's exit before the triangle
 * loop -- the empty packet (tag NLOOP 0, EOP; not XGKICKed, see below), VF16 / VF24-27 / I / VI6-8 as it sets them, VF28 / VF29 / Q
 * untouched; the packet area past the tag is dead (batch_k's pass 2 may have written part of it) */
static __attribute__((noinline)) int sd_behind(dc_vu1_t *v, const dc_sd_batch_t *b, const float cs, const int kf) {
    dc_vq_t *const m = v->mem;
    const uint32_t n = b->n, top = b->top, offc0 = sd_offc();
    const float *const K = sk.K;
    /* the empty packet stays in VU memory but is not XGKICKed (as sd_near's): dc_gs_gif_stream skips an NLOOP 0 tag
     * before PRE / PRIM (only its register-layout cache, recomputed at the next tag, would change), so the kick's
     * effect was to close the open TA strip batch (gs_pvr_vu_end, then gs_pvr_vu_begin for the next packet instead
     * of a join) and a pass through the parser: the same TA entries either way (sdtest_ta: pool compared) */
    m[top + 112].u[0] = 0x8000u; m[top + 112].u[1] = b->tag[1]; m[top + 112].u[2] = b->tag[2]; m[top + 112].u[3] = b->tag[3];
    v->vf[16][0] = K[29]; v->vf[16][1] = K[31]; v->vf[16][2] = (n & 1) ? -cs : cs; v->vf[16][3] = K[33];
    for (int j = 0; j < 4; j++) {
        v->vf[26][j] = m[730].f[j]; v->vf[27][j] = m[731].f[j]; v->vf[24][j] = m[218].f[j]; v->vf[25][j] = m[219].f[j];
    }
    v->i = vu_u2f(0x437F0000u);
    v->vi[6] = 506; v->vi[7] = 730; v->vi[8] = 218;
    v->tpc = 96;
    DC_STAT(dc_vu1_stats.native_lib++);
    sd_done(kf, offc0, 1);
    DC_STAT(dc_sd_stats.behind++); DC_STAT(dc_sd_stats.b_verts += n);
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(top, n);
#endif
    return -1;
}
/* skipiv: sd_fast ran the compact pass and it found a vertex outside (the attempt below is not made again) */
AI int sd_prelit(dc_vu1_t *v, const dc_sd_batch_t *b, const int fl, const int skipiv) {
#ifdef DC_SD_TEST
    if (dc_sd_off) return 0;
#endif
    DC_STAT(dc_sd_stats.matched++);
    const uint32_t pc = b->pc, n = b->n, top = b->top;
    {   /* one branch for both checks (gcc branches on each != of the pc test alone) */
        const uint32_t be = (pc != 24) & (pc != 96);
        const uint32_t bs = (n > SD_NV) | (top + 192 + SD_NV > 1024) | ((b->hdr[0] & 0xFFFF) != n)
                            | ((b->hdr[3] & 0xFFFF) != ((n * 208) & 0xFFFF));
        if (be | bs) { if (be) DC_STAT(dc_sd_stats.d_entry++); else DC_STAT(dc_sd_stats.d_shape++); return 0; }
    }
    const int kf = (fl & F_ITOF) ? 3 : 1;                 /* dc_vu1_native.c fl: K_PRELIT (| K_ITOF_UV) */
    int gm = sd_guess(kf, top);                 /* batch_k: bit 0 the off-target query first, 2 library mode */
    dc_vq_t *const m = v->mem;
    const float *f16;                                     /* cont entry: LQ VF16 in the delay slot (a select, no branch) */
    {
        const uintptr_t pa = (uintptr_t)m[v->vi[6] & 0x3FF].f, pb = (uintptr_t)v->vf[16];
        uintptr_t k = -(uintptr_t)(pc == 96);
        __asm__("" : "+r"(k));
        f16 = (const float *)(pb ^ ((pa ^ pb) & k));
    }
    if (sk.gen != dc_vu1_kgen) sk_build(v);
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3];
    if (!(sk.ok & gb_ok(g0) & gb_ok(g1) & gb_ok(g3))) { DC_STAT(dc_sd_stats.d_const++); return 0; }
    if (gm & 1) {                 /* batch_k's off-target query; consumed: the registers its direct path leaves */
        const uint32_t offc0 = sd_offc();
        if (dc_vu1n_sd_off(b->tag)) {
            v->vf[16][0] = g0; v->vf[16][1] = g1; v->vf[16][2] = (n & 1) ? -f16[2] : f16[2]; v->vf[16][3] = g3;
            v->i = vu_u2f(0x437F0000u);
            v->vi[6] = 506; v->vi[7] = top & 0xFFFF;
            v->tpc = 96;
            sd_done(kf, offc0, 0);
            DC_STAT(dc_sd_stats.off++);
#ifdef DC_SD_TEST
            if (dc_sd_taken_hook) dc_sd_taken_hook(top, n);
#endif
            return -1;
        }
        gm &= 2;
    }
    float *const K = sk.K;
    K[29] = g0; K[31] = g1; K[33] = g3;
    const float h3 = K[34], s26w = K[28];
#if DC_VU1_TA
    /* dc_nnmesh.h: the batch's sphere (dc_sd_bound: centre, radius) proves every vertex behind with lib_behind's
     * margin -> sd_behind at once, as the w pass below would decide (its exit does not use the w values). ub bounds
     * every vertex's w from above: w is linear in the position, the float evaluation is off by less than mag * 2^-18 */
    if (&dc_sd_bound && dc_sd_bound.t && n >= 3 && top <= 528 && (b->tag[0] & 0x7FFF) == n && rx_on(m)) {
        float S[4];
        dc_nnmesh_sphere(S, dc_sd_bound.t, dc_sd_bound.grid);
        const float k0 = K[KMVP(3, 0)], k1 = K[KMVP(3, 1)], k2 = K[KMVP(3, 2)], k3 = K[KMVP(3, 3)], r = S[3];
        const float as = fabsf(s26w);
        const float ext = r * sk.wn;
        const float mag = (fabsf(k0) * (fabsf(S[0]) + r) + fabsf(k1) * (fabsf(S[1]) + r) + fabsf(k2) * (fabsf(S[2]) + r) + fabsf(k3)) * as;
        const float ub = (((k0 * S[0] + k1 * S[1]) + k2 * S[2]) + k3) * s26w + ext * as + mag * 0x1p-18f;
        if (ub + fabsf(ub) * 0x1p-9f + 0x1p-9f < g3) { DC_STAT(dc_sd_stats.b_sphere++); return sd_behind(v, b, f16[2], kf); }
    }
#endif
    float wa[SD_NV];
    uint32_t out;
    dc_vq_t *const o0 = &m[top + 113];
    float q = v->q, cs = f16[2], a0 = v->vf[28][0], a1 = v->vf[28][1], a2 = v->vf[28][2];
    float b0 = v->vf[29][0], b1 = v->vf[29][1], b2 = v->vf[29][2];
#if DC_VU1_TA
    const int rx = rx_on(m);
#else
    const int rx = 0;
#endif
    /* the compact packet (dc_vu1.h) instead of the GIF packet when the direct TA path may take the batch: relaxed,
     * every w inside, not library mode, USN colour, a strip tag with NLOOP n, no cached constant under the packet;
     * ivc: all of that but the w */
    const int cusn = (fl & F_GEN) ? (b->fmt & DC_SD_COL_USN) : (fl & F_CUSN);
    const int ivc = rx & !gm & (cusn != 0) & (n >= 3) & ((b->tag[0] & 0x7FFF) == n) & (((b->tag[1] >> 15) & 7) != 5)
                    & !kc_hit(top + 112, top + 112 + 3 * n);
    uint32_t *ivb;
#if defined(DC_VU_SH4) && DC_SD_ASM
    /* compact candidates: the pass computes each w once and tests it itself (the same product and compares as the w
     * pass below).  Every w inside: the batch is done up to the decision.  Else nothing is kept of it (sd_iv is
     * scratch, the pass stops at once on vertex 0) and the batch goes through the w pass as any other */
#ifdef DC_SD_TEST
    if (!dc_sd_use_c)
#endif
    if (!(fl & F_GEN) && ivc && !skipiv) {
        dc_sd_p2_t a __attribute__((aligned(8))) = { K, b->pos, b->uv, (dc_vq_t *)sd_iv, n, b->col, { 0, 0 },
                                                     { a0, a1, a2, b0, b1, b2, cs, q } };
        if ((fl & F_ITOF) ? dc_sd_p2_PIv(&a) : dc_sd_p2_Pv(&a)) {
            const uint32_t *t = b->tag; uint32_t *d = m[top + 112].u;
            const uint32_t t0 = t[0], t1 = t[1], t2 = t[2], t3 = t[3];
            d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
            a0 = a.h[0]; a1 = a.h[1]; a2 = a.h[2]; b0 = a.h[3]; b1 = a.h[4]; b2 = a.h[5]; cs = a.h[6]; q = a.h[7];
            out = 0; ivb = sd_iv;
            goto decide;
        }
    }
#endif
    /* w of every vertex first: one outside (VF16.w, VF17.w) takes the kernel's library path: the near-plane path
     * (sd_near) when the library would be the relaxed one (direct TA path), else declined */
    {   /* two vertices per iteration, no branch inside (flycast: a block per branch, its first 3 memory ops 5 cycles
         * each with the MMU) */
        const float k0 = K[KMVP(3, 0)], k1 = K[KMVP(3, 1)], k2 = K[KMVP(3, 2)], k3 = K[KMVP(3, 3)];
        const float *P = (const float *)b->pos;
        uint32_t in = 1, i = 0;
        for (; i + 2 <= n; i += 2, P += 6) {
            const float w0 = (((k0 * P[0] + k1 * P[1]) + k2 * P[2]) + k3) * s26w;
            const float w1 = (((k0 * P[3] + k1 * P[4]) + k2 * P[5]) + k3) * s26w;
            wa[i] = w0; wa[i + 1] = w1;
            in &= (uint32_t)(g3 < w0) & (uint32_t)(w0 < h3) & (uint32_t)(g3 < w1) & (uint32_t)(w1 < h3);
        }
        if (i < n) {
            const float w0 = (((k0 * P[0] + k1 * P[1]) + k2 * P[2]) + k3) * s26w;
            wa[i] = w0; in &= (uint32_t)(g3 < w0) & (uint32_t)(w0 < h3);
        }
        out = !in;
    }
#if DC_VU1_TA
    if (out && rx && n >= 3 && top <= 528 && (b->tag[0] & 0x7FFF) == n) {   /* lib_path's lib_behind, on the same w */
        uint32_t bh = 1;
        for (uint32_t i = 0; i < n && bh; i++) bh = wa[i] + fabsf(wa[i]) * 0x1p-10f + 0x1p-10f < g3;
        if (bh) return sd_behind(v, b, f16[2], kf);
    }
    if (out) {                    /* the library's own conditions (lib_path / lib_emit), a front vertex, the tag's NLOOP */
        uint32_t fr = 0;
        for (uint32_t i = 0; i < n; i++) fr |= !(vu_f2u(wa[i] - g3) >> 31);
        if (!(rx && n >= 3 && top <= 528 && fr && (b->tag[0] & 0x7FFF) == n)) { DC_STAT(dc_sd_stats.d_near++); return 0; }
    }
#else
    if (out) { DC_STAT(dc_sd_stats.d_near++); return 0; }
#endif
    ivb = ivc & !out ? sd_iv : NULL;
    /* pass 2: the GIF packet at TOP+112 (tag copy; per vertex ST, RGBAQ, XYZF2), or the tag and the compact packet */
    {
        const uint32_t *t = b->tag; uint32_t *d = m[top + 112].u;
        const uint32_t t0 = t[0], t1 = t[1], t2 = t[2], t3 = t[3];
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
    }
#if defined(DC_VU_SH4) && DC_SD_ASM
#ifdef DC_SD_TEST
    if (!dc_sd_use_c)
#endif
    if (!(fl & F_GEN)) {
        dc_sd_p2_t a __attribute__((aligned(8))) = { K, b->pos, b->uv, ivb ? (dc_vq_t *)ivb : o0, n, b->col, { 0, 0 },
                                                     { a0, a1, a2, b0, b1, b2, cs, q } };
        if (ivb) { if (fl & F_ITOF) dc_sd_p2_PIv(&a); else dc_sd_p2_Pv(&a); }
        else if (fl & F_ITOF) dc_sd_p2_PI(&a); else dc_sd_p2_P(&a);
        a0 = a.h[0]; a1 = a.h[1]; a2 = a.h[2]; b0 = a.h[3]; b1 = a.h[4]; b2 = a.h[5]; cs = a.h[6]; q = a.h[7];
        goto decide;
    }
#endif
    {
        const uint8_t *cb = (const uint8_t *)b->col;
        dc_vq_t *o = o0;
        for (uint32_t i = 0; i < n; i++, o += 3, cb += 4) {   /* dc_vu1_native.c pass2_c (prelit, direct), in its order */
            const float *P = (const float *)(b->pos + 3 * i);
            const float px = P[0], py = P[1], pz = P[2];
            const float c0 = ((K[KMVP(0, 0)] * px + K[KMVP(0, 1)] * py) + K[KMVP(0, 2)] * pz) + K[KMVP(0, 3)];
            const float c1 = ((K[KMVP(1, 0)] * px + K[KMVP(1, 1)] * py) + K[KMVP(1, 2)] * pz) + K[KMVP(1, 3)];
            const float c2 = ((K[KMVP(2, 0)] * px + K[KMVP(2, 1)] * py) + K[KMVP(2, 2)] * pz) + K[KMVP(2, 3)];
            const float c3 = ((K[KMVP(3, 0)] * px + K[KMVP(3, 1)] * py) + K[KMVP(3, 2)] * pz) + K[KMVP(3, 3)];
            q = rcp(c3);
            uint32_t ur, tr;
            uv_raw(b, fl, i, &ur, &tr);
            float u, tt;
            if (fl & F_ITOF) { u = (float)(int32_t)ur * K[0]; tt = (float)(int32_t)tr * K[0]; }
            else { u = vu_u2f(ur); tt = vu_u2f(tr); }
            const float s0 = (u * K[20] + K[21]) * q, t0 = (tt * K[22] + K[23]) * q;
            if (ivb) {}
            else if (cusn) {
                o[0].f[0] = s0; o[0].f[1] = t0; o[0].f[2] = q; o[0].u[3] = 0;   /* V2: lane 3 zero */
                o[1].u[0] = cb[0]; o[1].u[1] = cb[1]; o[1].u[2] = cb[2]; o[1].u[3] = cb[3];
            } else {
                o[0].f[0] = s0; o[0].f[1] = t0; o[0].f[2] = q; o[0].u[3] = 0;
                o[1].u[0] = (uint32_t)(int32_t)(int8_t)cb[0]; o[1].u[1] = (uint32_t)(int32_t)(int8_t)cb[1];
                o[1].u[2] = (uint32_t)(int32_t)(int8_t)cb[2]; o[1].u[3] = (uint32_t)(int32_t)(int8_t)cb[3];
            }
            const float x = c0 * K[24] * q + K[25], y = c1 * K[26] * q + K[27];
            const float z = c2 * K[35] * q + K[36];
            const float fog = vmin(vmax(K[38] + K[37] * q, 0.0f), 255.0f);
            cs = -cs;
            float cz = (a0 - b0) * (y - b1); cz = cz - (x - b0) * (a1 - b1);
            uint32_t w3 = (uint32_t)(int32_t)(fog * 16.0f);
            if (cz * cs >= FMIN_N) w3 |= 0x8000;
            if (ivb) {
                uint32_t *const e = ivb + 8 * i;
                e[DC_IV_X] = vu_f2u(vu_ftoi(x, 16.0f)); e[DC_IV_Y] = vu_f2u(vu_ftoi(y, 16.0f)); e[DC_IV_S] = vu_f2u(s0);
                e[DC_IV_T] = vu_f2u(t0); e[DC_IV_Q] = vu_f2u(q); e[DC_IV_Z] = vu_f2u(vu_ftoi(z, 16.0f));
                e[DC_IV_C] = cb[0] | (uint32_t)cb[1] << 8 | (uint32_t)cb[2] << 16 | (uint32_t)cb[3] << 24; e[DC_IV_F] = w3;
            } else {
                o[2].u[0] = vu_f2u(vu_ftoi(x, 16.0f)); o[2].u[1] = vu_f2u(vu_ftoi(y, 16.0f));
                o[2].u[2] = vu_f2u(vu_ftoi(z, 16.0f)); o[2].u[3] = w3;
            }
            b0 = a0; b1 = a1; b2 = a2; a0 = x; a1 = y; a2 = z;
        }
    }
#if defined(DC_VU_SH4) && DC_SD_ASM
decide:;
#endif
#if DC_VU1_TA
    if (out) return sd_near(v, b, wa, q, cs, kf);
#endif
    const uint32_t offc0 = sd_offc();
    int lgx = 0;                  /* library mode (lib_path guess 1, every w inside): its direct exit -> -1 (mode left) */
    if (gm == 2) {
        /* the program's guard-band sum VI6 = n * 208 (x, y, w strictly inside on the floats): the packet as it is;
         * else (direct TA path) lib_drop or the TA; else the library: declined */
        uint32_t in = 1;
        for (uint32_t i = 0; i < n && in; i++) {
            const float *Pp = (const float *)(b->pos + 3 * i), qq = o0[3 * i].f[2];
            const float px = Pp[0], py = Pp[1], pz = Pp[2];
            const float c0 = ((K[KMVP(0, 0)] * px + K[KMVP(0, 1)] * py) + K[KMVP(0, 2)] * pz) + K[KMVP(0, 3)];
            const float c1 = ((K[KMVP(1, 0)] * px + K[KMVP(1, 1)] * py) + K[KMVP(1, 2)] * pz) + K[KMVP(1, 3)];
            const float x = c0 * K[24] * qq + K[25], y = c1 * K[26] * qq + K[27];
            in = (vu_f2u(g0 - x) & vu_f2u(x - K[30]) & vu_f2u(g1 - y) & vu_f2u(y - K[32])) >> 31;
        }
        if (in) dc_vu1n_kick(v, top + 112, n);
        else if (!(rx && (dc_vu1n_sd_libdrop(v, top, n) || dc_vu1n_kick_relaxed(v, top + 112, n)))) { DC_STAT(dc_sd_stats.d_xy++); return 0; }
        lgx = -1;
    } else if (ivb) {
        /* compact: the last vertex's GIF words (gs_pvr's GS registers); batch_k's drop and the TA on the compact
         * packet; not taken: the GIF packet, then as below */
        dc_vu1_iv_gif(&o0[3 * (n - 1)], ivb + 8 * (n - 1), 0);
        const int r = dc_vu1n_sd_drop_ta_iv(v, top, ivb, n);   /* 3 dropped, 1 taken by the TA path */
        DC_STAT(dc_sd_stats.culled += (uint32_t)r >> 1);
        if (r) {
            DC_STAT(dc_sd_stats.iv++); DC_STAT(dc_sd_stats.iv_verts += n);
#ifdef DC_SD_TEST
            if (dc_sd_iv_hook) dc_sd_iv_hook(top + 113, top + 110 + 3 * n);
#endif
        } else {
            for (uint32_t i = 0; i + 1 < n; i++) dc_vu1_iv_gif(&o0[3 * i], ivb + 8 * i, 0);
            const uint32_t xl = (uint32_t)(int32_t)(g0 * 16.0f) + 1u, xs = (uint32_t)(int32_t)(K[30] * 16.0f) - 1u - xl;
            const uint32_t yl = (uint32_t)(int32_t)(g1 * 16.0f) + 1u, ys = (uint32_t)(int32_t)(K[32] * 16.0f) - 1u - yl;
            uint32_t bad = 0;
            for (uint32_t i = 0; i < n; i++) bad |= (uint32_t)(o0[3 * i + 2].u[0] - xl >= xs) | (uint32_t)(o0[3 * i + 2].u[1] - yl >= ys);
            if (bad) { DC_STAT(dc_sd_stats.d_xy++); return 0; }
            dc_vu1n_kick(v, top + 112, n);
        }
    } else {
    const int drop = dc_vu1n_sd_drop(v, top, n);         /* batch_k's post-pass drop (its window cache) */
    if (drop) DC_STAT(dc_sd_stats.culled++);
    /* the TA first (relaxed: x / y may be beyond the guard band); not taken: every vertex inside the guard band on x
     * and y (dc_vu1_native.c xy_in, as batch_k after kick_ta) -> XGKICK, else the kernel's library path (declined) */
    if (!drop && !(rx && dc_vu1n_kick_relaxed(v, top + 112, n))) {
        const uint32_t xl = (uint32_t)(int32_t)(g0 * 16.0f) + 1u, xs = (uint32_t)(int32_t)(K[30] * 16.0f) - 1u - xl;
        const uint32_t yl = (uint32_t)(int32_t)(g1 * 16.0f) + 1u, ys = (uint32_t)(int32_t)(K[32] * 16.0f) - 1u - yl;
        uint32_t bad = 0;
        for (uint32_t i = 0; i < n; i++) bad |= (uint32_t)(o0[3 * i + 2].u[0] - xl >= xs) | (uint32_t)(o0[3 * i + 2].u[1] - yl >= ys);
        if (bad) { DC_STAT(dc_sd_stats.d_xy++); return 0; }
        dc_vu1n_kick(v, top + 112, n);
    }
    }
    {
        const uint32_t lo = top + 112, hi = top + 112 + 3 * n;   /* the packet over a cached constant qword */
        dc_vu1_kgen += (uint32_t)kc_hit(lo, hi);
    }
    v->vf[16][0] = g0; v->vf[16][1] = g1; v->vf[16][2] = cs; v->vf[16][3] = g3;
    v->vf[28][0] = a0; v->vf[28][1] = a1; v->vf[28][2] = a2;
    v->vf[29][0] = b0; v->vf[29][1] = b1; v->vf[29][2] = b2;
    v->q = q;
    v->i = vu_u2f(0x437F0000u);
    v->vi[6] = 506; v->vi[7] = top & 0xFFFF;
    v->tpc = 96;
    sd_done(kf, offc0, lgx);
    DC_STAT(dc_sd_stats.taken++); DC_STAT(dc_sd_stats.verts += n);
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(top, n);
#endif
    return -1;
}
/* the game's formats (colour USN; c7a466da uv V2-16 signed, d8dd38e2 V2-32) specialised, any other in one copy */
static __attribute__((noinline)) int sd_gen(dc_vu1_t *v, const dc_sd_batch_t *b, const int itof) {
    return itof ? sd_prelit(v, b, F_ITOF | F_GEN, 0) : sd_prelit(v, b, F_GEN, 0);
}
#if defined(DC_VU_SH4) && DC_SD_ASM && DC_VU1_TA
static __attribute__((noinline)) int sd_slow_PI(dc_vu1_t *v, const dc_sd_batch_t *b, const int skipiv) {
    return sd_prelit(v, b, F_ITOF | F_UV16 | F_CUSN, skipiv);
}
static __attribute__((noinline)) int sd_slow_P(dc_vu1_t *v, const dc_sd_batch_t *b, const int skipiv) {
    return sd_prelit(v, b, F_CUSN, skipiv);
}
/* the GIF packet when the TA did not take the compact one (sd_prelit's ivb branch, not taken): 0 = declined */
static __attribute__((noinline)) int sd_iv_gif(dc_vu1_t *v, const uint32_t top, const uint32_t n) {
    dc_vq_t *const o0 = &v->mem[top + 113];
    const float *const K = sk.K;
    for (uint32_t i = 0; i + 1 < n; i++) dc_vu1_iv_gif(&o0[3 * i], sd_iv + 8 * i, 0);
    const uint32_t xl = (uint32_t)(int32_t)(K[29] * 16.0f) + 1u, xs = (uint32_t)(int32_t)(K[30] * 16.0f) - 1u - xl;
    const uint32_t yl = (uint32_t)(int32_t)(K[31] * 16.0f) + 1u, ys = (uint32_t)(int32_t)(K[32] * 16.0f) - 1u - yl;
    uint32_t bad = 0;
    for (uint32_t i = 0; i < n; i++) bad |= (uint32_t)(o0[3 * i + 2].u[0] - xl >= xs) | (uint32_t)(o0[3 * i + 2].u[1] - yl >= ys);
    if (bad) { DC_STAT(dc_sd_stats.d_xy++); return 0; }
    dc_vu1n_kick(v, top + 112, n);
    return 1;
}
static dc_sd_p2_t sd_pa __attribute__((aligned(8))) = { .K = sk.K, .out = (dc_vq_t *)sd_iv };
/* The game's formats on the compact path (sd_prelit's common case: no guess pending, the direct TA path on, a strip
 * with NLOOP n >= 3 and no cached constant under the packet, every w inside) without sd_prelit's general flow: one
 * test for every condition it checks before its compact attempt (sd_guess, the shape, the constants, ivc; VF16's
 * guard-band words equal to the last batch's that passed gb_ok, else sd_prelit checks them and keeps them), the
 * sphere test, the pass, then its decisions for the compact packet (gm 0, out 0, kc_hit 0).  Anything else is
 * sd_prelit's from the start (nothing changed before: K[29 31 33] and sd_iv are scratch); a vertex outside goes
 * there with the compact attempt skipped.  Same writes, counters and calls in the same order as sd_prelit. */
static __attribute__((noinline)) int sd_fast_x(dc_vu1_t *v, const dc_sd_batch_t *b, const int itof);
/* the screen rows of sk's constants (x = c0 K24 Q + K25, Q = 1 / (c3 K28)) for the packet of bound bp */
static __attribute__((noinline)) void sd_sph(const uintptr_t bp) {
    const float *const K = sk.K;
    float L[3][4];
    for (int j = 0; j < 4; j++) {
        const float w = K[KMVP(3, j)] * K[28];
        L[0][j] = K[KMVP(0, j)] * K[24] + K[25] * w; L[1][j] = K[KMVP(1, j)] * K[26] + K[27] * w; L[2][j] = w;
    }
    dc_vu1n_sph_set(L, ((const dc_sd_bound_t *)bp)->grid);
    dc_vu1n_sph_key.gen = sk.gen; dc_vu1n_sph_key.kind = 2;
}
/* the start of the next run of strips after the one from vertex i (n: none): the first strip start an odd number of
 * vertices on.  The backface sign alternates from a batch's first vertex, so with the test on such a strip needs the
 * pass from its own start; a strip start an even number on has the sign it would have alone */
AI uint32_t sd_run_end(const uint32_t odd, const uint32_t i, const uint32_t n) {
    const uint32_t x = (odd >> i) & 0xAAAAAAAAu;
    return x ? i + (uint32_t)__builtin_ctz(x) : n;
}
static __attribute__((noinline)) uint32_t sd_run_last(const uint32_t odd, const uint32_t n) {   /* the last run's start */
    uint32_t i = 0, e;
    while ((e = sd_run_end(odd, i, n)) < n) i = e;
    return i;
}
/* the handler's format test and sk's state are in the same test (sd_fast_x sorts a miss as the handler and sd_fast
 * did: another format, sk out of date, another check) */
AI int sd_fast(dc_vu1_t *v, const dc_sd_batch_t *b, const int itof) {
#define SD_ACC(x) do { bad |= (uint32_t)(x); __asm__("" : "+r"(bad)); } while (0)   /* one term at a time: no spills */
    const int kf = itof ? 3 : 1;
    const uint32_t n = b->n, top = b->top;
    dc_vq_t *const m = v->mem;
    const float *f16;
    {
        const uintptr_t pa = (uintptr_t)m[v->vi[6] & 0x3FF].f, pb = (uintptr_t)v->vf[16];
        uintptr_t k = -(uintptr_t)(b->pc == 96);
        __asm__("" : "+r"(k));
        f16 = (const float *)(pb ^ ((pa ^ pb) & k));
    }
    /* dc_sd_bound read through dc_weak_or: an empty bound when dc_vu1.c's is not linked */
    static const dc_sd_bound_t sd_nobound;
    const uintptr_t bpa = dc_weak_or((uintptr_t)&dc_sd_bound, (uintptr_t)&sd_nobound);
    uint32_t st = ((const dc_sd_bound_t *)bpa)->starts;    /* several strips (dc_nnmesh.h) */
    uint32_t bad = (b->pc != 24) & (b->pc != 96);
    SD_ACC((b->fmt ^ (itof ? (uint32_t)(DC_SD_UV16 | DC_SD_COL_USN) : (uint32_t)DC_SD_COL_USN)) | (sk.okgen ^ dc_vu1_kgen));
    SD_ACC(n - 3 > SD_NV - 3);
    SD_ACC(top + 192 + SD_NV > 1024);
    SD_ACC(((b->hdr[0] ^ n) | (b->hdr[3] ^ (n * 208))) & 0xFFFF);
    float *const K = sk.K;
    {   /* VF16 x y w as the last batch's (K[29 31 33]: only written after gb_ok passed; 0 = ok before the first) */
        const uint32_t *const u = (const uint32_t *)f16, *const k = (const uint32_t *)K;
        SD_ACC((u[0] ^ k[29]) | (u[1] ^ k[31]) | (u[3] ^ k[33]));
    }
    SD_ACC(dc_vu1n_off_guess[kf] != 0);
    /* library mode (the last batch was behind or near): with every vertex inside, the library's direct exit draws the same
     * packet and leaves the mode (sd_prelit lgx), so a batch of several strips goes on here and leaves it at the end */
    const uint32_t lg = (uint32_t)(dc_vu1n_lib_guess[kf] != 0) & (uint32_t)(top <= 528);
    SD_ACC(lg & (uint32_t)(st == 0));
    SD_ACC(!rx_on(m));
    SD_ACC((b->tag[0] & 0x7FFF) != n);
    SD_ACC(((b->tag[1] >> 15) & 7) == 5);
    SD_ACC(kc_hit(top + 112, top + 112 + 3 * n));
#ifdef DC_SD_TEST
    SD_ACC(dc_sd_off | dc_sd_use_c);
#endif
#undef SD_ACC
    if (bad) return sd_fast_x(v, b, itof);                /* (a batch of several strips: 0) */
    /* sd_prelit's sphere test (n >= 3, NLOOP n, rx: above), its conditions in one branch (S used only when its table
     * entry is not 0) */
    const dc_nnmesh_pk_t *const T = ((const dc_sd_bound_t *)bpa)->t;
    uint32_t sph = (uint32_t)(T != 0) & (uint32_t)(top <= 528);
    __asm__("" : "+r"(sph));
    /* the strip starts when the backface test is on (cull sign not 0), else 0 */
    const uint32_t odd = st & -(uint32_t)((vu_f2u(m[506].f[2]) << 1) != 0);
    if (sph) {
        float S[4];
        dc_nnmesh_sphere(S, T, ((const dc_sd_bound_t *)bpa)->grid);
        const float k0 = K[KMVP(3, 0)], k1 = K[KMVP(3, 1)], k2 = K[KMVP(3, 2)], k3 = K[KMVP(3, 3)], r = S[3], s26w = K[28];
        const float as = fabsf(s26w);
        const float ext = r * sk.wn;
        const float mag = (fabsf(k0) * (fabsf(S[0]) + r) + fabsf(k1) * (fabsf(S[1]) + r) + fabsf(k2) * (fabsf(S[2]) + r) + fabsf(k3)) * as;
        const float ub = (((k0 * S[0] + k1 * S[1]) + k2 * S[2]) + k3) * s26w + ext * as + mag * 0x1p-18f;
        if (ub + fabsf(ub) * 0x1p-9f + 0x1p-9f < K[33]) {
            DC_STAT(dc_sd_stats.matched++); DC_STAT(dc_sd_stats.b_sphere++);
            /* (the cull sign it leaves: the last strip's) */
            return sd_behind(v, b, vu_u2f(vu_f2u(st ? m[506].f[2] : f16[2]) ^ (odd ? sd_run_last(odd, n) << 31 : 0)), kf);
        }
    }
    /* outside the drawn area by its sphere (dc_vu1.h dc_vu1n_sph_out): the pass runs over the last four vertices only,
     * which give the registers, the last vertex's GIF words and the last two records as the whole batch does (the two
     * before them their backface history; from the last run's start when that is later), and the batch goes as one
     * dropped after the pass.  of: the first of them, rs: its run's start */
    uint32_t of = 0, out = 0, rs = 0;
    if (sph) {
        if ((dc_vu1n_sph_key.gen ^ sk.gen) | (dc_vu1n_sph_key.kind ^ 2u) | (uint32_t)(dc_vu1n_sph_key.grid != ((const dc_sd_bound_t *)bpa)->grid)) sd_sph(bpa);
        out = (uint32_t)dc_vu1n_sph_out(b->tag, T, K[33], K[34]);
        of = (n - 4) & -(out & (uint32_t)(n > 4));
        if (of && odd) { rs = sd_run_last(odd, n); if (of < rs) of = rs; }
    }
    dc_sd_p2_t *const a = &sd_pa;
pass:
    {
        const uint32_t *const r28 = (const uint32_t *)v->vf[28], *const r29 = (const uint32_t *)v->vf[29];
        uint32_t *const h = (uint32_t *)a->h;
        h[0] = r28[0]; h[1] = r28[1]; h[2] = r28[2]; h[3] = r29[0]; h[4] = r29[1]; h[5] = r29[2];
        h[7] = vu_f2u(v->q);
        /* run by run: each from the cull sign a batch of its own would start with (f16's, then memory's), the history and Q
         * going on from the run before, as from batch to batch */
        uint32_t cs = vu_f2u(f16[2]) ^ (of - rs) << 31;
        for (uint32_t i = of, e; i < n; i = e, rs = e, cs = vu_f2u(m[506].f[2])) {
            e = odd ? sd_run_end(odd, rs, n) : n;
            a->pos = b->pos + 3 * i; a->uv = b->uv + (itof ? i : 2 * i); a->n = e - i; a->col = b->col + i;
            a->out = (dc_vq_t *)(sd_iv + 8 * (i - of));
            h[6] = cs;
            if (__builtin_expect(!(itof ? dc_sd_p2_PIv(a) : dc_sd_p2_Pv(a)), 0)) {
                if (out) { out = 0; of = 0; rs = 0; goto pass; }
                return st ? 0 : itof ? sd_slow_PI(v, b, 1) : sd_slow_P(v, b, 1);
            }
        }
    }
    for (st >>= of; st; st &= st - 1) {                   /* a strip starts at vertex i: ADC on i and i + 1 */
        uint32_t *const f = sd_iv + 8 * (uint32_t)__builtin_ctz(st) + DC_IV_F;   /* (of: the starts before it are dropped) */
        f[0] |= 0x8000; f[8] |= 0x8000;
    }
    DC_STAT(dc_sd_stats.matched++);
    {
        const uint32_t *const t = b->tag;
        uint32_t *const d = m[top + 112].u;
        const uint32_t t0 = t[0], t1 = t[1], t2 = t[2], t3 = t[3];
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
    }
    const uint32_t offc0 = sd_offc();
    dc_vu1_iv_gif(&m[top + 113 + 3 * (n - 1)], sd_iv + 8 * (n - of - 1), 0);
    int r = 3;                                               /* 3 dropped, 1 taken by the TA path */
    if (out) {
        dc_vu1n_ta_drop(m[top + 112].u, sd_iv + 8 * (n - of - 2), n);
        dc_vu1_stats.native_cull++;
        DC_STAT(dc_sd_stats.b_out++; dc_sd_stats.b_out_verts += n);
    } else r = dc_vu1n_sd_drop_ta_iv(v, top, sd_iv, n);
    DC_STAT(dc_sd_stats.culled += (uint32_t)r >> 1);
    if (r) {
        DC_STAT(dc_sd_stats.iv++); DC_STAT(dc_sd_stats.iv_verts += n);
#ifdef DC_SD_TEST
        if (dc_sd_iv_hook) dc_sd_iv_hook(top + 113, top + 110 + 3 * n);
#endif
    } else if (!sd_iv_gif(v, top, n)) return 0;
    {
        const uint32_t *const h = (const uint32_t *)a->h, *const k = (const uint32_t *)K;
        uint32_t *const f = (uint32_t *)v->vf[16], *const r28 = (uint32_t *)v->vf[28], *const r29 = (uint32_t *)v->vf[29];
        f[0] = k[29]; f[1] = k[31]; f[2] = h[6]; f[3] = k[33];
        r28[0] = h[0]; r28[1] = h[1]; r28[2] = h[2]; r29[0] = h[3]; r29[1] = h[4]; r29[2] = h[5];
        v->q = vu_u2f(h[7]);
    }
    v->i = vu_u2f(0x437F0000u);
    v->vi[6] = 506; v->vi[7] = top & 0xFFFF;
    v->tpc = 96;
    sd_done(kf, offc0, -(int)lg);
    DC_STAT(dc_sd_stats.taken++); DC_STAT(dc_sd_stats.verts += n);
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(top, n);
#endif
    return -1;
}
static int sd_c7a466da(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_fast(v, b, 1); }
static int sd_d8dd38e2(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_fast(v, b, 0); }
static __attribute__((noinline)) int sd_fast_x(dc_vu1_t *v, const dc_sd_batch_t *b, const int itof) {
    const int ms = &dc_sd_bound && dc_sd_bound.starts;   /* several strips: only sd_fast's pass takes them */
    if (ms && b->fmt != (itof ? (uint32_t)(DC_SD_UV16 | DC_SD_COL_USN) : (uint32_t)DC_SD_COL_USN)) return 0;
    if (b->fmt != (itof ? (uint32_t)(DC_SD_UV16 | DC_SD_COL_USN) : (uint32_t)DC_SD_COL_USN))
        return (b->fmt & (DC_SD_SHAPE_S | DC_SD_SHAPE_L)) ? 0 : sd_gen(v, b, itof);
    if (sk.okgen == dc_vu1_kgen || sk.gen == dc_vu1_kgen || (sk_build(v), !sk.ok))   /* another check / sk not ok */
        return ms ? 0 : itof ? sd_slow_PI(v, b, 0) : sd_slow_P(v, b, 0);
    return itof ? sd_c7a466da(v, b) : sd_d8dd38e2(v, b);   /* sk rebuilt (okgen = kgen): the test again */
}
#else
#define SD_GAME(itof) sd_prelit(v, b, (itof) ? F_ITOF | F_UV16 | F_CUSN : F_CUSN, 0)
static int sd_c7a466da(dc_vu1_t *v, const dc_sd_batch_t *b) {   /* the game's format first: one branch */
    if (&dc_sd_bound && dc_sd_bound.starts) return 0;      /* several strips: sd_fast's (SH-4 assembly) only */
    if (b->fmt != (DC_SD_UV16 | DC_SD_COL_USN)) return (b->fmt & (DC_SD_SHAPE_S | DC_SD_SHAPE_L)) ? 0 : sd_gen(v, b, 1);
    return SD_GAME(1);
}
static int sd_d8dd38e2(dc_vu1_t *v, const dc_sd_batch_t *b) {
    if (&dc_sd_bound && dc_sd_bound.starts) return 0;
    if (b->fmt != DC_SD_COL_USN) return (b->fmt & (DC_SD_SHAPE_S | DC_SD_SHAPE_L)) ? 0 : sd_gen(v, b, 0);
    return SD_GAME(0);
}
#endif
/* shape S: the native kernel (batch_k) on the VIF source in place (the V4-32 copy, dc_vu1_run and its dispatch skipped) */
#ifdef DC_SD_TEST
int dc_sd_poison_pre;                 /* tests: the input range [TOP, TOP+2+3n) poisoned before the kernel runs */
#endif
AI int sd_skin(dc_vu1_t *v, const dc_sd_batch_t *b, const int two) {
    if (!(b->fmt & DC_SD_SHAPE_S)) return 0;
#ifdef DC_SD_TEST
    if (dc_sd_off) return 0;
    if (dc_sd_poison_pre)
        for (uint32_t i = b->top; i < b->top + 2 + 3 * b->n && i < 1024; i++)
            for (int k = 0; k < 4; k++) v->mem[i].u[k] = 0x7F7F03FFu;
#endif
    if (dc_vu1n_sd_skin(v, (const dc_vq_t *)b->hdr, b->pc, two) >= 0) { DC_STAT(dc_sd_stats.s_declined++); return 0; }
    DC_STAT(dc_sd_stats.s_taken++); DC_STAT(dc_sd_stats.s_verts += b->n);
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(b->top, b->n);
#endif
    return -1;
}
static int sd_51e3322a(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_skin(v, b, 1); }
static int sd_3c86d23c(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_skin(v, b, 0); }
/* the batch's input (header, tag, 3 qwords per vertex) written to d as the UNPACKs write it (unpack_fast): V3 lane 3 = 0,
 * V4-8 / V3-16 / V2-16 sign- or zero-extended, V2 lanes 2 / 3 = 0.  One loop per format (f constant: no branch in the
 * loop; flycast: a block per branch, its first 3 memory ops 5 cycles each with the MMU) */
static inline __attribute__((always_inline)) void sd_gather_f(uint32_t *d, const dc_sd_batch_t *b, const uint32_t f) {
    typedef int16_t __attribute__((may_alias)) s16a;
    typedef uint16_t __attribute__((may_alias)) u16a;
    typedef int8_t __attribute__((may_alias)) s8a;
    const uint32_t n = b->n, *const h = b->hdr, *const t = b->tag;
    d[0] = h[0]; d[1] = h[1]; d[2] = h[2]; d[3] = h[3]; d[4] = t[0]; d[5] = t[1]; d[6] = t[2]; d[7] = t[3];
    d += 8;
    const uint32_t *ps = b->pos, *ns = b->col, *us = b->uv;
    const s16a *nh = (const s16a *)b->col; const u16a *nu = (const u16a *)b->col;
    const s8a *cs = (const s8a *)b->col; const uint8_t *cu = (const uint8_t *)b->col;
    const s16a *uh = (const s16a *)b->uv; const u16a *uu = (const u16a *)b->uv;
    for (uint32_t i = 0; i < n; i++, d += 12) {
        d[0] = ps[3 * i]; d[1] = ps[3 * i + 1]; d[2] = ps[3 * i + 2]; d[3] = 0;
        if (!(f & DC_SD_SHAPE_L)) {                               /* V4-8 colour */
            if (f & DC_SD_COL_USN) { d[4] = cu[4 * i]; d[5] = cu[4 * i + 1]; d[6] = cu[4 * i + 2]; d[7] = cu[4 * i + 3]; }
            else { d[4] = (uint32_t)(int32_t)cs[4 * i]; d[5] = (uint32_t)(int32_t)cs[4 * i + 1];
                   d[6] = (uint32_t)(int32_t)cs[4 * i + 2]; d[7] = (uint32_t)(int32_t)cs[4 * i + 3]; }
        } else {                                                  /* V3-32 / V3-16 normal */
            if (!(f & DC_SD_N16)) { d[4] = ns[3 * i]; d[5] = ns[3 * i + 1]; d[6] = ns[3 * i + 2]; }
            else if (f & DC_SD_N_USN) { d[4] = nu[3 * i]; d[5] = nu[3 * i + 1]; d[6] = nu[3 * i + 2]; }
            else { d[4] = (uint32_t)(int32_t)nh[3 * i]; d[5] = (uint32_t)(int32_t)nh[3 * i + 1]; d[6] = (uint32_t)(int32_t)nh[3 * i + 2]; }
            d[7] = 0;
        }
        if (!(f & DC_SD_UV16)) { d[8] = us[2 * i]; d[9] = us[2 * i + 1]; }
        else if (f & DC_SD_UV_USN) { d[8] = uu[2 * i]; d[9] = uu[2 * i + 1]; }
        else { d[8] = (uint32_t)(int32_t)uh[2 * i]; d[9] = (uint32_t)(int32_t)uh[2 * i + 1]; }
        d[10] = 0; d[11] = 0;
    }
}
static __attribute__((noinline)) void sd_gather(uint32_t *d, const dc_sd_batch_t *b) {
    enum { L = DC_SD_SHAPE_L, N16 = DC_SD_N16, NU = DC_SD_N_USN, CU = DC_SD_COL_USN, U16 = DC_SD_UV16, UU = DC_SD_UV_USN };
    const uint32_t f = b->fmt;
    const uint32_t at = (f & L) ? ((f & N16) ? ((f & NU) ? 4 : 3) : 2) : ((f & CU) ? 1 : 0);
    const uint32_t uv = (f & U16) ? ((f & UU) ? 2 : 1) : 0;
#define G(a, u) case (a) * 3 + (u): sd_gather_f(d, b, (const uint32_t[]){ 0, CU, L, L | N16, L | N16 | NU }[a] | (const uint32_t[]){ 0, U16, U16 | UU }[u]); return;
    switch (at * 3 + uv) {
    G(0, 0) G(0, 1) G(0, 2) G(1, 0) G(1, 1) G(1, 2) G(2, 0) G(2, 1) G(2, 2)
    G(3, 0) G(3, 1) G(3, 2) G(4, 0) G(4, 1) G(4, 2)
    }
#undef G
}
/* shape L (41493c4e / 5914e443): the input gathered into a local buffer, the native kernel run from it (the UNPACKs
 * into VU memory, the VIF codes one by one and dc_vu1_run skipped) */
static dc_vq_t lbuf[2 + 3 * SD_NV] __attribute__((aligned(32)));
static __attribute__((noinline)) int sd_lit(dc_vu1_t *v, const dc_sd_batch_t *b, const int itof) {
    if (!(b->fmt & DC_SD_SHAPE_L)) return 0;
    const uint32_t n = b->n;
#ifdef DC_SD_TEST
    if (dc_sd_off) return 0;
    if (dc_sd_poison_pre)
        for (uint32_t i = b->top; i < b->top + 2 + 3 * n && i < 1024; i++)
            for (int k = 0; k < 4; k++) v->mem[i].u[k] = 0x7F7F03FFu;
#endif
    if (n > SD_NV) { DC_STAT(dc_sd_stats.l_declined++); return 0; }
    sd_gather(lbuf[0].u, b);
    if (dc_vu1n_sd_lit(v, lbuf, b->pc, itof) >= 0) { DC_STAT(dc_sd_stats.l_declined++); return 0; }
    DC_STAT(dc_sd_stats.l_taken++); DC_STAT(dc_sd_stats.l_verts += n);
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(b->top, n);
#endif
    return -1;
}
/* dc_vu1_native2.c's kernels (no-clip 6acba9e3 / c515657b shape P, db955cfa / fa46111f shape L; env 61ab6261 / 7b747471
 * shape L) read VU memory,
 * also past the batch (the register tail of their software pipeline): the input is written there as the UNPACKs
 * write it and the kernel called directly (the VIF codes one by one, the UNPACK dispatch and dc_vu1_run skipped).
 * lim / the packet below 1024: their hand-back limits, checked first; a later hand-back declines (the per-code path
 * writes the same words again and runs the program). */
extern int dc_vu1n_61ab6261(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_6acba9e3(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_db955cfa(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_fa46111f(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_c515657b(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_7b747471(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_sd_nc(dc_vu1_t *v, const struct dc_sd_batch *b, int itof, int vif) __attribute__((weak));
static __attribute__((noinline)) int sd_vm(dc_vu1_t *v, const dc_sd_batch_t *b, int (*const fn)(dc_vu1_t *, uint32_t),
                                           const uint32_t lit, const uint32_t lim) {
    if (!fn || (b->fmt & (DC_SD_SHAPE_S | DC_SD_SHAPE_L)) != lit) return 0;
#ifdef DC_SD_TEST
    if (dc_sd_off) return 0;
#endif
    const uint32_t n = b->n, top = b->top;
    if (n > lim || top + 113 + 3 * n > 1024) { DC_STAT(dc_sd_stats.v_declined++); return 0; }
    dc_vu1_sync();                    /* sd_nc's programs reach here unsynced; a pending tail reads VU memory */
    sd_gather(v->mem[top].u, b);
    if (fn(v, b->pc) >= 0) { DC_STAT(dc_sd_stats.v_declined++); return 0; }
    DC_STAT(dc_sd_stats.v_taken++); DC_STAT(dc_sd_stats.v_verts += n);
    return -1;
}
/* 6acba9e3 / c515657b in the game's formats (V4-8 USN colour; V2-16 signed / V2-32 uv; header n = the UNPACK count) on
 * SH-4: the loop on the VIF streams in assembly, the input written to VU memory in the same pass (dc_vu1n_sd_nc);
 * else sd_vm */
static __attribute__((noinline)) int sd_nc(dc_vu1_t *v, const dc_sd_batch_t *b, int (*const fn)(dc_vu1_t *, uint32_t),
                                           const int itof) {
    if ((fn != NULL) & (dc_vu1n_sd_nc != NULL) & (b->fmt == (itof ? (uint32_t)(DC_SD_UV16 | DC_SD_COL_USN) : (uint32_t)DC_SD_COL_USN))
        & ((b->hdr[0] & 0xFFFF) == b->n)) {                     /* ORed: one branch */
#ifdef DC_SD_TEST
        if (dc_sd_off) return 0;
#endif
        const uint32_t n = b->n, top = b->top;
        if ((n > 35) | (top + 113 + 3 * n > 1024)) { DC_STAT(dc_sd_stats.v_declined++); return 0; }
        int vif = 0;                  /* SH-4: the assembly loop on the VIF streams, else gathered into VU memory */
#if defined(DC_VU_SH4) && DC_SD_ASM
        vif = 1;
#ifdef DC_SD_TEST
        if (dc_sd_use_c) vif = 0;
#endif
#endif
        if (!vif) { dc_vu1_sync(); sd_gather(v->mem[top].u, b); }
        const int r = dc_vu1n_sd_nc(v, b, itof, vif);
        if (r >= 0) { DC_STAT(dc_sd_stats.v_declined++); return 0; }
        DC_STAT(dc_sd_stats.v_taken++); DC_STAT(dc_sd_stats.v_verts += n);
        {                             /* the compact packet taken by the TA: TOP+113.. holds only the last vertex */
            const uint32_t c = (uint32_t)(r == -2);
            DC_STAT(dc_sd_stats.iv += c); DC_STAT(dc_sd_stats.iv_verts += n & -c); (void)c;
#ifdef DC_SD_TEST
            if (c && dc_sd_iv_hook) dc_sd_iv_hook(top + 113, top + 110 + 3 * n);
#endif
        }
        return -1;
    }
    return sd_vm(v, b, fn, 0, 35);
}
static int sd_6acba9e3(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_nc(v, b, dc_vu1n_6acba9e3, 1); }   /* (a native packet: dc_strip_run first) */
static int sd_db955cfa(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_vm(v, b, dc_vu1n_db955cfa, DC_SD_SHAPE_L, 35); }
static int sd_fa46111f(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_vm(v, b, dc_vu1n_fa46111f, DC_SD_SHAPE_L, 35); }
static int sd_61ab6261(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_vm(v, b, dc_vu1n_61ab6261, DC_SD_SHAPE_L, 26); }
static int sd_c515657b(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_nc(v, b, dc_vu1n_c515657b, 0); }
static int sd_7b747471(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_vm(v, b, dc_vu1n_7b747471, DC_SD_SHAPE_L, 26); }
static int sd_41493c4e(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_lit(v, b, 0); }
static int sd_5914e443(dc_vu1_t *v, const dc_sd_batch_t *b) { return sd_lit(v, b, 1); }

static int sd_none(dc_vu1_t *v, const dc_sd_batch_t *b) { (void)v; (void)b; return 0; }   /* native packets only (dc_strip.c strip_run, skin_two), else the program */

const dc_sd_prog_t dc_sd_progs[] = { { 0xc7a466dau, sd_c7a466da }, { 0xd8dd38e2u, sd_d8dd38e2 }, { 0x51e3322au, sd_51e3322a },
                                     { 0x3c86d23cu, sd_3c86d23c }, { 0x41493c4eu, sd_41493c4e }, { 0x5914e443u, sd_5914e443 },
                                     { 0x6acba9e3u, sd_6acba9e3 }, { 0xdb955cfau, sd_db955cfa }, { 0xfa46111fu, sd_fa46111f },
                                     { 0x61ab6261u, sd_61ab6261 }, { 0xc515657bu, sd_c515657b }, { 0x7b747471u, sd_7b747471 },
                                     { 0x45920168u, sd_none }, { 0x3948d9adu, sd_none },
                                     { 0x404d6534u, sd_none }, { 0x641dc91du, sd_none },
                                     { 0x4428160bu, sd_none }, { 0x44c00b88u, sd_none },
                                     { 0x95a108bbu, sd_none }, { 0xbca5ca92u, sd_none },
                                     { 0x03863a48u, sd_none }, { 0x1ff34e24u, sd_none },
                                     { 0x82b9cf29u, sd_none }, { 0x7600187bu, sd_none },
                                     { 0xdc3bcfb6u, sd_none }, { 0xe06fa48au, sd_none },
                                     { 0x1a472631u, sd_none }, { 0xeb12b6d1u, sd_none },   /* (404d6534, 4428160b, 82b9cf29, dc3bcfb6 with the one behind each: one program in two parts, resumed in the second) */
                                     { 0x9e9caa29u, sd_none }, { 0xa653623fu, sd_none },
                                     { 0x45490daeu, sd_none }, { 0x6d14ad84u, sd_none },
                                     { 0xb434991bu, sd_none }, { 0xaab5a9dau, sd_none },
                                     { 0x4aadfb89u, sd_none }, { 0x7b733ce4u, sd_none } };
const unsigned dc_sd_nprogs = sizeof dc_sd_progs / sizeof dc_sd_progs[0];

void dc_sd_report(void) {
    const dc_sd_stats_t *s = &dc_sd_stats;
    printf("VU1SD: matched %lu taken %lu (%lu v, culled %lu, near %lu: %lu clipped, behind %lu: %lu v, off-target %lu)"
           " declined entry %lu shape %lu const %lu near %lu xy %lu\n",
           (unsigned long)s->matched, (unsigned long)s->taken, (unsigned long)s->verts, (unsigned long)s->culled,
           (unsigned long)s->near, (unsigned long)s->polys, (unsigned long)s->behind, (unsigned long)s->b_verts,
           (unsigned long)s->off, (unsigned long)s->d_entry, (unsigned long)s->d_shape, (unsigned long)s->d_const,
           (unsigned long)s->d_near, (unsigned long)s->d_xy);
    printf("VU1SD: skinned taken %lu (%lu v) declined %lu | lit taken %lu (%lu v) declined %lu | no-clip / env taken %lu (%lu v)"
           " declined %lu\n", (unsigned long)s->s_taken, (unsigned long)s->s_verts, (unsigned long)s->s_declined,
           (unsigned long)s->l_taken, (unsigned long)s->l_verts, (unsigned long)s->l_declined, (unsigned long)s->v_taken,
           (unsigned long)s->v_verts, (unsigned long)s->v_declined);
    printf("VU1SD: compact packets %lu (%lu v) | all-behind by sphere %lu | small (< %g px) %lu | outside by sphere %lu (%lu v)\n", (unsigned long)s->iv,
           (unsigned long)s->iv_verts, (unsigned long)s->b_sphere, (double)SD_SMALL_PX, (unsigned long)s->b_small, (unsigned long)s->b_out, (unsigned long)s->b_out_verts);
}
#endif
