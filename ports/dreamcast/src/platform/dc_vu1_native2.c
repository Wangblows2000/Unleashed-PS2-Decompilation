/* Native SH-4 kernels for the no-clip Ninja programs (render state 0x2000; docs/VU1.md "Native kernels").
 *
 * Program key k | 0x2000 selects a variant of the family program without guard band, backface cull or library call
 * (dc_vu1_native.c covers the family itself):
 *   6acba9e3  k 0x80003000 (rigid prelit; c7a466da without clipping)   colour = the batch's RGBA qword, uv ITOF12
 *   db955cfa  k 0x2800 (lit; 41493c4e without clipping)                 colour = clamp(C * max(L * (n, 1), 0))
 *   fa46111f  k 0x80002800 (rigid lit; 5914e443 without clipping)       as db955cfa, uv + normal ITOF12
 * Init (MSCAL 0, translated): VF1-4 = viewport * MVP (VF20-23 from mem[730] / mem[731]), VF5-8 light matrix L
 * (mem[1016]), VF9-12 colour matrix C (mem[1020] * VF16 / VF17), VF15 / VF24 fog (mem[218] / mem[219]), VF18 caps,
 * VF27 = mem[731] (its w lane is the STQ qwords' w), XGKICK of the PRMODE packet.  Batch (entry 47 after the init,
 * then the program's resume address), n = mem[TOP].x vertices (pos, RGBA or normal, uv) at TOP+2, per vertex:
 *   P = VF1-4 * (pos, 1), Q = 1 / P.w, STQ = (s, t, 1) * Q, XYZF2 = FTOI4(P.xyz * Q, clamp(VF15.w + VF24.w * Q, 0, 255))
 * written after the tag copy at TOP+112 (ST, RGBAQ, XYZF2 per vertex) and kicked.
 * Every float operation is the program's, in its order (fp-contract off; products by VF0.w = 1 dropped: exact).
 * Registers are left as the program leaves them, including its software pipeline's reads past the last vertex (the
 * vertex n and the position / normal of vertex n + 1: VF20-22, VF25, VF13, ACC, 6acba9e3's Q).
 * Hand back (1, nothing changed): n outside 1-35 (35: the reads past the last vertex stay below the packet at
 * TOP+112, so the order of the program's loads and stores does not matter) or the packet wrapping VU memory.
 */
#pragma GCC optimize("fp-contract=off")   /* the game Makefile builds src/platform with plain KOS_CFLAGS */
#include <math.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_vu1_rt.h"

#ifndef DC_VU1_NATIVE
#define DC_VU1_NATIVE 1
#endif
#if DC_VU1_NATIVE

#define AI static inline __attribute__((always_inline))
#define NC_MAX 35
#define FMIN_N 1.17549435e-38f
enum { NC_PRELIT = 1, NC_ITOF_UV = 2, NC_ITOF_N = 4 };

/* dc_vu1_native.c: the batch packet (tag at qword tagqw + n PACKED ST / RGBAQ / XYZF2 vertices) direct to the TA when
 * gs_pvr takes it, else XGKICK.  Weak: XGKICK without it (dc_gs_gif_stream closes an open TA batch first). */
extern void dc_vu1n_kick(dc_vu1_t *v, uint32_t tagqw, uint32_t n) __attribute__((weak));

