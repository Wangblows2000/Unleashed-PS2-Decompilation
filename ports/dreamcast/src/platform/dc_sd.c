/* Stream-direct prelit batches (dc_sd.h; docs/VU1.md "Stream-direct batches").  c7a466da (uv ITOF12) and d8dd38e2:
 * the native kernel's work (dc_vu1_native.c batch_k, prelit, direct path) on the three VIF streams in place.
 * Every float operation is the kernel's pass 2 (pass2_c / native_sh4.s vu1n_p2_P*), in its order, under the VU FPSCR,
 * so the GIF packet at TOP+112, the registers and the kick are the kernel's (tests/vu1/sdcmp.c: GIF, registers and VU
 * memory outside the batch input identical to the per-code path).  Decisions as batch_k:
 *   - entry pc not 24 / 96, n outside 1-26, header != n * 208, TOP > 806, a guard-band constant outside gb_ok,
 *     VF0.w != 1: declined (the kernel hands those back);
 *   - a vertex with w outside (VF16.w, VF17.w): declined before anything is written (the kernel's library path);
 *   - direct TA path (rx_on): the packet dropped when the drawn area shows every vertex beyond one edge or every
 *     triangle ADC with the depth fit unchanged (batch_k's post-pass-2 drop; its pre-pass batch_out decides a subset
 *     of these and leaves the same registers); x / y beyond the guard band: the TA, else declined (library);
 *   - TA off: x / y beyond the guard band declined (library), else XGKICK. */
#pragma GCC optimize("fp-contract=off")
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "dc_sd.h"
#include "dc_vu1_rt.h"
#include "dc_vu1_ta.h"

#ifndef DC_VU1_TA
#define DC_VU1_TA 1
#endif
#if DC_VU1_NATIVE
dc_sd_stats_t dc_sd_stats;
#ifdef DC_SD_TEST
void (*dc_sd_taken_hook)(uint32_t top, uint32_t n);
int dc_sd_off;                        /* tests: every batch declined (the per-code path) */
#endif
extern __typeof__(gs_pvr_vu_begin) gs_pvr_vu_begin __attribute__((weak));
extern __typeof__(gs_pvr_vu_window) gs_pvr_vu_window __attribute__((weak));

#define SD_NV 26                  /* the kernels' vertex limit (NV_MAX) */
#define FMIN_N 1.17549435e-38f
#define AI static inline __attribute__((always_inline))
enum { F_ITOF = 1, F_GEN = 2, F_UV16 = 4, F_CUSN = 8 };   /* F_GEN: stream formats from b->fmt at run time, else F_UV16 / F_CUSN */

AI float rcp(float b) { return fabsf(b) < FMIN_N ? vu_u2f((vu_f2u(b) & 0x80000000u) | VU_MAXF_BITS) : 1.0f / b; }
AI float vmax(float a, float b) { return a > b ? a : b; }
AI float vmin(float a, float b) { return a < b ? a : b; }
AI int gb_ok(float g) {           /* dc_vu1_native.c gb_ok */
    const float a = fabsf(g);
    return a <= 67108864.0f && (a >= 7.88860905e-31f || vu_f2u(g) == 0u);
}

/* constants: dc_vu1_native.c kc_build's K2 (prelit part, same layout: native_sh4.s / sd_sh4.s read it as FMOV.D pairs),
 * rebuilt when dc_vu1_kgen moved; 29 / 31 / 33 = VF16 x y w per batch */
