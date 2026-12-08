/* Native SH-4 kernels for the VU1 mesh programs the game's Ninja draw uses (docs/VU1.md "Native kernels").
 *
 * dc_vu1_run() calls a kernel instead of the translated chunk when an MSCNT starts one of these programs at its batch
 * entry (dc_vu1.c, DC_VU1_NATIVE).  A kernel reads the same inputs as the program (the VU registers the program's
 * MSCAL 0 init loaded, the constants it reloads from VU memory, the UNPACKed batch at TOP) and writes the same GIF
 * packet into VU memory (TOP+112: tag copy + ST / RGBAQ / XYZF2 per vertex), then XGKICKs it; it also leaves the
 * registers the next batch reads (the cull history VF28/VF29, VF16, Q, I, VI6, VI7, TPC).  The skinned programs'
 * in-place vertex rewrite and the clipper's clip-space array (TOP+192) are not written: nothing but the program and
 * its clipper reads them.
 * A batch with a vertex outside the guard band needs the clipper (library unit at micro 1024): the kernel returns 1
 * before it changed any state the translated program reads, and dc_vu1_run runs the translated program for that
 * batch (exact, including the clipper).  Same for any batch shape or constant the kernels do not cover (vertex count,
 * header, bone rows wrapping VU memory, guard band / colour clamp outside the ranges the fast conversions assume).
 *
 * Programs (vu1c chunk key = dc_vu1.c MPG content hash; k = func_00522F20 / func_00523060 program key):
 *   d8dd38e2  prelit (terrain)                 c7a466da  prelit, UV ITOF12            41493c4e  lit
 *   5914e443  lit, UV + normal ITOF12          51e3322a  2-bone skin pass + lit       3c86d23c  1-bone skin pass + lit
 * Phase-2 batch (all six), per vertex: clip = MVP (VF1-4) * (pos, 1); Q = 1 / clip.w; ST = (uv * VF25 + VF24) * Q,
 * Q; colour = prelit RGBA or clamp(C (VF9-12) * max(L (VF5-8) * (n, 1), 0)); screen = clip * VF26 * Q + VF27;
 * fog = clamp(VF24.w + VF25.w * Q, 0, 255); guard band VF16 < screen.xyw < VF17; backface: ADC when
 * cross((p1 - p2), (p0 - p2)).z * cullsign > 0 (cullsign = VF16.z, negated per vertex: strip winding).
 * Float operations are the program's, in its order (RZ, no fused multiply-add; products by VF0.w = 1 dropped: exact):
 * bit-exact with the reference interpreter (host tests/vu1/meshrun.c -N; SH-4 tests/vu1/meshview.c GIF hashes).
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

#define NV_MAX 26                 /* vertices per batch: header + in 3/v at TOP+2, out at TOP+112 (+3/v), clip array TOP+192 */
enum { K_PRELIT = 1, K_ITOF_UV = 2, K_ITOF_N = 4, K_SKIN2 = 8, K_SKIN1 = 16 };
#define AI static inline __attribute__((always_inline))
#define FMIN_N 1.17549435e-38f    /* smallest normal: VU DIV by a smaller |x| gives +-MAX, cull flag needs t >= this */

/* VU SQRT of |x|: FSQRT (IEEE, current rounding = RZ like the host model); sqrtf() would be a libm call here (errno) */
AI float vsqrt(float x) {
#ifdef DC_VU_SH4
    __asm__("fsqrt %0" : "+f"(x));
    return x;
#else
    return sqrtf(x);
#endif
}
AI void cpq(dc_vq_t *d, const dc_vq_t *s) { const uint32_t a = s->u[0], b = s->u[1], c = s->u[2], e = s->u[3]; d->u[0] = a; d->u[1] = b; d->u[2] = c; d->u[3] = e; }
AI float itof12(float x) { return (float)(int32_t)vu_f2u(x) * 0.000244140625f; }
AI float vmax(float a, float b) { return a > b ? a : b; }
AI float vmin(float a, float b) { return a < b ? a : b; }
AI float rcp(float b) { return fabsf(b) < FMIN_N ? vu_u2f((vu_f2u(b) & 0x80000000u) | VU_MAXF_BITS) : 1.0f / b; }  /* vu_div(1, b) */
/* guard band limit usable with a direct compare: g - s < 0 <=> g < s when g is 0 or |g| >= 2^-100 (the difference of
 * two such floats is never a flushed denormal); |g| <= 2^26 keeps s * 16 inside int32 (FTOI4 needs no saturation) */