AI float itof12(float x) { return (float)(int32_t)vu_f2u(x) * 0.000244140625f; }
AI float vmax0(float a) { return a > 0.0f ? a : 0.0f; }
AI float vmin(float a, float b) { return a < b ? a : b; }
AI float rcp(float b) { return fabsf(b) < FMIN_N ? vu_u2f((vu_f2u(b) & 0x80000000u) | VU_MAXF_BITS) : 1.0f / b; }  /* vu_div(1, b) */
AI void cpq(dc_vq_t *d, const dc_vq_t *s) { const uint32_t a = s->u[0], b = s->u[1], c = s->u[2], e = s->u[3]; d->u[0] = a; d->u[1] = b; d->u[2] = c; d->u[3] = e; }
AI void vld(float *d, const dc_vq_t *s) { const float a = s->f[0], b = s->f[1], c = s->f[2], e = s->f[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
/* [lo, hi] (qwords) holds a constant the dc_vu1_native.c kernels cache (218-219, 730-731, 1016-1019) */
AI int kc_hit(const uint32_t lo, const uint32_t hi) { return hi >= 218 && (lo <= 219 || (lo <= 731 && hi >= 730) || hi >= 1016); }

/* M * (x, y, z, 1): VF1-4 columns (M[4 * j + i] = coefficient j of lane i), the program's MULA / MADDA / MADDA / MADD */
#define XF(M, x, y, z, i) ((((M)[(i)] * (x) + (M)[4 + (i)] * (y)) + (M)[8 + (i)] * (z)) + (M)[12 + (i)])
/* L * (n, 1) clamped at 0 (MAX VF0.x), then C * l (VF9-12) */
#define LT(L, x, y, z, i) vmax0(XF(L, x, y, z, i))
#define CT(C, a, b, c, d, i) ((((C)[(i)] * (a) + (C)[4 + (i)] * (b)) + (C)[8 + (i)] * (c)) + (C)[12 + (i)] * (d))

AI int nc_batch(dc_vu1_t *v, const uint32_t pc, const uint32_t cont, const int fl) {
    if (pc != 47 && pc != cont) return 0;
    dc_vq_t *const m = v->mem;
    const uint32_t t16 = v->tops & 0xFFFF, top = t16 & 0x3FF;
    const uint32_t n = m[top].u[0] & 0xFFFF;
    if (n - 1 >= NC_MAX || top + 113 + 3 * n > 1024) return 1;
    const float *const M = v->vf[1], *const L = v->vf[5], *const C = v->vf[9];
    const float c18y = v->vf[18][1], c18z = v->vf[18][2], fa = v->vf[15][3], fb = v->vf[24][3];
    const uint32_t w27 = vu_f2u(v->vf[27][3]);
    const dc_vq_t *in = &m[top + 2];
    dc_vq_t *o = &m[top + 113];
    cpq(&m[top + 112], &m[top + 1]);                              /* GIF tag */
    float q = v->q, X = 0.0f, Y = 0.0f, Z = 0.0f, F = 0.0f, S = 0.0f, T = 0.0f;
    float k0 = 0.0f, k1 = 0.0f, k2 = 0.0f, k3 = 0.0f;
    for (uint32_t i = 0; i < n; i++, in += 3, o += 3) {
        const float x = in[0].f[0], y = in[0].f[1], z = in[0].f[2];
        const float c0 = XF(M, x, y, z, 0), c1 = XF(M, x, y, z, 1), c2 = XF(M, x, y, z, 2), c3 = XF(M, x, y, z, 3);
        q = rcp(c3);
        if (fl & NC_PRELIT) cpq(&o[1], &in[1]);
        else {
            float nx = in[1].f[0], ny = in[1].f[1], nz = in[1].f[2];
            if (fl & NC_ITOF_N) { nx = itof12(nx); ny = itof12(ny); nz = itof12(nz); }
            const float l0 = LT(L, nx, ny, nz, 0), l1 = LT(L, nx, ny, nz, 1), l2 = LT(L, nx, ny, nz, 2), l3 = LT(L, nx, ny, nz, 3);
            k0 = vmax0(vmin(CT(C, l0, l1, l2, l3, 0), c18y)); k1 = vmax0(vmin(CT(C, l0, l1, l2, l3, 1), c18y));
            k2 = vmax0(vmin(CT(C, l0, l1, l2, l3, 2), c18y)); k3 = vmax0(vmin(CT(C, l0, l1, l2, l3, 3), c18z));
            o[1].f[0] = vu_ftoi(k0, 1.0f); o[1].f[1] = vu_ftoi(k1, 1.0f); o[1].f[2] = vu_ftoi(k2, 1.0f); o[1].f[3] = vu_ftoi(k3, 1.0f);
        }
        F = vmin(vmax0(fa + fb * q), 255.0f);
        X = c0 * q; Y = c1 * q; Z = c2 * q;
        S = in[2].f[0]; T = in[2].f[1];
        if (fl & NC_ITOF_UV) { S = itof12(S); T = itof12(T); }
        S = S * q; T = T * q;
        o[0].f[0] = S; o[0].f[1] = T; o[0].f[2] = q; o[0].u[3] = w27;
        o[2].f[0] = vu_ftoi(X, 16.0f); o[2].f[1] = vu_ftoi(Y, 16.0f); o[2].f[2] = vu_ftoi(Z, 16.0f); o[2].f[3] = vu_ftoi(F, 16.0f);
    }
    /* the kick (XGKICK at TOP+112: the tag's NLOOP decides its size) */
    const dc_vq_t *const tg = &m[top + 112];
    if (dc_vu1n_kick && (tg->u[0] & 0x7FFF) == n) dc_vu1n_kick(v, top + 112, n);
    else dc_vu1_xgkick(v, top + 112);
    if (kc_hit(top + 112, top + 112 + 3 * n)) dc_vu1_kgen++;
    /* registers: the last vertex, then the software pipeline's reads past it (vertex n, position / normal of n + 1) */
    const dc_vq_t *const g = &m[top + 2 + 3 * n];                 /* vertex n (top + 113 + 3n <= 1024: no wrap) */
    const dc_vq_t *const g1 = &m[(top + 5 + 3 * n) & 0x3FF], *const g1n = &m[(top + 6 + 3 * n) & 0x3FF];
    const float gx = g[0].f[0], gy = g[0].f[1], gz = g[0].f[2];
    float a0 = (M[0] * gx + M[4] * gy) + M[8] * gz, a1 = (M[1] * gx + M[5] * gy) + M[9] * gz;
    float a2 = (M[2] * gx + M[6] * gy) + M[10] * gz, a3 = (M[3] * gx + M[7] * gy) + M[11] * gz;
    v->vf[25][0] = a0 + M[12]; v->vf[25][1] = a1 + M[13]; v->vf[25][2] = a2 + M[14]; v->vf[25][3] = a3 + M[15];
    v->vf[16][0] = o[-1].f[0]; v->vf[16][1] = o[-1].f[1]; v->vf[16][2] = o[-1].f[2]; v->vf[16][3] = o[-1].f[3];
    vld(v->vf[19], &m[top + 1]);
    vld(v->vf[20], g1);
    v->vf[27][0] = S; v->vf[27][1] = T; v->vf[27][2] = q;
    if (fl & NC_PRELIT) {                                         /* 6acba9e3: VF28 = the last vertex, Q = 1 / P(n).w */
        v->vf[21][0] = g[1].f[0]; v->vf[21][1] = g[1].f[1]; v->vf[21][2] = g[1].f[2]; v->vf[21][3] = g[1].f[3];
        v->vf[22][0] = itof12(g[2].f[0]); v->vf[22][1] = itof12(g[2].f[1]); v->vf[22][2] = 1.0f;
        v->vf[28][0] = X; v->vf[28][1] = Y; v->vf[28][2] = Z; v->vf[28][3] = F;
        v->q = rcp(v->vf[25][3]);
    } else {                                                      /* VF26 = the last vertex, VF14 its colour, VF13 = vertex n's l */
        float nx = g[1].f[0], ny = g[1].f[1], nz = g[1].f[2];
        if (fl & NC_ITOF_N) { nx = itof12(nx); ny = itof12(ny); nz = itof12(nz); }
        const float l0 = LT(L, nx, ny, nz, 0), l1 = LT(L, nx, ny, nz, 1), l2 = LT(L, nx, ny, nz, 2), l3 = LT(L, nx, ny, nz, 3);
        v->vf[13][0] = l0; v->vf[13][1] = l1; v->vf[13][2] = l2; v->vf[13][3] = l3;
        a0 = C[0] * l0 + C[4] * l1; a1 = C[1] * l0 + C[5] * l1; a2 = C[2] * l0 + C[6] * l1; a3 = C[3] * l0 + C[7] * l1;
        v->vf[14][0] = o[-2].f[0]; v->vf[14][1] = o[-2].f[1]; v->vf[14][2] = o[-2].f[2]; v->vf[14][3] = o[-2].f[3];
        v->vf[26][0] = X; v->vf[26][1] = Y; v->vf[26][2] = Z; v->vf[26][3] = F;
        if (fl & NC_ITOF_N) {                                     /* fa46111f: n + 1's normal converted (xyz), uv n raw */
            v->vf[21][0] = itof12(g1n->f[0]); v->vf[21][1] = itof12(g1n->f[1]); v->vf[21][2] = itof12(g1n->f[2]); v->vf[21][3] = g1n->f[3];
            vld(v->vf[22], &g[2]);
        } else {                                                  /* db955cfa: z = 1, w from vertex 0's uv qword */
            vld(v->vf[21], g1n);
            v->vf[22][0] = g[2].f[0]; v->vf[22][1] = g[2].f[1]; v->vf[22][2] = 1.0f; v->vf[22][3] = m[top + 4].f[3];
        }
        v->q = q;
    }
    v->acc[0] = a0; v->acc[1] = a1; v->acc[2] = a2; v->acc[3] = a3;
    v->i = 255.0f;
    v->vi[1] = t16; v->vi[2] = 0; v->vi[3] = (t16 + 112) & 0xFFFF; v->vi[4] = (t16 + 113 + 3 * n) & 0xFFFF;
    v->vi[5] = (t16 + 5 + 3 * n) & 0xFFFF;
    v->tpc = cont;
    return -1;
}

int dc_vu1n_6acba9e3(dc_vu1_t *v, uint32_t pc) { return nc_batch(v, pc, 93, NC_PRELIT | NC_ITOF_UV); }
int dc_vu1n_db955cfa(dc_vu1_t *v, uint32_t pc) { return nc_batch(v, pc, 96, 0); }
int dc_vu1n_fa46111f(dc_vu1_t *v, uint32_t pc) { return nc_batch(v, pc, 98, NC_ITOF_UV | NC_ITOF_N); }
#endif