#define KMVP(i, j) (4 + 8 * ((i) >> 1) + 2 * (j) + ((i) & 1))   /* coefficient j (x y z 1) of clip lane i */
static struct {
    float K[44] __attribute__((aligned(32)));
    uint32_t gen; int ok;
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
    sk.gen = dc_vu1_kgen;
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
void dc_sd_p2_PI(dc_sd_p2_t *a); void dc_sd_p2_P(dc_sd_p2_t *a);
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
/* drawn area / depth-fit query (gs_pvr_vu_window), in the caller's FPSCR */
typedef struct { const uint32_t *tag; float r[6]; } sd_win_t;
static int win_fn(void *p) { sd_win_t *q = p; return gs_pvr_vu_window(q->tag, q->r); }
AI int rx_on(const dc_vq_t *m) { return dc_vu1_ta_on && gs_pvr_vu_begin && (m[220].u[0] & m[221].u[0] & 0xFFFF); }
#endif

/* the batch: -1 done, 0 declined (nothing changed) */
AI int sd_prelit(dc_vu1_t *v, const dc_sd_batch_t *b, const int fl) {
#ifdef DC_SD_TEST
    if (dc_sd_off) return 0;
#endif
    dc_sd_stats.matched++;
    const uint32_t pc = b->pc, n = b->n, top = b->top;
    if (pc != 24 && pc != 96) { dc_sd_stats.d_entry++; return 0; }
    if (n > SD_NV || top + 192 + SD_NV > 1024 || (b->hdr[0] & 0xFFFF) != n || (b->hdr[3] & 0xFFFF) != ((n * 208) & 0xFFFF)) {
        dc_sd_stats.d_shape++; return 0;
    }
    dc_vq_t *const m = v->mem;
    const float *f16 = pc == 96 ? m[v->vi[6] & 0x3FF].f : v->vf[16];   /* cont entry: LQ VF16 in the delay slot */
    if (sk.gen != dc_vu1_kgen) sk_build(v);
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3];
    if (!(sk.ok && gb_ok(g0) && gb_ok(g1) && gb_ok(g3))) { dc_sd_stats.d_const++; return 0; }
    float *const K = sk.K;
    K[29] = g0; K[31] = g1; K[33] = g3;
    const float h3 = K[34], s26w = K[28];
    /* w of every vertex first: one outside (VF16.w, VF17.w) takes the kernel's library path -> declined */
    for (uint32_t i = 0; i < n; i++) {
        const float *P = (const float *)(b->pos + 3 * i);
        const float px = P[0], py = P[1], pz = P[2];
        const float w = (((K[KMVP(3, 0)] * px + K[KMVP(3, 1)] * py) + K[KMVP(3, 2)] * pz) + K[KMVP(3, 3)]) * s26w;
        if (!(g3 < w && w < h3)) { dc_sd_stats.d_near++; return 0; }
    }
#if DC_VU1_TA
    const int rx = rx_on(m);
    sd_win_t wq = { b->tag, { 0, 0, 0, 0, 0, 0 } };
    const int wv = rx && n >= 2 && gs_pvr_vu_window && dc_vu1_caller_fp(win_fn, &wq);
#else
    const int rx = 0, wv = 0;
#endif
    /* pass 2: the GIF packet at TOP+112 (tag copy; per vertex ST, RGBAQ, XYZF2) */
    {
        const uint32_t *t = b->tag; uint32_t *d = m[top + 112].u;
        const uint32_t t0 = t[0], t1 = t[1], t2 = t[2], t3 = t[3];
        d[0] = t0; d[1] = t1; d[2] = t2; d[3] = t3;
    }
    dc_vq_t *const o0 = &m[top + 113];
    float q = v->q, cs = f16[2], a0 = v->vf[28][0], a1 = v->vf[28][1], a2 = v->vf[28][2];
    float b0 = v->vf[29][0], b1 = v->vf[29][1], b2 = v->vf[29][2];
#if defined(DC_VU_SH4) && DC_SD_ASM
#ifdef DC_SD_TEST
    if (!dc_sd_use_c)
#endif
    if (!(fl & F_GEN)) {
        dc_sd_p2_t a __attribute__((aligned(8))) = { K, b->pos, b->uv, o0, n, b->col, { 0, 0 }, { a0, a1, a2, b0, b1, b2, cs, q } };
        if (fl & F_ITOF) dc_sd_p2_PI(&a); else dc_sd_p2_P(&a);
        a0 = a.h[0]; a1 = a.h[1]; a2 = a.h[2]; b0 = a.h[3]; b1 = a.h[4]; b2 = a.h[5]; cs = a.h[6]; q = a.h[7];
        goto decide;
    }
#endif
    {
        const uint8_t *cb = (const uint8_t *)b->col;
        const int cusn = (fl & F_GEN) ? (b->fmt & DC_SD_COL_USN) : (fl & F_CUSN);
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
            o[0].f[0] = (u * K[20] + K[21]) * q; o[0].f[1] = (tt * K[22] + K[23]) * q; o[0].f[2] = q; o[0].u[3] = 0;   /* V2: lane 3 zero */
            if (cusn) { o[1].u[0] = cb[0]; o[1].u[1] = cb[1]; o[1].u[2] = cb[2]; o[1].u[3] = cb[3]; }
            else {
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
            o[2].u[0] = vu_f2u(vu_ftoi(x, 16.0f)); o[2].u[1] = vu_f2u(vu_ftoi(y, 16.0f));
            o[2].u[2] = vu_f2u(vu_ftoi(z, 16.0f)); o[2].u[3] = w3;
            b0 = a0; b1 = a1; b2 = a2; a0 = x; a1 = y; a2 = z;
        }
    }
#if defined(DC_VU_SH4) && DC_SD_ASM
decide:;
#endif
    /* every vertex of the packet inside the guard band on x and y (dc_vu1_native.c xy_in) */
    uint32_t bad = 0;
    {
        const uint32_t xl = (uint32_t)(int32_t)(g0 * 16.0f) + 1u, xs = (uint32_t)(int32_t)(K[30] * 16.0f) - 1u - xl;
        const uint32_t yl = (uint32_t)(int32_t)(g1 * 16.0f) + 1u, ys = (uint32_t)(int32_t)(K[32] * 16.0f) - 1u - yl;
        for (uint32_t i = 0; i < n; i++) bad |= (uint32_t)(o0[3 * i + 2].u[0] - xl >= xs) | (uint32_t)(o0[3 * i + 2].u[1] - yl >= ys);
    }
    int drop = 0;
#if DC_VU1_TA
    if (wv) {                     /* batch_k: every vertex beyond one edge, or every triangle ADC; every Q inside the fit */
        const float *r = wq.r;
        const int32_t x0 = (int32_t)(r[0] * 16.0f), x1 = (int32_t)(r[1] * 16.0f), y0 = (int32_t)(r[2] * 16.0f), y1 = (int32_t)(r[3] * 16.0f);
        uint32_t a = 15, adc = n >= 3 ? 0x8000 : 0;
        for (uint32_t i = 0; i < n; i++) {
            const int32_t X = (int32_t)o0[3 * i + 2].u[0], Y = (int32_t)o0[3 * i + 2].u[1];
            a &= (uint32_t)(X < x0) | (uint32_t)(X > x1) << 1 | (uint32_t)(Y < y0) << 2 | (uint32_t)(Y > y1) << 3;
            if (i >= 2) adc &= o0[3 * i + 2].u[3];
        }
        if (a || adc) {
            const float lo = r[4], hi = r[5];
            uint32_t qin = 1;
            for (uint32_t i = 0; i < n; i++) { const float qq = o0[3 * i].f[2]; if (qq > 0.0f && !(qq > lo && qq < hi)) { qin = 0; break; } }
            if (qin) {
                drop = 1;
                if (a) dc_vu1_stats.native_cull++; else { dc_vu1_stats.cull_bf++; dc_vu1_stats.cull_bf_tris += n - 2; }
                dc_sd_stats.culled++;
            }
        }
    }
#endif
    if (!drop) {
        if (bad) {                /* x / y beyond the guard band: the TA (relaxed), else the kernel's library path */
            if (!(rx && dc_vu1n_kick_relaxed(v, top + 112, n))) { dc_sd_stats.d_xy++; return 0; }
        } else if (!(rx && dc_vu1n_kick_relaxed(v, top + 112, n))) dc_vu1n_kick(v, top + 112, n);
    }
    {
        const uint32_t lo = top + 112, hi = top + 112 + 3 * n;   /* the packet over a cached constant qword */
        if (hi >= 218 && (lo <= 219 || (lo <= 731 && hi >= 730) || hi >= 1016)) dc_vu1_kgen++;
    }
    v->vf[16][0] = g0; v->vf[16][1] = g1; v->vf[16][2] = cs; v->vf[16][3] = g3;
    v->vf[28][0] = a0; v->vf[28][1] = a1; v->vf[28][2] = a2;
    v->vf[29][0] = b0; v->vf[29][1] = b1; v->vf[29][2] = b2;
    v->q = q;
    v->i = vu_u2f(0x437F0000u);
    v->vi[6] = 506; v->vi[7] = top & 0xFFFF;
    v->tpc = 96;
    dc_sd_stats.taken++; dc_sd_stats.verts += n;
#ifdef DC_SD_TEST
    if (dc_sd_taken_hook) dc_sd_taken_hook(top, n);
#endif
    return -1;
}
/* the game's formats (colour USN; c7a466da uv V2-16 signed, d8dd38e2 V2-32) specialised, any other in one copy */
static __attribute__((noinline)) int sd_gen(dc_vu1_t *v, const dc_sd_batch_t *b, const int itof) {
    return itof ? sd_prelit(v, b, F_ITOF | F_GEN) : sd_prelit(v, b, F_GEN);
}
static int sd_c7a466da(dc_vu1_t *v, const dc_sd_batch_t *b) {
    return b->fmt == (DC_SD_UV16 | DC_SD_COL_USN) ? sd_prelit(v, b, F_ITOF | F_UV16 | F_CUSN) : sd_gen(v, b, 1);
}
static int sd_d8dd38e2(dc_vu1_t *v, const dc_sd_batch_t *b) {
    return b->fmt == DC_SD_COL_USN ? sd_prelit(v, b, F_CUSN) : sd_gen(v, b, 0);
}

const dc_sd_prog_t dc_sd_progs[] = { { 0xc7a466dau, sd_c7a466da }, { 0xd8dd38e2u, sd_d8dd38e2 } };
const unsigned dc_sd_nprogs = sizeof dc_sd_progs / sizeof dc_sd_progs[0];

void dc_sd_report(void) {
    const dc_sd_stats_t *s = &dc_sd_stats;
    printf("VU1SD: matched %lu taken %lu (%lu v, culled %lu) declined entry %lu shape %lu const %lu near %lu xy %lu\n",
           (unsigned long)s->matched, (unsigned long)s->taken, (unsigned long)s->verts, (unsigned long)s->culled,
           (unsigned long)s->d_entry, (unsigned long)s->d_shape, (unsigned long)s->d_const, (unsigned long)s->d_near,
           (unsigned long)s->d_xy);
}
#endif