AI int gb_ok(float g) { const float a = fabsf(g); return a <= 67108864.0f && (a == 0.0f || a >= 7.88860905e-31f); }

/* skin pass of one vertex (51e3322a: M = bone[uv.w] * (1 - pos.w) + bone[uv.z] * pos.w; 3c86d23c: M = bone[pos.w]):
 * P = M * (pos, 1) (xyz: the program's P.w is never read), N = M3x3 * n.  Returns 0 when a bone's 4 rows wrap VU memory. */
AI int skin_v(const dc_vq_t *m, const dc_vq_t *p, const int fl, float *P, float *N) {
    const float x = p[0].f[0], y = p[0].f[1], z = p[0].f[2], nx = p[1].f[0], ny = p[1].f[1], nz = p[1].f[2];
    if (fl & K_SKIN2) {
        const uint32_t ba = (p[2].u[2] + 384) & 0x3FF, bb = (p[2].u[3] + 384) & 0x3FF;
        if (ba > 1020 || bb > 1020) return 0;
        const float *A = m[bb].f, *B = m[ba].f, w = p[0].f[3], omw = 1.0f - w;
        for (int i = 0; i < 3; i++) {
            const float b0 = A[i] * omw + B[i] * w, b1 = A[4 + i] * omw + B[4 + i] * w;
            const float b2 = A[8 + i] * omw + B[8 + i] * w, b3 = A[12 + i] * omw + B[12 + i] * w;
            P[i] = ((b0 * x + b1 * y) + b2 * z) + b3;
            N[i] = (b0 * nx + b1 * ny) + b2 * nz;
        }
    } else {
        const uint32_t b = (p[0].u[3] + 384) & 0x3FF;
        if (b > 1020) return 0;
        const float *A = m[b].f;
        for (int i = 0; i < 3; i++) {
            P[i] = ((A[i] * x + A[4 + i] * y) + A[8 + i] * z) + A[12 + i];
            N[i] = (A[i] * nx + A[4 + i] * ny) + A[8 + i] * nz;
        }
    }
    return 1;
}

/* SH-4: pass 2 in assembly (dc_vu1_native_sh4.c), DC_VU1N_ASM=0 for the C pass; DC_VU1N_FTRV=1: its clip
 * transform with FTRV (not bit-exact: docs/VU1.md "Native kernels") */
#if defined(DC_VU_SH4) && !defined(DC_VU1N_ASM)
#define DC_VU1N_ASM 1
#endif
#ifndef DC_VU1N_FTRV
#define DC_VU1N_FTRV 0
#endif
#if defined(DC_VU_SH4) && DC_VU1N_ASM
typedef struct {
    const float *K; const dc_vq_t *in; const float *sp; dc_vq_t *out; uint32_t n; const float *M; uint32_t pad[2];
    float h[8];                       /* a0 a1 a2 b0 b1 b2 cullsign Q, in and out */
} vu1n_p2_t;
#define P2DECL(v) int vu1n_p2_##v(vu1n_p2_t *a); int vu1n_p2f_##v(vu1n_p2_t *a);
P2DECL(P) P2DECL(PI) P2DECL(L) P2DECL(LI) P2DECL(S2) P2DECL(S1)
typedef struct { const float *K; const float *nrm; dc_vq_t *out; uint32_t n; } vu1n_p3_t;
int vu1n_p3_L(vu1n_p3_t *a); int vu1n_p3_LI(vu1n_p3_t *a); int vu1n_p3_S(vu1n_p3_t *a);
#if DC_VU1N_FTRV
#define P2FN(v) vu1n_p2f_##v
#else
#define P2FN(v) vu1n_p2_##v
#endif
#endif

/* fl: K_*; first / cont: batch entry pcs (the TPC after the MSCAL 0 init / after a batch's E-bit delay slot) */
AI int batch(dc_vu1_t *v, uint32_t pc, const uint32_t first, const uint32_t cont, const int fl) {
    if (pc != first && pc != cont) return 0;
    dc_vq_t *m = v->mem;
    const uint32_t top = v->tops & 0x3FF;
    if (top + 192 + NV_MAX > 1024) return 1;
    const uint32_t n = m[top].u[0] & 0xFFFF, hw = m[top].u[3] & 0xFFFF;
    if (n - 1 >= NV_MAX || hw != ((n * 208) & 0xFFFF)) return 1;   /* hw = n * 208: "every vertex inside" sum */
    const int skin = fl & (K_SKIN2 | K_SKIN1);
    const float *f16 = pc == cont ? m[v->vi[6] & 0x3FF].f : v->vf[16];  /* cont entry: LQ VF16 in the branch delay slot */
    const float *f17 = v->vf[17], *f18 = v->vf[18];
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3], h0 = f17[0], h1 = f17[1], h3 = f17[3];
    float cs = f16[2];
    if (!(gb_ok(g0) && gb_ok(g1) && gb_ok(g3) && gb_ok(h0) && gb_ok(h1) && gb_ok(h3))) return 1;
    if (v->vf[0][3] != 1.0f) return 1;
    const float capc = f18[1], capa = f18[2];                     /* colour clamps: FTOI0 of [0, cap] needs cap < 2^31 */
    if (!(fl & K_PRELIT) && !(capc < 1073741824.0f && capa < 1073741824.0f)) return 1;
    float a0 = v->vf[28][0], a1 = v->vf[28][1], a2 = v->vf[28][2];    /* cull history: VF28 = previous screen xyz, */
    float b0 = v->vf[29][0], b1 = v->vf[29][1], b2 = v->vf[29][2];    /* VF29 = the one before */
    const dc_vq_t *in = &m[top + 2];
    float sp[skin ? NV_MAX : 1][3], sn[skin ? NV_MAX : 1][3];    /* skinned position, normalised normal */
    if (skin) {                       /* pass 1: skin (the program rewrites the batch in place; here into sp / sn) */
        for (uint32_t i = 0; i < n; i++) {
            float P[3], N[3];
            if (!skin_v(m, &in[3 * i], fl, P, N)) return 1;
            float l2 = N[0] * N[0]; l2 = l2 + N[1] * N[1]; l2 = l2 + N[2] * N[2];
            const float qn = rcp(vsqrt(fabsf(l2)));
            sp[i][0] = P[0]; sp[i][1] = P[1]; sp[i][2] = P[2];
            sn[i][0] = N[0] * qn; sn[i][1] = N[1] * qn; sn[i][2] = N[2] * qn;
            if (i == n - 1) {         /* registers the skin pass leaves for the first two cull tests */
                if (fl & K_SKIN2) { a0 = l2; a1 = N[1] * N[1]; a2 = N[2] * N[2]; b0 = sn[i][0]; b1 = sn[i][1]; b2 = sn[i][2]; }
                else { b0 = N[0]; b1 = N[1]; b2 = N[2]; }
            }
        }
    }
    dc_vq_t *const o0 = &m[top + 113];                            /* vertex i: ST o0[3i], RGBAQ o0[3i+1], XYZF2 o0[3i+2] */
    cpq(&m[top + 112], &m[top + 1]);                              /* GIF tag */
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    {   /* pass 2 (assembly): constants in the order the loop reads them */
        const float *M = v->vf[1];
        const float *f24 = skin ? m[218].f : v->vf[24], *f25 = skin ? m[219].f : v->vf[25];
        const float *f26 = skin ? m[730].f : v->vf[26], *f27 = skin ? m[731].f : v->vf[27];
        float K[42] __attribute__((aligned(32)));
        K[0] = 0.000244140625f; K[1] = vu_u2f(VU_MAXF_BITS);
#if !DC_VU1N_FTRV
        for (int i = 0; i < 4; i++) { K[2 + 4 * i] = M[i]; K[3 + 4 * i] = M[4 + i]; K[4 + 4 * i] = M[8 + i]; K[5 + 4 * i] = M[12 + i]; }
#endif
        K[18] = FMIN_N; K[19] = f25[0]; K[20] = f24[0]; K[21] = f25[1]; K[22] = f24[1];
        K[23] = f26[0]; K[24] = f27[0]; K[25] = f26[1]; K[26] = f27[1]; K[27] = f26[3];
        K[28] = g0; K[29] = h0; K[30] = g1; K[31] = h1; K[32] = g3; K[33] = h3;
        K[34] = f26[2]; K[35] = f27[2]; K[36] = f25[3]; K[37] = f24[3]; K[38] = 255.0f; K[39] = 16.0f; K[40] = FMIN_N;
        K[41] = 2147483648.0f;
        vu1n_p2_t a __attribute__((aligned(8))) = { K, in, skin ? &sp[0][0] : 0, o0, n, M, { 0, 0 }, { a0, a1, a2, b0, b1, b2, cs, v->q } };
        const int r = (fl & K_SKIN2) ? P2FN(S2)(&a) : (fl & K_SKIN1) ? P2FN(S1)(&a)
                    : (fl & K_PRELIT) ? ((fl & K_ITOF_UV) ? P2FN(PI)(&a) : P2FN(P)(&a))
                    : ((fl & K_ITOF_UV) ? P2FN(LI)(&a) : P2FN(L)(&a));
        if (r) return 1;                                          /* guard band: translated program (clipper) */
        a0 = a.h[0]; a1 = a.h[1]; a2 = a.h[2]; b0 = a.h[3]; b1 = a.h[4]; b2 = a.h[5]; cs = a.h[6]; v->q = a.h[7];
    }
#else
    {   /* pass 2: clip = MVP * (pos, 1), Q, ST, screen, guard band, fog, backface, XYZF2 (+ prelit colour) */
        const float *M = v->vf[1];                                /* MVP columns, 16 consecutive floats */
        const float *f24 = skin ? m[218].f : v->vf[24], *f25 = skin ? m[219].f : v->vf[25];
        const float *f26 = skin ? m[730].f : v->vf[26], *f27 = skin ? m[731].f : v->vf[27];
        float q = v->q;
        dc_vq_t *o = o0;
        for (uint32_t i = 0; i < n; i++, o += 3) {
            const dc_vq_t *p = &in[3 * i];
            float px, py, pz;
            if (skin) { px = sp[i][0]; py = sp[i][1]; pz = sp[i][2]; }
            else { px = p[0].f[0]; py = p[0].f[1]; pz = p[0].f[2]; }
            /* ((M0 x + M1 y) + M2 z) + M3 (times VF0.w = 1) per lane */
            const float c0 = ((M[0] * px + M[4] * py) + M[8] * pz) + M[12];
            const float c1 = ((M[1] * px + M[5] * py) + M[9] * pz) + M[13];
            const float c2 = ((M[2] * px + M[6] * py) + M[10] * pz) + M[14];
            const float c3 = ((M[3] * px + M[7] * py) + M[11] * pz) + M[15];
            q = rcp(c3);
            float u = p[2].f[0], t = p[2].f[1];
            if (fl & K_ITOF_UV) { u = itof12(u); t = itof12(t); }
            o[0].f[0] = (u * f25[0] + f24[0]) * q; o[0].f[1] = (t * f25[1] + f24[1]) * q; o[0].f[2] = q;
            o[0].u[3] = (fl & K_SKIN2) ? 0x3F800000u : p[2].u[3];   /* the 2-bone pass rewrites uv as (u, v, -, 1) */
            if (fl & K_PRELIT) cpq(&o[1], &p[1]);
            /* screen; guard band (the program: sign flags of VF16 - s and s - VF17 on x, y, w; all set = inside) */
            const float x = c0 * f26[0] * q + f27[0], y = c1 * f26[1] * q + f27[1], w = c3 * f26[3];
            if (!(g0 < x && g1 < y && g3 < w && x < h0 && y < h1 && w < h3)) return 1;   /* clipper: translated program */
            const float z = c2 * f26[2] * q + f27[2];
            const float fog = vmin(vmax(f24[3] + f25[3] * q, 0.0f), 255.0f);
            /* backface: MAC Z/S of cross.z * cullsign; neither set (positive normal) -> ADC */
            cs = -cs;
            float cz = (a0 - b0) * (y - b1); cz = cz - (x - b0) * (a1 - b1);
            uint32_t w3 = (uint32_t)(int32_t)(fog * 16.0f);
            if (cz * cs >= FMIN_N) w3 |= 0x8000;
            o[2].u[0] = (uint32_t)(int32_t)(x * 16.0f); o[2].u[1] = (uint32_t)(int32_t)(y * 16.0f);
            o[2].u[2] = vu_f2u(vu_ftoi(z, 16.0f)); o[2].u[3] = w3;
            b0 = a0; b1 = a1; b2 = a2; a0 = x; a1 = y; a2 = z;
        }
        v->q = q;
    }
#endif
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    if (!(fl & K_PRELIT)) {           /* pass 3 (assembly) */
        const float *L = skin ? m[1016].f : v->vf[5], *C = v->vf[9];
        float K[35] __attribute__((aligned(32)));
        K[0] = 0.000244140625f; K[1] = capc; K[2] = capa;
        for (int i = 0; i < 4; i++)
            for (int k = 0; k < 4; k++) { K[3 + 4 * i + k] = L[4 * k + i]; K[19 + 4 * i + k] = C[4 * k + i]; }
        vu1n_p3_t a = { K, skin ? &sn[0][0] : in[1].f, o0 + 1, n };
        if (skin) vu1n_p3_S(&a); else if (fl & K_ITOF_N) vu1n_p3_LI(&a); else vu1n_p3_L(&a);
    }
#else
    if (!(fl & K_PRELIT)) {           /* pass 3: colour = clamp(C (VF9-12) * max(L * (n, 1), 0)) */
        const float *L = skin ? m[1016].f : v->vf[5];
        const float *C = v->vf[9];
        dc_vq_t *o = o0 + 1;
        for (uint32_t i = 0; i < n; i++, o += 3) {
            float nx, ny, nz;
            if (skin) { nx = sn[i][0]; ny = sn[i][1]; nz = sn[i][2]; }
            else { const float *pn = in[3 * i + 1].f; nx = pn[0]; ny = pn[1]; nz = pn[2]; }
            if (fl & K_ITOF_N) { nx = itof12(nx); ny = itof12(ny); nz = itof12(nz); }
            const float l0 = vmax(((L[0] * nx + L[4] * ny) + L[8] * nz) + L[12], 0.0f);
            const float l1 = vmax(((L[1] * nx + L[5] * ny) + L[9] * nz) + L[13], 0.0f);
            const float l2 = vmax(((L[2] * nx + L[6] * ny) + L[10] * nz) + L[14], 0.0f);
            const float l3 = vmax(((L[3] * nx + L[7] * ny) + L[11] * nz) + L[15], 0.0f);
            const float k0 = ((C[0] * l0 + C[4] * l1) + C[8] * l2) + C[12] * l3;
            const float k1 = ((C[1] * l0 + C[5] * l1) + C[9] * l2) + C[13] * l3;
            const float k2 = ((C[2] * l0 + C[6] * l1) + C[10] * l2) + C[14] * l3;
            const float k3 = ((C[3] * l0 + C[7] * l1) + C[11] * l2) + C[15] * l3;
            o->u[0] = (uint32_t)(int32_t)vmax(vmin(k0, capc), 0.0f);
            o->u[1] = (uint32_t)(int32_t)vmax(vmin(k1, capc), 0.0f);
            o->u[2] = (uint32_t)(int32_t)vmax(vmin(k2, capc), 0.0f);
            o->u[3] = (uint32_t)(int32_t)vmax(vmin(k3, capa), 0.0f);
        }
    }
#endif
    dc_vu1_xgkick(v, top + 112);
    /* registers the program leaves that later runs read */
    v->vf[16][0] = g0; v->vf[16][1] = g1; v->vf[16][2] = cs; v->vf[16][3] = g3;
    v->vf[28][0] = a0; v->vf[28][1] = a1; v->vf[28][2] = a2;
    v->vf[29][0] = b0; v->vf[29][1] = b1; v->vf[29][2] = b2;
    v->i = vu_u2f(0x437F0000u);
    v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF;
    v->tpc = cont;
    return -1;
}

static int n_d8dd38e2(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, 24, 96, K_PRELIT); }
static int n_c7a466da(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, 24, 96, K_PRELIT | K_ITOF_UV); }
static int n_41493c4e(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, 34, 110, 0); }
static int n_5914e443(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, 34, 112, K_ITOF_UV | K_ITOF_N); }
static int n_51e3322a(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, 33, 196, K_SKIN2); }
static int n_3c86d23c(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, 33, 170, K_SKIN1); }

const dc_vu1n_t dc_vu1_natives[] = {   /* sorted by key */
    { 0x3c86d23cu, n_3c86d23c }, { 0x41493c4eu, n_41493c4e }, { 0x51e3322au, n_51e3322a },
    { 0x5914e443u, n_5914e443 }, { 0xc7a466dau, n_c7a466da }, { 0xd8dd38e2u, n_d8dd38e2 },
};
const unsigned dc_vu1_nnatives = sizeof dc_vu1_natives / sizeof dc_vu1_natives[0];
#endif
