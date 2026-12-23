/* Native SH-4 kernels for the VU1 mesh programs the game's Ninja draw uses (docs/VU1.md "Native kernels").
 *
 * dc_vu1_run() calls a kernel instead of the translated chunk when an MSCNT starts one of these programs at its batch
 * entry (dc_vu1.c, DC_VU1_NATIVE).  A kernel reads the same inputs as the program (the VU registers the program's
 * MSCAL 0 init loaded, the constants it reloads from VU memory, the UNPACKed batch at TOP) and writes the same GIF
 * packet into VU memory (TOP+112: tag copy + ST / RGBAQ / XYZF2 per vertex), then XGKICKs it; it also leaves the
 * registers the next batch reads (the cull history VF28/VF29, VF16, Q, I, VI6, VI7, TPC).  The skinned programs'
 * in-place vertex rewrite and the clipper's clip-space array (TOP+192) are not written: nothing but the program and
 * its clipper reads them.
 * A batch with a vertex outside the guard band takes the library path (lib_path below): the batch in C, then the
 * library at micro 1024 (trivial accept / reject per triangle, the clipper) as the program's JALR runs it.
 * A batch shape or constant the kernels do not cover (vertex count, header, bone rows wrapping VU memory, guard band /
 * colour clamp outside the ranges the fast conversions assume) returns 1 before any state the translated program reads
 * changed, and dc_vu1_run runs the translated program for that batch.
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
#include "../pvr/dc_stats.h"
#include <stdio.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_vu1_rt.h"
#include "dc_nnmesh.h"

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
AI float rcpb(float b) {          /* rcp without a branch (the division always runs: FPSCR enables are 0) */
    const float q = 1.0f / b;
    uint32_t s = -(uint32_t)(fabsf(b) < FMIN_N);
    __asm__("" : "+r"(s));
    return vu_u2f((vu_f2u(q) & ~s) | (((vu_f2u(b) & 0x80000000u) | VU_MAXF_BITS) & s));
}
/* guard band limit usable with a direct compare: g - s < 0 <=> g < s when g is +0 or |g| >= 2^-100 (the difference of
 * two such floats is never a flushed denormal); |g| <= 2^26 keeps s * 16 inside int32 (FTOI4 needs no saturation) */
AI int gb_ok(float g) {
    const float a = fabsf(g);
    return a <= 67108864.0f && (a >= 7.88860905e-31f || vu_f2u(g) == 0u);   /* -0: -0 - (+0) = -0 sets S, the compare not */
}
AI uint32_t gb_okb(const float g) {   /* gb_ok on the bits, no branch: |g| <= 2^26 (NaN above), |g| >= 2^-100 or g = +0 */
    const uint32_t u = vu_f2u(g), a = u & 0x7FFFFFFFu;
    return (a <= 0x4C800000u) & ((a >= 0x0D800000u) | (u == 0u));
}

/* skinned vertex: bone rows (51e3322a: M = A * (1 - pos.w) + B * pos.w, A = bone[uv.w], B = bone[uv.z]; 3c86d23c:
 * M = A = bone[pos.w]), then P = M * (pos, 1) (xyz: the program's P.w is never read) and the unnormalised N = M3x3 * n.
 * 32 bytes on SH-4, 8-byte aligned (assembly offsets: A 0, B 4, N 8, P 20; the assembly pass 2 stores N as FMOV.D
 * pairs and leaves P unwritten (lane 20 gets a dead value): it keeps P in registers; every C reader of P runs skin_c). */
typedef struct __attribute__((aligned(8))) { const float *A, *B; float N[3], P[3]; } skrec_t;
#ifdef DC_VU_SH4
typedef char skrec_size_check[sizeof(skrec_t) == 32 ? 1 : -1];
#endif
/* skin of one vertex from its record (C pass; the SH-4 assembly does the same operations in the same order) */
AI void skin_c(skrec_t *r, const dc_vq_t *p, const int fl, int want_p) {
    const float x = p[0].f[0], y = p[0].f[1], z = p[0].f[2], nx = p[1].f[0], ny = p[1].f[1], nz = p[1].f[2];
    const float *A = r->A, *B = r->B;
#pragma GCC unroll 3
    for (int i = 0; i < 3; i++) {
        float b0, b1, b2, b3;
        if (fl & K_SKIN2) {
            const float w = p[0].f[3], omw = 1.0f - w;
            b0 = A[i] * omw + B[i] * w; b1 = A[4 + i] * omw + B[4 + i] * w;
            b2 = A[8 + i] * omw + B[8 + i] * w; b3 = A[12 + i] * omw + B[12 + i] * w;
        } else { b0 = A[i]; b1 = A[4 + i]; b2 = A[8 + i]; b3 = A[12 + i]; }
        if (want_p) r->P[i] = ((b0 * x + b1 * y) + b2 * z) + b3;
        r->N[i] = (b0 * nx + b1 * ny) + b2 * nz;
    }
}
/* the program's normalisation: N * rcp(sqrt(|l2|)), l2 = (N0^2 + N1^2) + N2^2 */
AI float nrm_l2(const float *N) { float l2 = N[0] * N[0]; l2 = l2 + N[1] * N[1]; return l2 + N[2] * N[2]; }

/* SH-4: passes 2 and 3 in assembly (dc_vu1_native_sh4.c from tests/vu1/native_sh4.s), DC_VU1N_ASM=0 for the C passes;
 * DC_VU1N_FTRV=1: the pass-2 clip transform with FTRV (not bit-exact: docs/VU1.md "Native kernels") */
#if defined(DC_VU_SH4) && !defined(DC_VU1N_ASM)
#define DC_VU1N_ASM 1
#endif
#ifndef DC_VU1N_FTRV
#define DC_VU1N_FTRV 0
#endif
#if defined(DC_VU_SH4) && DC_VU1N_ASM
typedef struct {
    const float *K; const dc_vq_t *in; skrec_t *rec; dc_vq_t *out; uint32_t n; const float *M; uint32_t pad[2];
    float h[8];                       /* a0 a1 a2 b0 b1 b2 cullsign Q, in and out */
} vu1n_p2_t;
#define P2DECL(v) int vu1n_p2_##v(vu1n_p2_t *a); int vu1n_p2f_##v(vu1n_p2_t *a);
/* vu1n_p2_S2 / S1 (FMOV pairs; hardware faults on a misaligned pair, Flycast does not): K, in, rec and out must be 8-byte aligned */
P2DECL(P) P2DECL(PI) P2DECL(L) P2DECL(LI) P2DECL(S2) P2DECL(S1)
/* library mode (unskinned): pass2_c lib 1; returns the guard-band flag sum, the clip array at pad[0] */
uint32_t vu1n_p2l_P(vu1n_p2_t *a); uint32_t vu1n_p2l_PI(vu1n_p2_t *a); uint32_t vu1n_p2l_L(vu1n_p2_t *a); uint32_t vu1n_p2l_LI(vu1n_p2_t *a);
typedef struct { const float *K; const float *nrm; dc_vq_t *out; uint32_t n, a3; } vu1n_p3_t;
int vu1n_p3_L(vu1n_p3_t *a); int vu1n_p3_LI(vu1n_p3_t *a); int vu1n_p3_S(vu1n_p3_t *a);
int vu1n_p3k_L(vu1n_p3_t *a); int vu1n_p3k_LI(vu1n_p3_t *a); int vu1n_p3k_S(vu1n_p3_t *a);
/* batch_k's pass 3 into the compact records (out = the first record's C word, 32 B / record) */
int vu1n_p3v_L(vu1n_p3_t *a); int vu1n_p3v_LI(vu1n_p3_t *a); int vu1n_p3v_S(vu1n_p3_t *a);
/* vu1n_p3kv_S: K3 and the skin records 8-byte aligned (FMOV pairs; reads rec N[0..2] and P[0]) */
int vu1n_p3kv_L(vu1n_p3_t *a); int vu1n_p3kv_LI(vu1n_p3_t *a); int vu1n_p3kv_S(vu1n_p3_t *a);
#if DC_VU1N_FTRV
#define P2FN(v) vu1n_p2f_##v
#else
#define P2FN(v) vu1n_p2_##v
#endif
#endif
#if defined(DC_VU_SH4) && DC_VU1N_ASM && !DC_VU1N_FTRV
#define SKIN_IN_P2 1                      /* skin of each vertex inside the assembly pass 2 (XF bank) */
#else
#define SKIN_IN_P2 0
#endif

/* Constant cache: the pass-2 / pass-3 constants and the precheck result, reused while dc_vu1_kgen (dc_vu1.c: translated
 * runs, reset, EE access, UNPACK into 218-219 / 730-731 / 1008-1019; here: a packet over them) and the kernel are
 * unchanged.  The guard band's lower limits (VF16: the register, or the qword at VI6 on a cont entry) are read and
 * checked per batch into K2 29 / 31 / 33.
 * K2 (laid out for the assembly's FMOV.D pair loads: every pair at an 8-byte boundary, in the order pass 2 uses them):
 *     0 2^-12, 1 MAXF bits, 2 FMIN (Q), 3 -, 4-19 MVP in lane pairs (x y, then z w; per pair M0 M0' M1 M1' M2 M2' M3
 *     M3': K[4 + 8p + 2j + l] = coefficient j of lane 2p + l), 20 s25x, 21 s24x, 22 s25y, 23 s24y, 24 s26x, 25 s27x,
 *     26 s26y, 27 s27y, 28 s26w, 29 g0, 30 h0, 31 g1, 32 h1, 33 g3, 34 h3, 35 s26z, 36 s27z, 37 s25w, 38 s24w, 39 255,
 *     40 16, 41 FMIN, 42 2^31
 * K3: 0 2^-12, 1 cap rgb (VF18.y), 2 cap a (VF18.z), 3 FMIN, 4 MAXF, 5 -, 6-21 L, 22-37 C, each matrix laid out for
 *     the assembly's FMOV.D pair loads (K3P): lanes 0 and 1 interleaved per coefficient, then lane 2, then lane 3
 * k3: L lane 3 = (+-0, +-0, +-0, 1.0), C lane 3 = (+-0, +-0, +-0, c), c and the rgb lanes' C3 normal or zero (every lit
 *     batch of the game: the light matrix's ambient row, alpha from VF12.w): for any finite normal l3 = max(+-0 + 1.0, 0)
 *     = 1, C3 * l3 = C3 exactly, the alpha lane is (+-0 sums) + c, clamped as pass 3 clamps it: a3 = its FTOI0.  The
 *     assembly k3 variants use that (same values, fewer operations); inputs with exponent 255 are the documented VU
 *     difference either way (docs/VU1.md "Float"). */
#define K3P(i, k) ((i) < 2 ? 2 * (k) + (i) : 4 * (i) + (k))  /* K3 L / C block: coefficient k of lane i */
#define KL(i, k) (6 + K3P(i, k))
#define KC(i, k) (22 + K3P(i, k))
#define KMVP(i, j) (4 + 8 * ((i) >> 1) + 2 * (j) + ((i) & 1))   /* K2: coefficient j (x y z 1) of clip lane i */
static struct {
    float K2[43] __attribute__((aligned(32)));
    float K3[38] __attribute__((aligned(32)));
    uint32_t gen, key, a3; int ok, k3;
} kc = { .gen = ~0u };
static void kc_build(const dc_vu1_t *v, const int fl) {
    const dc_vq_t *m = v->mem;
    const int skin = fl & (K_SKIN2 | K_SKIN1);
    const float *f17 = v->vf[17], *f18 = v->vf[18], *M = v->vf[1];
    const float *f24 = skin ? m[218].f : v->vf[24], *f25 = skin ? m[219].f : v->vf[25];
    const float *f26 = skin ? m[730].f : v->vf[26], *f27 = skin ? m[731].f : v->vf[27];
    const float *L = skin ? m[1016].f : v->vf[5], *C = v->vf[9];
    float *K = kc.K2, *K3 = kc.K3;
    const float h0 = f17[0], h1 = f17[1], h3 = f17[3];
    const float capc = f18[1], capa = f18[2];                     /* colour clamps: FTOI0 of [0, cap] needs cap < 2^31 */
    kc.ok = gb_ok(h0) && gb_ok(h1) && gb_ok(h3) && v->vf[0][3] == 1.0f
            && ((fl & K_PRELIT) || (capc < 1073741824.0f && capa < 1073741824.0f));
    K[0] = 0.000244140625f; K[1] = vu_u2f(VU_MAXF_BITS);
    K[2] = FMIN_N; K[3] = 0.0f;
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) K[KMVP(i, j)] = M[4 * j + i];
    K[20] = f25[0]; K[21] = f24[0]; K[22] = f25[1]; K[23] = f24[1];
    K[24] = f26[0]; K[25] = f27[0]; K[26] = f26[1]; K[27] = f27[1]; K[28] = f26[3];
    K[30] = h0; K[32] = h1; K[34] = h3;
    K[35] = f26[2]; K[36] = f27[2]; K[37] = f25[3]; K[38] = f24[3]; K[39] = 255.0f; K[40] = 16.0f; K[41] = FMIN_N;
    K[42] = 2147483648.0f;
    K3[0] = 0.000244140625f; K3[1] = capc; K3[2] = capa; K3[3] = FMIN_N; K3[4] = vu_u2f(VU_MAXF_BITS); K3[5] = 0.0f;
    for (int i = 0; i < 4; i++)
        for (int k = 0; k < 4; k++) { K3[KL(i, k)] = L[4 * k + i]; K3[KC(i, k)] = C[4 * k + i]; }
    {
        uint32_t u[38];
        memcpy(u, K3, sizeof u);
#define K3_Z(i) (!(u[i] & 0x7FFFFFFFu))                            /* +-0 */
#define K3_NZ(i) (K3_Z(i) || (u[i] & 0x7F800000u))                 /* +-0 or normal (exponent 255: documented) */
        kc.k3 = K3_Z(KL(3, 0)) && K3_Z(KL(3, 1)) && K3_Z(KL(3, 2)) && u[KL(3, 3)] == 0x3F800000u
                && K3_NZ(KC(0, 3)) && K3_NZ(KC(1, 3)) && K3_NZ(KC(2, 3))
                && K3_Z(KC(3, 0)) && K3_Z(KC(3, 1)) && K3_Z(KC(3, 2)) && K3_NZ(KC(3, 3));
#undef K3_Z
#undef K3_NZ
#ifdef DC_VU1N_NOK3                                                 /* test builds: the general pass-3 variants */
        kc.k3 = 0;
#endif
        float a = K3[KC(3, 3)];                                        /* pass 3's alpha clamps: min cap a, max 0, FTOI0 */
        if (!(capa > a)) a = capa;
        if (!(a > 0.0f)) a = 0.0f;
        kc.a3 = kc.k3 ? (uint32_t)(int32_t)a : 0;
    }
}

#ifndef DC_VU1_TA
#define DC_VU1_TA 1
#endif
/* Off-target packets (gs_pvr.c: the draw state draws nothing, e.g. the silhouette pass's alpha-NEVER state): ta_offc
 * counts the packets the direct TA path consumed so; off_guess[k] (k = fl, 32 + two for the silhouette kernels): the
 * kernel's last batch was off-target, so the next one asks gs_pvr_vu_off before computing anything. */
static uint32_t ta_offc;
static uint8_t off_guess[34];
#if DC_VU1_TA
/* ---- direct TA path (dc_vu1_ta.h, docs/VU1.md "Direct TA path"): the batch's GIF packet converted into the TA pool
 * here instead of XGKICK -> dc_gs_gif_stream, when src/pvr/gs_pvr.c takes it (weak: not linked in host tests).
 * Everything below runs in the caller's FPSCR (dc_vu1_caller_fp), the parser's arithmetic environment. */
#include "dc_vu1_ta.h"
extern __typeof__(gs_pvr_vu_begin) gs_pvr_vu_begin __attribute__((weak));
extern __typeof__(gs_pvr_vu_off) gs_pvr_vu_off __attribute__((weak));
extern __typeof__(gs_pvr_vu_window) gs_pvr_vu_window __attribute__((weak));
extern __typeof__(gs_pvr_vu_grow) gs_pvr_vu_grow __attribute__((weak));
extern __typeof__(gs_pvr_vu_end) gs_pvr_vu_end __attribute__((weak));
extern __typeof__(gs_pvr_vu_end_iv) gs_pvr_vu_end_iv __attribute__((weak));
extern __typeof__(gs_pvr_vu_next) gs_pvr_vu_next __attribute__((weak));

#define TA_VTX 0xE0000000u        /* PVR_CMD_VERTEX */
#define TA_EOL 0xF0000000u        /* PVR_CMD_VERTEX_EOL */
#define TA_ZMIN 1e-8f             /* gs_pvr ZMIN */
AI float ta_rq(float q) {         /* gs_pvr recip_q: 1/q by FSRRA(q * q), sign of q */
#ifdef DC_VU_SH4
    float x = q * q;
    if (!(x > 0.0f)) return 0.0f;
    __asm__("fsrra %0" : "+f"(x));
    return q < 0.0f ? -x : x;
#else
    return q != 0.0f ? 1.0f / q : 0.0f;
#endif
}
AI void ta_put(uint32_t *d, const uint32_t *e) {   /* one entry, first word by MOVCA.L (no line fetch) */
#ifdef DC_VU_SH4
    register uint32_t r0 __asm__("r0") = e[0];
    __asm__ __volatile__("movca.l r0,@%1" : : "z"(r0), "r"(d) : "memory");
#else
    d[0] = e[0];
#endif
    d[1] = e[1]; d[2] = e[2]; d[3] = e[3]; d[4] = e[4]; d[5] = e[5]; d[6] = e[6]; d[7] = e[7];
}
AI float ta_zf(const uint32_t *w) { return (float)(int32_t)(((w[10] >> 4) & 0xFFFFFF) >> 1) * 2.0f; }
/* GS vertex w (ST, RGBAQ, XYZF2 words) -> entry e (dc_vu1_ta.h) */
AI void ta_vert(const dc_vu1_ta_t *k, const uint32_t *w, uint32_t *e) {
    const float fx = ((float)(int32_t)w[8] - k->ofx) * k->kx, fy = ((float)(int32_t)w[9] - k->ofy) * k->ky;   /* whole words */
    float fu, fv, z;
    if (k->mode) {
        const float q = vu_u2f(w[2]), rq = ta_rq(q);
        fu = __builtin_fmaf(k->ua, vu_u2f(w[0]) * rq, k->ub); fv = __builtin_fmaf(k->va, vu_u2f(w[1]) * rq, k->vb);
        z = q > TA_ZMIN ? q : TA_ZMIN;
    } else {
        fu = k->fu0; fv = k->fv0;
        z = __builtin_fmaf(ta_zf(w) - k->zsub, k->zmul, k->zadd);
        if (!(z > TA_ZMIN)) z = TA_ZMIN;
    }
    const uint8_t *c8 = k->c8;
    e[0] = TA_VTX; e[1] = vu_f2u(fx); e[2] = vu_f2u(fy); e[3] = vu_f2u(z); e[4] = vu_f2u(fu); e[5] = vu_f2u(fv);
    e[6] = ((uint32_t)k->alut[w[7] & 255] << 24) | k->rgbor | ((uint32_t)c8[w[4] & 255] << 16) | ((uint32_t)c8[w[5] & 255] << 8) | c8[w[6] & 255];
    e[7] = ((255u - ((w[11] >> 4) & 255)) << 24) & k->fogmask;
}
/* The strip rules of dc_vu1_ta.h by GS vertex index: the prefix before a drawn vertex i is always (i - 2, i - 1) (the
 * strip's first two vertices, or the restart prefix after an ADC: copy of the previous entry = vertex i - 2), and
 * pre == 3 at i exactly when i - 1 >= 2 was drawn.  So: drawn i after a drawn i - 1: entry i; drawn i otherwise
 * (a strip starts): entries i - 2, i - 1, i; ADC i after a drawn i - 1: EOL on the previous entry; anything else
 * writes nothing.  A strip packet is thus runs of drawn vertices a..b (a = 2 or after an ADC): entries a - 2 .. b,
 * EOL on b when an ADC vertex follows (dc_vu1n_ta_conv). */
#define TA_ADC(w) (((w)[11] >> 15) & 1)
/* triangle fan (k->fan: the clipper's polygon packet): per drawn vertex i >= 2 the triangle (v0, v[i-1], v[i]) as one
 * 3-entry strip, EOL on its last entry (the parser's vertex_kick case 5 / emit_tri); each vertex converted once
 * (ta_vert depends on the words only) */
static void ta_fan(dc_vu1_ta_t *k, const uint32_t *g, const uint32_t n) {
    uint32_t e[3][8] __attribute__((aligned(8)));
    uint32_t *d = k->d, *dend = k->dend, *ep = e[1], *ec = e[2], nput = 0;
    int have = 0;                                   /* ep holds v[i-1] */
    ta_vert(k, g, e[0]);
    for (uint32_t i = 2; i < n; i++) {
        const uint32_t *w = g + 12 * i;
        if (TA_ADC(w)) { have = 0; continue; }
        if (!have) ta_vert(k, w - 12, ep);
        ta_vert(k, w, ec);
        const uint32_t *const t[3] = { e[0], ep, ec };
        for (int j = 0; j < 3; j++) {
            if (d == dend) { k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend; }
            ta_put(d, t[j]); d += 8;
        }
        d[-8] = TA_EOL;
        nput += 3;
        uint32_t *const x = ep; ep = ec; ec = x; have = 1;
    }
    k->d = d; k->nput += nput; k->ntri += k->ndraw; k->nvtx += n; k->pre = 0; k->last = NULL;   /* sums over a batch */
}
/* ---- strip packets from compact records (dc_vu1_ta.h DC_IV_*): ta_ivert = ta_vert on a record */
#define IV_ADC(v) (((v)[DC_IV_F] >> 15) & 1)
AI void ta_ivert(const dc_vu1_ta_t *k, const uint32_t *v, uint32_t *e) {
    const float fx = ((float)(int32_t)v[DC_IV_X] - k->ofx) * k->kx, fy = ((float)(int32_t)v[DC_IV_Y] - k->ofy) * k->ky;
    float fu, fv, z;
    if (k->mode) {
        const float q = vu_u2f(v[DC_IV_Q]), rq = ta_rq(q);
        fu = __builtin_fmaf(k->ua, vu_u2f(v[DC_IV_S]) * rq, k->ub); fv = __builtin_fmaf(k->va, vu_u2f(v[DC_IV_T]) * rq, k->vb);
        z = q > TA_ZMIN ? q : TA_ZMIN;
    } else {
        const uint32_t zw = v[DC_IV_Z];
        fu = k->fu0; fv = k->fv0;
        z = __builtin_fmaf((float)(int32_t)(((zw >> 4) & 0xFFFFFF) >> 1) * 2.0f - k->zsub, k->zmul, k->zadd);
        if (!(z > TA_ZMIN)) z = TA_ZMIN;
    }
    const uint8_t *c8 = k->c8;
    const uint32_t c = v[DC_IV_C];
    e[0] = TA_VTX; e[1] = vu_f2u(fx); e[2] = vu_f2u(fy); e[3] = vu_f2u(z); e[4] = vu_f2u(fu); e[5] = vu_f2u(fv);
    e[6] = ((uint32_t)k->alut[c >> 24] << 24) | k->rgbor | ((uint32_t)c8[c & 255] << 16) | ((uint32_t)c8[(c >> 8) & 255] << 8) | c8[(c >> 16) & 255];
    e[7] = ((255u - ((v[DC_IV_F] >> 4) & 255)) << 24) & k->fogmask;
}
/* m >= 1 records -> m entries at d (no strip logic, d has room) */
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* native_sh4.s: s = modes 1/2 (STQ), z = mode 0.  Colour by c8[i] = min(2 i, 255) (gs_pvr.c c8lut, checked once per
 * table) and alut = c8 or a constant table (gs_pvr.c alut_k, memset; alut[0]): ta_iv_fn, else the C loop */
void vu1n_ta_iv_s(const dc_vu1_ta_t *k, const uint32_t *v, uint32_t m, uint32_t *d);
void vu1n_ta_iv_z(const dc_vu1_ta_t *k, const uint32_t *v, uint32_t m, uint32_t *d);
#include <stddef.h>
typedef char ta_off_check[(offsetof(dc_vu1_ta_t, kx) == 8 && offsetof(dc_vu1_ta_t, ua) == 24 && offsetof(dc_vu1_ta_t, fu0) == 40
                           && offsetof(dc_vu1_ta_t, zadd) == 56 && offsetof(dc_vu1_ta_t, fogmask) == 60
                           && offsetof(dc_vu1_ta_t, alut) == 68 && offsetof(dc_vu1_ta_t, c8) == 72) ? 1 : -1];
#endif
static void ta_iv_lin(const dc_vu1_ta_t *k, const uint32_t *v, uint32_t m, uint32_t *d) {
    for (; m; m--, v += 8, d += 8) { uint32_t e[8] __attribute__((aligned(8))); ta_ivert(k, v, e); ta_put(d, e); }
}
typedef void (*ta_lin_fn)(const dc_vu1_ta_t *, const uint32_t *, uint32_t, uint32_t *);
#if defined(DC_VU1N_XYCHECK) && defined(DC_VU_SH4) && DC_VU1N_ASM
uint32_t dc_vu1n_tack[2];         /* tests: entries the assembly wrote, compared with ta_ivert; differing */
static void ta_iv_chk(const dc_vu1_ta_t *k, const uint32_t *v, uint32_t m, const uint32_t *d) {
    for (; m; m--, v += 8, d += 8) {
        uint32_t e[8];
        ta_ivert(k, v, e);
        dc_vu1n_tack[0]++;
        if (memcmp(e, d, sizeof e)) dc_vu1n_tack[1]++;
    }
}
#endif
/* cnt >= 1 records from v, one entry each, the pool grown at a chunk end (as ta_put_vert) */
static void ta_iv_seq(dc_vu1_ta_t *k, const uint32_t *v, uint32_t cnt, const ta_lin_fn fn) {
    uint32_t *d = k->d;
    k->nput += cnt;
    for (;;) {
        if (d == k->dend) { k->d = d; d = gs_pvr_vu_grow(k); }
        uint32_t m = (uint32_t)(k->dend - d) / 8;
        if (m > cnt) m = cnt;
        fn(k, v, m, d);
#if defined(DC_VU1N_XYCHECK) && defined(DC_VU_SH4) && DC_VU1N_ASM
        if (fn != ta_iv_lin) ta_iv_chk(k, v, m, d);
#endif
        d += 8 * m; cnt -= m;
        if (!cnt) break;
        v += 8 * m;
    }
    k->d = d; k->last = d - 8;
}
#if defined(DC_VU_SH4) && DC_VU1N_ASM
static const uint8_t *ta_c8ok;    /* a c8 table checked against min(2 i, 255) */
static ta_lin_fn ta_iv_fn(const dc_vu1_ta_t *k) {
    const uint8_t *const c8 = k->c8, *const al = k->alut;
    if (c8 != ta_c8ok) {
        for (int i = 0; i < 256; i++) if (c8[i] != (i >= 128 ? 255 : 2 * i)) return ta_iv_lin;
        ta_c8ok = c8;
    }
    if (al != c8 && al[0] != al[255]) return ta_iv_lin;   /* neither c8 nor gs_pvr.c's constant table (fix_a) */
    return k->mode ? vu1n_ta_iv_s : vu1n_ta_iv_z;
}
#else
#define ta_iv_fn(k) ta_iv_lin
#endif
/* The unsent prefix of a packet whose last vertex is ADC (pre == 2: entries of its last two vertices) is read only by
 * gs_pvr_vu_end.  A packet that leaves the strip batch open (lazy: k == &fb_k) keeps the two records instead of
 * converting them (fb_pv, fb_pfx); fb_end converts them with fb_k's constants (a batch's are fixed) if that packet is
 * still the batch's last, in the caller's FPSCR as the packet itself was (dc_vu1_caller_fp / dc_vu1_fp_same).  Most
 * are never converted: the next joined packet replaces pre / pfx. */
static uint32_t fb_pv[16] __attribute__((aligned(8)));
static uint32_t fb_pfx;
dc_vu1n_bfp_t dc_vu1n_bfp;            /* bf_join (dc_strip.c's too) */
#define bfp dc_vu1n_bfp
#define bf_flush dc_vu1n_bf_flush
AI void ta_runs(dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n, uint32_t i, const ta_lin_fn fn) {   /* from vertex i >= 2 */
    while (i < n) {                              /* drawn vertices a..i-1 (after an ADC or from 2): entries a-2..i-1, */
        if (IV_ADC(iv + 8 * i)) { i++; continue; }   /* EOL on the last when an ADC vertex follows */
        const uint32_t a = i;
        while (++i < n && !IV_ADC(iv + 8 * i)) {}
        ta_iv_seq(k, iv + 8 * (a - 2), i - a + 2, fn);
        if (i < n) k->last[0] = TA_EOL;
    }
}
AI void ta_conv_tail(dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n, const int lazy);
AI void ta_conv_f(dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n, const int sum, const int lazy, const ta_lin_fn fn) {
    k->last = NULL;
    if (!sum) { k->nput = 0; k->ntri = 0; }
    if (n >= 3 && k->ndraw == n - 2) ta_iv_seq(k, iv, n, fn);   /* no ADC from vertex 2 on: one strip */
    else if (k->ndraw) ta_runs(k, iv, n, 2, fn);   /* (ndraw 0: every vertex from 2 on is ADC, no entry) */
    ta_conv_tail(k, iv, n, lazy);
}
AI void ta_conv(dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n, const int sum, const int lazy) {
    ta_conv_f(k, iv, n, sum, lazy, ta_iv_fn(k));
}
AI void ta_conv_tail(dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n, const int lazy) {   /* ntri, pre, the unsent prefix */
    k->ntri += k->ndraw;
    const uint32_t *const v = iv + 8 * (n - 2);
    if (!IV_ADC(v + 8)) { k->pre = 3; if (lazy) fb_pfx = 0; return; }
    k->pre = 2;
    if (lazy) {
        for (int i = 0; i < 16; i += 4) { const uint32_t a = v[i], b = v[i + 1], c = v[i + 2], d = v[i + 3]; fb_pv[i] = a; fb_pv[i + 1] = b; fb_pv[i + 2] = c; fb_pv[i + 3] = d; }
        fb_pfx = 1;
    } else { ta_ivert(k, v, k->pfx[0]); ta_ivert(k, v + 8, k->pfx[1]); }   /* unsent prefix */
}
void dc_vu1n_ta_conv(dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n, const int sum) { ta_conv(k, iv, n, sum, 0); }
/* the open fan batch (lib_emit: the clipper's polygons, DC_VU1_TA_BATCH): fb_k holds the running pool pointer and
 * sums; fb_g / fb_n the last packet (still in VU memory at the close: pieces and fans alternate two buffers) */
dc_vu1_ta_t dc_vu1n_fb_k __attribute__((aligned(32)));   /* (dc_vu1.h: dc_strip.c writes through it) */
#define fb_k dc_vu1n_fb_k
const uint32_t *dc_vu1n_fb_g;         /* (dc_strip.c writes them too) */
#define fb_g dc_vu1n_fb_g
uint32_t dc_vu1n_fb_gen;            /* bumped when a batch opens: fb_k's conversion constants are new (dc_vu1.h) */
#if DC_VU1_TA_SBATCH
#define fb_open dc_vu1_ta_sopen
volatile uint32_t dc_vu1_ta_sopen;
#else
static uint32_t fb_open;
#endif
uint32_t dc_vu1n_fb_n;
#define fb_n dc_vu1n_fb_n
#if DC_VU1_TA_SBATCH
/* The last vertex of a strip batch's last packet, for gs_pvr_vu_end (it reads ST / Q, the RGBA bytes and FOG of that
 * vertex).  fb_keep copies its 12 GIF words (packets given as GIF words); fb_keep_iv keeps a compact packet's last
 * record in fb_pv + 8 (8 words; already there when the packet's prefix was kept: pre == 2) and fb_end gives it to
 * gs_pvr_vu_end_iv (fb_g NULL). */
uint32_t dc_vu1n_fb_last[12] __attribute__((aligned(8)));
#define fb_last dc_vu1n_fb_last
AI void fb_keep_iv(const dc_vu1_ta_t *k, const uint32_t *iv, const uint32_t n) {
    if (k->pre != 2) {
        const uint32_t *v = iv + 8 * (n - 1);
        const uint32_t a = v[0], b = v[1], c = v[2], d = v[3], e = v[4], f = v[5], g = v[6], h = v[7];
        fb_pv[8] = a; fb_pv[9] = b; fb_pv[10] = c; fb_pv[11] = d; fb_pv[12] = e; fb_pv[13] = f; fb_pv[14] = g; fb_pv[15] = h;
    }
    fb_g = NULL;
}
#endif
/* the batch stays open; a joined packet (sum) takes the batch's converter, asked once per batch (fb_k's tables are
 * begin's: a function of dc_vu1n_fb_gen, bumped after a begin's packet) */
static void ta_conv_fb(const uint32_t *iv, const uint32_t n, const int sum) {
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    static ta_lin_fn fn; static uint32_t fgen = ~0u;
    if (__builtin_expect((fgen != dc_vu1n_fb_gen) | !sum, 0)) { fn = ta_iv_fn(&fb_k); fgen = sum ? dc_vu1n_fb_gen : ~0u; }
    ta_conv_f(&fb_k, iv, n, sum, 1, fn);
#else
    ta_conv(&fb_k, iv, n, sum, 1);
#endif
}
static int fb_end(void *p) {
    (void)p; SP_T(t8);
    fb_open = 0;
    if (bfp.np) bf_flush();
    if (fb_pfx) {                                 /* ta_conv: the last packet's unsent prefix, if it still is the last */
        fb_pfx = 0;
        if (fb_k.pre == 2) { ta_ivert(&fb_k, fb_pv, fb_k.pfx[0]); ta_ivert(&fb_k, fb_pv + 8, fb_k.pfx[1]); }
    }
#if DC_VU1_TA_SBATCH
    if (!fb_g) gs_pvr_vu_end_iv(&fb_k, fb_pv + 8);   /* fb_keep_iv: the last vertex kept as its record */
    else
#endif
    gs_pvr_vu_end(&fb_k, fb_g, fb_n);
    SP_ACC(27, t8);
    return 0;
}
#if DC_VU1_TA_SBATCH
/* a strip batch may close after its last packet's VU buffer is reused: end reads only the last vertex's words, kept
 * here (gs_pvr_vu_end(k, copy, 1); pre / last / pfx are in fb_k) */
AI void fb_keep(const uint32_t *g, const uint32_t n) {    /* VU memory: the vertex is 16-byte aligned */
    const uint32_t *w = g + 12 * (n - 1);
    for (int i = 0; i < 12; i += 4) { const uint32_t a = w[i], b = w[i + 1], c = w[i + 2], d = w[i + 3]; fb_last[i] = a; fb_last[i + 1] = b; fb_last[i + 2] = c; fb_last[i + 3] = d; }
    fb_g = fb_last; fb_n = 1;
}
#endif
typedef struct { dc_vu1_ta_t *k; const uint32_t *tag, *g; uint32_t n, batch; } ta_arg_t;
/* Back-face census per VU1 program (dc_vu1_cur_prog): triangles of the packets reaching the TA path and how many the
 * program marked ADC (its backface test; 0 = draws both faces).  Printed by dc_vu1_report (VU1BF:). */
static struct { uint16_t s; uint32_t tri, adc; } bfc[24];
static unsigned bfc_n, bfc_j;
static __attribute__((noinline)) void bf_note_prog(uint32_t t, uint32_t a) {   /* another program than the last packet's */
    const unsigned s = dc_vu1_cur_prog;
    unsigned j;
    for (j = 0; j < bfc_n && bfc[j].s != s; j++) {}
    if (j == bfc_n) { if (bfc_n == 24) return; bfc[j].s = (uint16_t)s; bfc[j].tri = bfc[j].adc = 0; bfc_n++; }
    bfc_j = j;
    bfc[j].tri += t; bfc[j].adc += a;
}
AI void bf_note(uint32_t t, uint32_t a) {
#ifdef DC_NOSTATS
    (void)t; (void)a; return;
#endif
    DC_STAT(dc_vu1_stats.ta_tris += t; dc_vu1_stats.ta_adc += a);
    const unsigned j = bfc_j;
    if (__builtin_expect(j < bfc_n && bfc[j].s == dc_vu1_cur_prog, 1)) { bfc[j].tri += t; bfc[j].adc += a; }
    else bf_note_prog(t, a);
}
/* Fused joins (ta_iv_fuse*): the census and the xgkick / ta_direct / ta_tris / ta_adc counters of the packets joined
 * since the last flush are summed here (one program) and added at the batch's end, a program change or the report:
 * 3 loads and stores per packet instead of 12.  The counters lag by the open batch's joined packets until then. */
__attribute__((noinline)) void bf_flush(void) {
    if (bfp.np) {
        unsigned j;
        for (j = 0; j < bfc_n && bfc[j].s != bfp.prog; j++) {}
        if (j == bfc_n && bfc_n < 24) { bfc[j].s = (uint16_t)bfp.prog; bfc[j].tri = bfc[j].adc = 0; bfc_n++; }
        if (j < bfc_n) { bfc[j].tri += bfp.tri; bfc[j].adc += bfp.adc; }
        DC_STAT(dc_vu1_stats.ta_tris += bfp.tri; dc_vu1_stats.ta_adc += bfp.adc; dc_vu1_stats.xgkick += bfp.np; dc_vu1_stats.ta_direct += bfp.np);
        bfp.np = 0; bfp.tri = 0; bfp.adc = 0;
    }
    bfp.prog = dc_vu1_cur_prog;
}
/* the census is a report (VU1BF: dc_vu1n_bf_report): compiled out with the stats (DC_NOSTATS, dist) */
#ifndef DC_NOSTATS
AI void bf_join(uint32_t t, uint32_t a) {
    if (__builtin_expect(bfp.prog != dc_vu1_cur_prog, 0)) bf_flush();
    bfp.np++; bfp.tri += t; bfp.adc += a;
}
#else
#define bf_join(t, a) ((void)0)
#endif
void dc_vu1n_bf_report(void) {
    bf_flush();
    if (!bfc_n) return;
    printf("VU1BF:");
    for (unsigned j = 0; j < bfc_n; j++)
        printf(" %08lx %lu/%lu", (unsigned long)dc_vu1_progs[bfc[j].s].key, (unsigned long)bfc[j].adc, (unsigned long)bfc[j].tri);
    printf("\n");
}
uint32_t dc_vu1n_ivb[8 * DC_VU1N_IVMAX] __attribute__((aligned(32)));
/* depth-fit extremes (first vertex with the min / max Q > 0), drawn count, smallest A (the packet is final: passes 2 / 3
 * ran); iv: the compact records into dc_vu1n_ivb (dc_vu1_ta.h), each line allocated by MOVCA.L */
/* the depth-fit extremes over the vertices with Q > 0 (qb: Q's bits, pos: Q > 0 as the FPU compares it): the first
 * such vertex sets both, then the first strictly smaller / larger one.  Every Q compared here is > 0 (pos), and for
 * floats > 0 the order of the values is the unsigned order of their bits, so the compares are integer ones and the
 * updates selects (no branch; flycast: a block per branch, and a new extreme is common in strips). */
AI void scan_q(const uint32_t qb, const uint32_t pos, const uint32_t i, uint32_t *np, uint32_t *lo, uint32_t *hi,
               uint32_t *ilo, uint32_t *ihi) {
    const uint32_t first = (uint32_t)(*np == 0);
    uint32_t ul = (first | (uint32_t)(qb < *lo)) & pos, uh = (first | (uint32_t)(qb > *hi)) & pos;
    __asm__("" : "+r"(ul), "+r"(uh));
    const uint32_t ml = -ul, mh = -uh;
    *lo ^= (*lo ^ qb) & ml; *ilo ^= (*ilo ^ i) & ml;
    *hi ^= (*hi ^ qb) & mh; *ihi ^= (*ihi ^ i) & mh;
    *np += pos;
}
AI void ta_scan(dc_vu1_ta_t *k, const uint32_t *g, const uint32_t n, const int iv) {
    uint32_t npos = 0, ndraw = 0, ilo = 0, ihi = 0, amin = 255, qlob = 0, qhib = 0;
    uint32_t *o = dc_vu1n_ivb;
    for (uint32_t i = 0; i < n; i++, o += 8) {
        const uint32_t *w = g + 12 * i;
        const uint32_t av = w[7] & 255;
        if (iv) {
#ifdef DC_VU_SH4
            register uint32_t r0 __asm__("r0") = w[1];
            __asm__ __volatile__("movca.l %1,@%2" : "=m"(*(uint32_t (*)[8])o) : "z"(r0), "r"(o));
#else
            o[DC_IV_T] = w[1];
#endif
            o[DC_IV_Q] = w[2]; o[DC_IV_S] = w[0]; o[DC_IV_Z] = w[10]; o[DC_IV_X] = w[8]; o[DC_IV_Y] = w[9];
            uint8_t *const c = (uint8_t *)(o + DC_IV_C);   /* the low bytes (little-endian: C = R | G << 8 | ...) */
            c[0] = (uint8_t)w[4]; c[1] = (uint8_t)w[5]; c[2] = (uint8_t)w[6]; c[3] = (uint8_t)av; o[DC_IV_F] = w[11];
        }
        /* no branch per vertex (flycast: a block per branch): amin, ndraw, the count and the extremes as selects */
        uint32_t lt = (uint32_t)(av < amin);
        __asm__("" : "+r"(lt));
        amin ^= (amin ^ av) & -lt;
        const uint32_t qb = w[2];
        uint32_t pos = (uint32_t)(vu_u2f(qb) > 0.0f);
        __asm__("" : "+r"(pos));
        scan_q(qb, pos, i, &npos, &qlob, &qhib, &ilo, &ihi);
        ndraw += (uint32_t)(i >= 2) & ~(w[11] >> 15) & 1u;
    }
    k->npos = npos; k->ndraw = ndraw; k->amin = amin;
    if (npos) { k->qlo = vu_u2f(qlob); k->zlo = ta_zf(g + 12 * ilo); k->qhi = vu_u2f(qhib); k->zhi = ta_zf(g + 12 * ihi); }
}
/* GS coordinate range (hw-pvr 2026-12-21). The GS takes X / Y from bits 0-15 of the XYZF2 words; the program clips every
 * triangle to its guard band, so the PS2 never draws a vertex whose FTOI4 word has bits above them. The relaxed paths
 * (rx_on: lib_cull pieces, kick_relaxed, the TA first in the batch loop) sent such packets to the TA unclipped, the
 * whole word converted: screen x / y up to millions of pixels (TA stream check, tutorial stage: |x| 7.4e6). Flycast's GL
 * clips them; the CLX2 does not: its tile binning and span setup lose them to float range / precision, drawn as
 * one-scanline streaks beside the characters and a full-width tile-row band (console cc29e8dd). A packet with such a
 * vertex is refused (ta_run, dc_vu1n_ta_iv: 0 = not taken, nothing changed): every caller then clips as the program does (library path,
 * lib_redo, hand back to the translated program). Branch-free OR over the vertices. */
AI uint32_t g_gs_out(const uint32_t *g, uint32_t n) {   /* GIF packet words: XYZF2 X / Y at w[8] / w[9] */
    uint32_t o = 0;
    for (uint32_t i = 0; i < n; i++) o |= g[12 * i + 8] | g[12 * i + 9];
    return o >> 16;
}
AI uint32_t iv_gs_out(const uint32_t *iv, uint32_t n) {   /* compact records */
    uint32_t o = 0;
    for (uint32_t i = 0; i < n; i++) o |= iv[8 * i + DC_IV_X] | iv[8 * i + DC_IV_Y];
    return o >> 16;
}
static int ta_run(void *p) {      /* caller FPSCR: scan, begin, convert, end; 0 = not taken */
    const ta_arg_t *a = (const ta_arg_t *)p;
    dc_vu1_ta_t *k = a->k;
    const uint32_t n = a->n, *g = a->g;
    const uint32_t fo = fb_open;
    if (__builtin_expect(fo && !n, 0)) return 1;  /* NLOOP 0 (an empty clipper polygon): the parser skips the tag before
                                                   * PRE / PRIM (dc_gs_gif_stream), so it is a no-op inside the batch;
                                                   * fb_g / fb_n stay on the last packet with vertices */
    if (__builtin_expect(g_gs_out(g, n) != 0, 0)) return 0;   /* beyond the GS range: the caller clips */
    SP_T(t5);
    const int fan = ((a->tag[1] >> 15) & 7) == 5;  /* the tag's PRIM: a fan converts from the GIF words, a strip from */
    if (fan) ta_scan(k, g, n, 0);                 /* records built by the scan (dc_vu1n_ivb) */
    else if (__builtin_expect(n > DC_VU1N_IVMAX, 0)) return 0;   /* (not from VU1 memory) the XGKICK */
    else ta_scan(k, g, n, 1);
    if (n >= 3) bf_note(n - 2, n - 2 - k->ndraw);   /* census: triangles reaching the TA path, ADC-marked */
    const int sf = fan ? 19 : 0;                  /* stage profile: fans in stages 24-27 */
    (void)sf;
    SP_ACC(5 + sf, t5); SP_T(t6);
    if (__builtin_expect(fo, 0)) {                /* k == &fb_k: a batch-mode fan (other kicks close the batch first) */
        if (gs_pvr_vu_next(a->tag, k)) {
            SP_ACC(28, t6); SP_T(t7);
#if DC_VU1_TA_SBATCH
            if (!k->fan) { ta_conv_fb(dc_vu1n_ivb, n, 1); fb_keep(g, n); }   /* strip batch: pre / last / pfx this packet's, sums kept */
            else
#endif
            { ta_fan(k, g, n); fb_g = g; fb_n = n; }
            SP_ACC(7 + sf, t7);
            return 1;
        }
        fb_end(NULL);
    }
    k->fan = 0;                                   /* a gs_pvr.c without fans takes strips only and leaves it */
    {
        const int b = gs_pvr_vu_begin(a->tag, k);
        if (!b) return 0;
        if (b == 2) { ta_offc++; SP_ACC(6 + sf, t6); return 1; }   /* off-target: consumed, nothing to convert */
    }
    SP_ACC(6 + sf, t6); SP_T(t7);
    if (k->fan) {
        k->nput = 0; k->ntri = 0; k->nvtx = 0;
        ta_fan(k, g, n);
        if (a->batch && gs_pvr_vu_next) { fb_g = g; fb_n = n; fb_open = 1; dc_vu1n_fb_gen++; SP_ACC(7 + sf, t7); return 1; }
    } else {
#if DC_VU1_TA_SBATCH
        if (a->batch) { ta_conv_fb(dc_vu1n_ivb, n, 0); fb_keep(g, n); fb_open = 1; dc_vu1n_fb_gen++; SP_ACC(7 + sf, t7); return 1; }   /* end at the close */
#endif
        dc_vu1n_ta_conv(k, dc_vu1n_ivb, n, 0);
    }
    SP_ACC(7 + sf, t7); SP_T(t8);
    gs_pvr_vu_end(k, g, n);
    SP_ACC(8 + sf, t8);
    return 1;
}
typedef struct { const uint32_t *tag; float r[6]; } vwin_t;
static int win_fn(void *p) { vwin_t *q = p; return gs_pvr_vu_window(q->tag, q->r); }   /* caller FPSCR */
static int ta_off_fn(void *p) {   /* caller FPSCR: gs_pvr_vu_off(tag) */
    if (!gs_pvr_vu_off((const uint32_t *)p)) return 0;
    ta_offc++;
    return 1;
}
/* 1 = the packet at qword ta (tag, n vertices) went to the TA pool directly */
AI int ta_direct(dc_vu1_t *v, uint32_t ta, uint32_t n, uint32_t batch) {   /* inline: one copy per kick kind */
    dc_vu1_ta_t k __attribute__((aligned(32)));
    const ta_arg_t a = { batch ? &fb_k : &k, v->mem[ta].u, v->mem[ta + 1].u, n, batch };
    if (!dc_vu1_caller_fp(ta_run, (void *)&a)) return 0;
    DC_STAT(dc_vu1_stats.xgkick++; dc_vu1_stats.ta_direct++);
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    dc_vu1_prof_direct(n);
#endif
    return 1;
}
/* ---- the compact packet (dc_vu1.h): ta_run / ta_direct on dc_sd.c's records (dc_vu1_ta.h) instead of the GIF packet ---- */
AI float iv_zf(const uint32_t *e) { return (float)(int32_t)(((e[DC_IV_Z] >> 4) & 0xFFFFFF) >> 1) * 2.0f; }   /* ta_zf */
typedef struct { dc_vu1_ta_t *k; const uint32_t *tag, *iv; uint32_t n, batch; } ta_iv_arg_t;
/* ta_run (caller FPSCR) for a strip packet given as iv; tag + 4: its GIF packet with only the last vertex written
 * (begin's off-target answer, end and fb_keep read that one) */
static int ta_iv_run(void *p) {
    const ta_iv_arg_t *a = (const ta_iv_arg_t *)p;
    dc_vu1_ta_t *k = a->k;
    const uint32_t n = a->n, *iv = a->iv, *g = a->tag + 4;
    const uint32_t fo = fb_open;
    uint32_t npos = 0, ndraw = 0, ilo = 0, ihi = 0, amin = 255, qlob = 0, qhib = 0;
    for (uint32_t i = 0; i < n; i++) {               /* ta_scan's selects */
        const uint32_t *e = iv + 8 * i;
        const uint32_t av = e[DC_IV_C] >> 24;
        uint32_t lt = (uint32_t)(av < amin);
        __asm__("" : "+r"(lt));
        amin ^= (amin ^ av) & -lt;
        const uint32_t qb = e[DC_IV_Q];
        uint32_t pos = (uint32_t)(vu_u2f(qb) > 0.0f);
        __asm__("" : "+r"(pos));
        scan_q(qb, pos, i, &npos, &qlob, &qhib, &ilo, &ihi);
        ndraw += (uint32_t)(i >= 2) & (uint32_t)!IV_ADC(e);
    }
    k->npos = npos; k->ndraw = ndraw; k->amin = amin;
    bf_note(n - 2, n - 2 - ndraw);
    if (npos) { k->qlo = vu_u2f(qlob); k->zlo = iv_zf(iv + 8 * ilo); k->qhi = vu_u2f(qhib); k->zhi = iv_zf(iv + 8 * ihi); }
    if (__builtin_expect(fo, 0)) {   /* the open batch: a strip one (next joins only its own tag words, never a fan's) */
        if (gs_pvr_vu_next(a->tag, k)) {
#if DC_VU1_TA_SBATCH
            ta_conv_fb(iv, n, 1); fb_keep_iv(k, iv, n);
#endif
            return 1;
        }
        fb_end(NULL);
    }
    k->fan = 0;
    {
        const int b = gs_pvr_vu_begin(a->tag, k);
        if (!b) return 0;
        if (b == 2) { ta_offc++; return 1; }
    }
#if DC_VU1_TA_SBATCH
    if (a->batch) { ta_conv_fb(iv, n, 0); fb_keep_iv(k, iv, n); fb_open = 1; dc_vu1n_fb_gen++; return 1; }
#endif
    dc_vu1n_ta_conv(k, iv, n, 0);
    gs_pvr_vu_end(k, g, n);
    return 1;
}
#endif
/* dc_vu1.h: the compact packet as kick's direct TA attempt (ta_direct) */
int dc_vu1n_ta_iv_on(void) {
#if DC_VU1_TA
    return dc_vu1_ta_on && gs_pvr_vu_begin;
#else
    return 0;
#endif
}
#if DC_VU1_TA && DC_VU1_TA_SBATCH
/* dc_vu1_ta.h "Fused strip packets": a compact packet joining the open strip batch with no FPSCR switch (the caller's
 * FPSCR is the VU mode: dc_vu1_fp_same) and no gs_pvr_vu_next: the scan (ta_iv_run's), the join's checks, then the
 * entries: in one piece without ADC (no dc_vu1n_ta_conv), by its strip runs with ADC (ta_iv_fuse_adc).  0 = not this
 * way, nothing changed: ta_iv_run decides as before. */
extern __typeof__(gs_pvr_vu_fuse) gs_pvr_vu_fuse __attribute__((weak));
extern __typeof__(gs_pvr_vu_fuse_done) gs_pvr_vu_fuse_done __attribute__((weak));
extern __typeof__(gs_pvr_vu_fuse2) gs_pvr_vu_fuse2 __attribute__((weak));
extern __typeof__(gs_pvr_vu_skip) gs_pvr_vu_skip __attribute__((weak));
extern __typeof__(gs_pvr_vu_fgen) gs_pvr_vu_fgen __attribute__((weak));
extern __typeof__(gs_pvr_vu_froom) gs_pvr_vu_froom __attribute__((weak));   /* (read where gs_pvr_vu_fgen is) */
/* the same join for a packet with ADC vertices (k: the scan but ndraw; gs_pvr_vu_fuse passed): fuse / fuse_done are
 * next for a packet of n vertices whose list header is in and whose chunk has room for n entries (next would neither
 * call list_ready nor grow; k->d is where the entries go and k->dend the chunk's end as begin / next / grow left it),
 * then the strip runs as after next (dc_vu1n_ta_conv: the pool grown at a chunk end) */
static __attribute__((noinline)) int ta_iv_fuse_adc(dc_vu1_ta_t *k, const uint32_t *tag, const uint32_t *iv, const uint32_t n) {
    uint32_t ndraw = 0;
    for (uint32_t i = 2; i < n; i++) ndraw += !IV_ADC(iv + 8 * i);
    k->ndraw = ndraw;
    if (!gs_pvr_vu_fuse_done(k, n)) return 0;
    bf_join(n - 2, n - 2 - ndraw);
    ta_conv_fb(iv, n, 1);
    fb_keep_iv(k, iv, n);
    return 1;
}
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* The same join with the scan inside the converter loop (native_sh4.s vu1n_ta_ivf_s: STQ, gs_pvr.c's colour table as
 * alut too, vertex 2 drawn): one pass over the records up to the first ADC vertex i (entries 0 .. i - 1 = the first
 * strip run, in place), then the scan of the records after i here, the join's checks and the remaining runs. */
uint32_t vu1n_ta_ivf_s(dc_vu1_ta_t *k, const uint32_t *v, uint32_t n, uint32_t *d);
AI float ta_zw(uint32_t zw) { return (float)(int32_t)(((zw >> 4) & 0xFFFFFF) >> 1) * 2.0f; }   /* iv_zf of the Z word */
static float fold_zs[3];                                  /* ta_iv_fuse_fold: zlo / zhi when npos = 0 (k's layout) */
AI int ta_iv_fuse_fold(dc_vu1_ta_t *k, const uint32_t *tag, const uint32_t *iv, const uint32_t n, uint32_t *const d) {
    const uint32_t r = vu1n_ta_ivf_s(k, iv, n, d);
    uint32_t zl = vu_f2u(k->zlo), zh = vu_f2u(k->zhi);    /* the Z words of the extremes so far */
    if (!(r >> 31)) {                                     /* no ADC vertex: the n entries are the strip */
        k->ndraw = n - 2;
        {   /* zlo / zhi converted when npos, else into fold_zs (k's keep their values): no branch */
            uintptr_t pm = -(uintptr_t)(k->npos != 0);
            __asm__("" : "+r"(pm));
            float *const zp = (float *)(((uintptr_t)&k->zlo & pm) | ((uintptr_t)fold_zs & ~pm));
            zp[0] = ta_zw(zl); zp[2] = ta_zw(zh);         /* zlo, (qhi,) zhi */
        }
        if (!gs_pvr_vu_fuse_done(k, n)) return 0;
        bf_join(n - 2, 0);
        k->d = d + 8 * n; k->last = d + 8 * (n - 1); k->pre = 3; k->nput += n; k->ntri += n - 2;
        fb_keep_iv(k, iv, n);
        return 1;
    }
    const uint32_t p = r & 0x7FFFFFFFu, i = p - 1;        /* vertex i >= 3 is ADC; records 0 .. i scanned */
    uint32_t npos = k->npos, amin = k->amin, ndraw = i - 2; float qlo = k->qlo, qhi = k->qhi;
    for (uint32_t j = p; j < n; j++) {
        const uint32_t *e = iv + 8 * j;
        const uint32_t av = e[DC_IV_C] >> 24;
        if (av < amin) amin = av;
        const float q = vu_u2f(e[DC_IV_Q]);
        if (q > 0.0f) {
            if (!npos++) { qlo = qhi = q; zl = zh = e[DC_IV_Z]; }
            else if (q < qlo) { qlo = q; zl = e[DC_IV_Z]; }
            else if (q > qhi) { qhi = q; zh = e[DC_IV_Z]; }
        }
        ndraw += !IV_ADC(e);
    }
    k->npos = npos; k->ndraw = ndraw; k->amin = amin;
    if (npos) { k->qlo = qlo; k->zlo = ta_zw(zl); k->qhi = qhi; k->zhi = ta_zw(zh); }
    if (!gs_pvr_vu_fuse_done(k, n)) return 0;
    bf_join(n - 2, n - 2 - ndraw);
    uint32_t *const e1 = d + 8 * i;                       /* the first run: vertices 2 .. i - 1, the ADC vertex follows */
    e1[-8] = TA_EOL;
    k->nput += i; k->d = e1; k->last = e1 - 8;
    if (ndraw != i - 2) ta_runs(k, iv, n, p, vu1n_ta_iv_s);
    ta_conv_tail(k, iv, n, 1);
    fb_keep_iv(k, iv, n);
    return 1;
}
#endif
/* gs_pvr_vu_fuse2's answer for a packet of the open strip batch needing `need` entries in the chunk (n: the fold and
 * the one-piece strip write one entry per vertex in place; 1: strip runs, which grow the pool as after next, and next
 * would not grow with one entry free).  While gs_pvr_vu_fgen stands (dc_vu1_ta.h: nothing but this kernel's fused
 * joins and entries since) and the tag words are the last answered packet's, the answer is known without the call
 * when the chunk itself has the room fuse2 asks of the lists (max(need, 2 n) + 16 entries, not above the last
 * answered one: the other lists' room is as it was, this list's is the chunk's): d = k->d.  fuse2's commit of the
 * batch's entries then waits for the next call, grow or end (all commit from k->d). */
dc_vu1n_fzc_t dc_vu1n_fzc = { ~0u, 0, 0, 0, 0, 0, 0 };    /* (dc_vu1.h dc_vu1n_fzc_miss) */
#define fzc dc_vu1n_fzc
AI uint32_t ta_fuse_miss(const uint32_t *tag, const dc_vu1_ta_t *k, const uint32_t n) {   /* 0: the answer is k->d */
    return dc_vu1n_fzc_miss(tag, k, n, gs_pvr_vu_fgen);
}
static uint32_t tif_fgen = ~0u, tif_fok;                  /* ta_iv_fuse's converter choice (dc_vu1n_fb_gen's) */
AI uint32_t *ta_fuse_d(const uint32_t *tag, dc_vu1_ta_t *k, const uint32_t n, const uint32_t need) {
    const uint32_t room = 2 * n + 16, t0 = tag[0] & ~0x7FFFu;
    if (__builtin_expect(!ta_fuse_miss(tag, k, n), 1)) return k->d;
    uint32_t *const d = gs_pvr_vu_fuse2(tag, k, need);
    if (d) { fzc.gen = gs_pvr_vu_fgen; fzc.t0 = t0; fzc.t1 = tag[1]; fzc.t2 = tag[2]; fzc.t3 = tag[3]; fzc.room = room; fzc.froom = gs_pvr_vu_froom; }
    return d;
}
static __attribute__((noinline)) int ta_iv_slow(const uint32_t *tag, const uint32_t *iv, const uint32_t n);
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
#define FUSE_OK(n) (dc_vu1_prof_direct(n), 1)
#else
#define FUSE_OK(n) 1
#endif
/* 1 = taken: joined here, else by ta_iv_slow (every "not this way" exit goes on there: dc_vu1n_ta_iv's call is a
 * tail call, no frame) */
static __attribute__((noinline)) int ta_iv_fuse(const uint32_t *tag, const uint32_t *iv, const uint32_t n) {
    dc_vu1_ta_t *const k = &fb_k;
    /* (one branch; NLOOP == n: gs_pvr_vu_fuse sizes its room check by NLOOP, writes must match it) */
    uint32_t bad = !fb_open | (k->fan != 0) | ((tag[0] & 0x7FFF) != n);
    __asm__("" : "+r"(bad));
    bad |= !dc_vu1_fp_same();
    __asm__("" : "+r"(bad));
    if (bad) return ta_iv_slow(tag, iv, n);
    uint32_t am = -IV_ADC(iv + 16);                       /* need: 1 with vertex 2 ADC, else n (no branch) */
    __asm__("" : "+r"(am));
    uint32_t *const d = ta_fuse_d(tag, k, n, n ^ ((n ^ 1) & am));
    if (!d) return ta_iv_slow(tag, iv, n);
#if defined(DC_VU_SH4) && DC_VU1N_ASM && !defined(DC_VU1N_XYCHECK)
    {   /* the converter choice is the batch's (fb_k's tables are begin's): asked once per batch */
        if (__builtin_expect(tif_fgen != dc_vu1n_fb_gen, 0)) { tif_fgen = dc_vu1n_fb_gen; tif_fok = k->alut == k->c8 && ta_iv_fn(k) == vu1n_ta_iv_s; }
        if (tif_fok & !IV_ADC(iv + 16)) return ta_iv_fuse_fold(k, tag, iv, n, d) ? FUSE_OK(n) : ta_iv_slow(tag, iv, n);
    }
#endif
    uint32_t npos = 0, adc = 0, ilo = 0, ihi = 0, amin = 255; float qlo = 0.0f, qhi = 0.0f;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t *e = iv + 8 * i;
        const uint32_t av = e[DC_IV_C] >> 24;
        if (av < amin) amin = av;
        const float q = vu_u2f(e[DC_IV_Q]);
        if (q > 0.0f) {
            if (!npos++) { qlo = qhi = q; ilo = ihi = i; }
            else if (q < qlo) { qlo = q; ilo = i; }
            else if (q > qhi) { qhi = q; ihi = i; }
        }
        adc |= e[DC_IV_F];
    }
    k->npos = npos; k->ndraw = n - 2; k->amin = amin;
    if (npos) { k->qlo = qlo; k->zlo = iv_zf(iv + 8 * ilo); k->qhi = qhi; k->zhi = iv_zf(iv + 8 * ihi); }
    if (__builtin_expect(adc & 0x8000, 0))                                   /* ADC vertices: strip runs */
        return ta_iv_fuse_adc(k, tag, iv, n) ? FUSE_OK(n) : ta_iv_slow(tag, iv, n);
    if (!gs_pvr_vu_fuse_done(k, n)) return ta_iv_slow(tag, iv, n);
    bf_join(n - 2, 0);
    ta_iv_fn(k)(k, iv, n, d);
#if defined(DC_VU1N_XYCHECK) && defined(DC_VU_SH4) && DC_VU1N_ASM
    if (ta_iv_fn(k) != ta_iv_lin) ta_iv_chk(k, iv, n, d);
#endif
    k->d = d + 8 * n; k->last = d + 8 * (n - 1); k->pre = 3; k->nput += n; k->ntri += n - 2;
    fb_keep_iv(k, iv, n);
    return FUSE_OK(n);
}
#undef FUSE_OK
#endif
#if DC_VU1_TA
/* A packet dropped unconverted (post_drop / lib_drop: draws nothing, leaves the depth fit alone; tag: a strip's, n >= 3;
 * r2: the records of its last two vertices): what the GS parser does with it besides drawing.  With a strip batch
 * open it joins as a packet without samples or entries (gs_pvr_vu_fuse2 with one entry of room + fuse_done, else
 * gs_pvr_vu_next: EOL on the open strip, header, the vertices counted), its last two vertices kept as the batch's
 * unsent prefix and last vertex (fb_pv: fb_end's history and GS registers).  Else (no batch, a refused join)
 * gs_pvr_vu_skip (it ends an open batch; no strip history). */
static int sd_drop_iv_test(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n);
typedef struct { const uint32_t *tag, *rec; } skip_arg_t;
static int skip_fn(void *p) { const skip_arg_t *a = (const skip_arg_t *)p; gs_pvr_vu_skip(a->tag, a->rec, NULL); return 0; }
#if DC_VU1_TA_SBATCH
static int drop_next_fn(void *p) { dc_vu1_ta_t *const k = &fb_k; k->npos = 0; k->ndraw = 0; k->amin = 255; return gs_pvr_vu_next((const uint32_t *)p, k); }
#endif
#ifdef DC_VU1N_TA_CAP             /* tests/vu1/sdview.c tabench: dropped packets; how they went: fused join, next join, skip */
void (*dc_vu1n_ta_dcap)(const uint32_t *tag, const uint32_t *r2, uint32_t n);
uint32_t dc_vu1n_ta_dropc[4];
#define DROPC(i) (dc_vu1n_ta_dropc[i]++)
#else
#define DROPC(i) ((void)0)
#endif
static struct { uint32_t gen, t[4]; } dropz;   /* the last drop join: gs_pvr_vu_fgen after it, its tag words */
AI void drop_pv(const uint32_t *r2) {          /* fb_pv = r2[0..15], unrolled (flycast: a loop is a block per word) */
#pragma GCC unroll 16
    for (int i = 0; i < 16; i++) fb_pv[i] = r2[i];
}
static void ta_drop(const uint32_t *tag, const uint32_t *r2, const uint32_t n) {
    if (!gs_pvr_vu_skip) return;
#ifdef DC_VU1N_TA_CAP
    if (dc_vu1n_ta_dcap) dc_vu1n_ta_dcap(tag, r2, n);
#endif
#if DC_VU1_TA_SBATCH
    dc_vu1_ta_t *const k = &fb_k;
    if (fb_open && !k->fan && (tag[0] & 0x7FFF) == n) {
        /* the packet before it in the batch was dropped too, with the same tag words, and nothing came between
         * (gs_pvr_vu_fgen; any other join rewrites pre / fb_pfx): the parser's second PRIM write finds no open strip,
         * the header in and room in the chunk, so only the last vertices change (gs_pvr.c's vertex statistic misses
         * these n) */
        if ((fb_pfx == 2) & (k->pre == 2) & (gs_pvr_vu_fgen == dropz.gen) & ((tag[0] & ~0x7FFFu) == dropz.t[0]) & (tag[1] == dropz.t[1])
            & (tag[2] == dropz.t[2]) & (tag[3] == dropz.t[3])) {
            drop_pv(r2);
            DROPC(3);
            return;
        }
        int j = 0;
        if (gs_pvr_vu_fuse2 && dc_vu1_fp_same() && ta_fuse_d(tag, k, n, 1)) {
            k->npos = 0; k->ndraw = 0; k->amin = 255;
            j = gs_pvr_vu_fuse_done(k, n);
            if (j) DROPC(0);
        }
        if (!j) { j = dc_vu1_caller_fp(drop_next_fn, (void *)tag); if (j) DROPC(1); }   /* the same join by gs_pvr_vu_next */
        if (j) {
            k->last = NULL; k->pre = 2;
            drop_pv(r2);
            fb_pfx = 2; fb_g = NULL;
            dropz.gen = gs_pvr_vu_fgen; dropz.t[0] = tag[0] & ~0x7FFFu; dropz.t[1] = tag[1]; dropz.t[2] = tag[2]; dropz.t[3] = tag[3];
            return;
        }
    }
#endif
    const skip_arg_t a = { tag, r2 + 8 };
    DROPC(2);
    dc_vu1_caller_fp(skip_fn, (void *)&a);
}
#ifdef DC_VU1N_TA_CAP
void dc_vu1n_ta_drop_test(const uint32_t *tag, const uint32_t *r2, uint32_t n) { ta_drop(tag, r2, n); }
#endif
void dc_vu1n_ta_drop(const uint32_t *tag, const uint32_t *r2, uint32_t n) { ta_drop(tag, r2, n); }   /* dc_vu1.h */
AI void ta_drop_gif(const uint32_t *tag, const dc_vq_t *o0, const uint32_t n) {   /* the same from the packet's GIF words */
    uint32_t r2[16] __attribute__((aligned(8)));
    for (int j = 0; j < 2; j++) {
        const uint32_t *w = o0[3 * (n - 2 + j)].u; uint32_t *e = r2 + 8 * j;
        e[DC_IV_T] = w[1]; e[DC_IV_Q] = w[2]; e[DC_IV_S] = w[0]; e[DC_IV_Z] = w[10]; e[DC_IV_X] = w[8]; e[DC_IV_Y] = w[9];
        e[DC_IV_C] = (w[4] & 255) | (w[5] & 255) << 8 | (w[6] & 255) << 16 | (w[7] & 255) << 24; e[DC_IV_F] = w[11];
    }
    ta_drop(tag, r2, n);
}
#endif
#if DC_VU1_TA && DC_VU1_TA_SBATCH && defined(DC_VU_SH4) && DC_VU1N_ASM
/* the converter choice is the batch's (fb_k's tables are begin's, as ta_iv_fuse): asked once per batch */
static uint32_t fb_fgen = ~0u, fb_fok;
/* STQ vertices or no texture, colours doubled; any alpha table (dc_strip.c applies the punch-through list's).  Layers over the same triangles pass
 * the PVR's depth test on equal depth only when one path converts them all: no table may send one layer to the kernels */
AI int run_ok(const dc_vu1_ta_t *k) { return (k->mode | k->flat) != 0 && (k->c8 == ta_c8ok || (ta_iv_fn(k), k->c8 == ta_c8ok)); }
#endif
uint32_t dc_vu1n_run_room(const uint32_t *tag) {   /* dc_vu1.h */
#if DC_VU1_TA && DC_VU1_TA_SBATCH && defined(DC_VU_SH4) && DC_VU1N_ASM
    dc_vu1_ta_t *const k = &fb_k;
    if ((dc_vu1_ta_on == 0) | !fb_open | (k->fan != 0) | (gs_pvr_vu_fuse2 == 0) | !dc_vu1_fp_same()) return 0;
    if ((fb_fgen ^ dc_vu1n_fb_gen) | (fb_fok ^ 1)) {
        fb_fgen = dc_vu1n_fb_gen; fb_fok = ta_iv_fn(k) == vu1n_ta_iv_s;
    }
    if (!run_ok(k)) return 0;
    return ta_fuse_d(tag, k, tag[0] & 0x7FFF, 1) ? fzc.froom : 0;
#else
    (void)tag; return 0;
#endif
}
int dc_vu1n_run_open(const uint32_t *tag, const int st) {
#if DC_VU1_TA && DC_VU1_TA_SBATCH && defined(DC_VU_SH4) && DC_VU1N_ASM
    dc_vu1_ta_t *const k = &fb_k;
    if (!gs_pvr_vu_open(tag, k, st)) return 0;
    if (!run_ok(k)) { gs_pvr_vu_cancel(); return 0; }
    fb_fgen = ++dc_vu1n_fb_gen; fb_fok = ta_iv_fn(k) == vu1n_ta_iv_s;
    k->ntri = 0; k->pre = 0; k->last = NULL; fb_pfx = 0;
    return 1;
#else
    (void)tag; (void)st; return 0;
#endif
}
#if DC_VU1_TA
/* not a fused join (a batch's first packet, a refusal): begin / next in the caller's FPSCR, out of line (the local k) */
static __attribute__((noinline)) int ta_iv_slow(const uint32_t *tag, const uint32_t *iv, const uint32_t n) {
#if DC_VU1_TA_SBATCH
    const uint32_t batch = gs_pvr_vu_next != 0;
#else
    const uint32_t batch = 0;
#endif
    dc_vu1_ta_t k __attribute__((aligned(32)));
    const ta_iv_arg_t a = { batch ? &fb_k : &k, tag, iv, n, batch };
    if (!dc_vu1_caller_fp(ta_iv_run, (void *)&a)) return 0;
    DC_STAT(dc_vu1_stats.xgkick++; dc_vu1_stats.ta_direct++);
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    dc_vu1_prof_direct(n);
#endif
    return 1;
}
#endif
#ifdef DC_VU1N_TA_CAP             /* tests/vu1/sdview.c tabench: every packet offered to dc_vu1n_ta_iv */
void (*dc_vu1n_ta_cap)(const uint32_t *tag, const uint32_t *iv, uint32_t n);
#endif
int dc_vu1n_ta_iv(dc_vu1_t *v, uint32_t tagqw, const uint32_t *iv, uint32_t n) {
#if DC_VU1_TA
    if (__builtin_expect(iv_gs_out(iv, n) != 0, 0)) return 0;   /* beyond the GS range (g_gs_out): the caller clips */
    /* one branch on the usual path (a weak symbol's test, or a boolean & feeding a branch, is a branch else) */
    uintptr_t b = (uintptr_t)gs_pvr_vu_begin;
    __asm__("" : "+r"(b));
    uint32_t on = (uint32_t)(dc_vu1_ta_on != 0) & (uint32_t)(b != 0);
#if DC_VU1_TA_SBATCH
    uintptr_t f2 = (uintptr_t)gs_pvr_vu_fuse2;
    __asm__("" : "+r"(f2));
    uint32_t fu = on & (uint32_t)(f2 != 0);
    __asm__("" : "+r"(on), "+r"(fu));
    if (__builtin_expect(fu, 1)) {
#ifdef DC_VU1N_TA_CAP
        if (dc_vu1n_ta_cap) dc_vu1n_ta_cap(v->mem[tagqw].u, iv, n);
#endif
        return ta_iv_fuse(v->mem[tagqw].u, iv, n);         /* (counted by bf_join; not joined: ta_iv_slow) */
    }
#else
    __asm__("" : "+r"(on));
#endif
    if (!on) return 0;
#ifdef DC_VU1N_TA_CAP
    if (dc_vu1n_ta_cap) dc_vu1n_ta_cap(v->mem[tagqw].u, iv, n);
#endif
    return ta_iv_slow(v->mem[tagqw].u, iv, n);
#else
    (void)v; (void)tagqw; (void)iv; (void)n; return 0;
#endif
}

/* library-path time split (profile builds, -DDC_VU1_PROF on SH-4): 0 pass 2 + 3 in C, 1 lib_emit (triangle loop, pieces,
 * clipper, kicks), 2 lib_clip (with its fan's XGKICK), 3 the piece / empty kicks of lib_emit */
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
#include <arch/timer.h>
uint64_t dc_vu1n_prof_ns[4];
#define LP_T0(t) const uint64_t t = timer_ns_gettime64()
#define LP_ADD(k, t) (dc_vu1n_prof_ns[k] += timer_ns_gettime64() - (t))
#else
#define LP_T0(t) ((void)0)
#define LP_ADD(k, t) ((void)0)
#endif

/* ---- passes 2 and 3 in C (host; SH-4: the library path's pass 2) ---- */
typedef struct { float a0, a1, a2, b0, b1, b2, cs, q; } hist_t;   /* cull history VF28 / VF29 xyz, cullsign, Q */
AI uint32_t vsgn(float d) { return vu_f2u(d) >> 31; }               /* MAC sign flag of a result */
#ifdef DC_VU1N_FTRV_MEAS                  /* host test build: FTRV error measurement (tests/vu1/ftrv_meas.h) */
#include "ftrv_meas.h"
#define FM_BEGIN(h) do { if (!lib) fm_begin(h); } while (0)
#define FM_VERT(K, x, y, z, u, t) do { if (!lib) fm_vert(K, x, y, z, u, t); } while (0)
#define FM_END(r) do { if (!lib) fm_end(r); } while (0)
#else
#define FM_BEGIN(h) do { } while (0)
#define FM_VERT(K, x, y, z, u, t) do { } while (0)
#define FM_END(r) do { } while (0)
#endif
/* pass 2: clip = MVP * (pos, 1), Q, ST, screen, guard band, fog, backface, XYZF2 (+ prelit colour).
 * lib 0: returns 1 at the first vertex outside the guard band (the assembly passes' contract), else 0.
 * lib 1: every vertex, with the program's saturating FTOI4 (a vertex outside the guard band has an unbounded screen
 *        position); returns the program's VI6, the guard-band flag sum (per vertex the sign flags of VF16 - s and
 *        s - VF17 on x 0x80, y 0x40, w 0x10, both set = inside), and the clip array (TOP+192: clip * VF26) in cq[]. */
AI uint32_t pass2_c(const float *K, const dc_vq_t *in, const skrec_t *rec, dc_vq_t *o0, const uint32_t n, hist_t *h,
                    const int fl, const int lib, float (*cq)[4]) {
    const int skin = fl & (K_SKIN2 | K_SKIN1);
    const float g0 = K[29], h0 = K[30], g1 = K[31], h1 = K[32], g3 = K[33], h3 = K[34];
    float q = h->q, cs = h->cs, a0 = h->a0, a1 = h->a1, a2 = h->a2, b0 = h->b0, b1 = h->b1, b2 = h->b2;
    uint32_t gsum = 0;
    dc_vq_t *o = o0;
    FM_BEGIN(h);
    for (uint32_t i = 0; i < n; i++, o += 3) {
        const dc_vq_t *p = &in[3 * i];
        float px, py, pz;
        if (skin) { px = rec[i].P[0]; py = rec[i].P[1]; pz = rec[i].P[2]; }
        else { px = p[0].f[0]; py = p[0].f[1]; pz = p[0].f[2]; }
        /* ((M0 x + M1 y) + M2 z) + M3 (times VF0.w = 1) per lane */
        const float c0 = ((K[KMVP(0, 0)] * px + K[KMVP(0, 1)] * py) + K[KMVP(0, 2)] * pz) + K[KMVP(0, 3)];
        const float c1 = ((K[KMVP(1, 0)] * px + K[KMVP(1, 1)] * py) + K[KMVP(1, 2)] * pz) + K[KMVP(1, 3)];
        const float c2 = ((K[KMVP(2, 0)] * px + K[KMVP(2, 1)] * py) + K[KMVP(2, 2)] * pz) + K[KMVP(2, 3)];
        const float c3 = ((K[KMVP(3, 0)] * px + K[KMVP(3, 1)] * py) + K[KMVP(3, 2)] * pz) + K[KMVP(3, 3)];
        q = rcp(c3);
        float u = p[2].f[0], t = p[2].f[1];
        if (fl & K_ITOF_UV) { u = itof12(u); t = itof12(t); }
        o[0].f[0] = (u * K[20] + K[21]) * q; o[0].f[1] = (t * K[22] + K[23]) * q; o[0].f[2] = q;
        o[0].u[3] = (fl & K_SKIN2) ? 0x3F800000u : p[2].u[3];   /* the 2-bone pass rewrites uv as (u, v, -, 1) */
        if (fl & K_PRELIT) cpq(&o[1], &p[1]);
        /* screen; guard band (the program: sign flags of VF16 - s and s - VF17 on x, y, w; all set = inside) */
        const float x = c0 * K[24] * q + K[25], y = c1 * K[26] * q + K[27], w = c3 * K[28];
        FM_VERT(K, px, py, pz, u, t);
        if (lib) {
            gsum += (vsgn(g0 - x) & vsgn(x - h0)) << 7 | (vsgn(g1 - y) & vsgn(y - h1)) << 6 | (vsgn(g3 - w) & vsgn(w - h3)) << 4;
            cq[i][0] = c0 * K[24]; cq[i][1] = c1 * K[26]; cq[i][2] = c2 * K[35]; cq[i][3] = w;
        } else if (!(g3 < w && w < h3)) { FM_END(1); return 1; }   /* library path (x / y: batch(), xy_in) */
        const float z = c2 * K[35] * q + K[36];
        const float fog = vmin(vmax(K[38] + K[37] * q, 0.0f), 255.0f);
        /* backface: MAC Z/S of cross.z * cullsign; neither set (positive normal) -> ADC */
        cs = -cs;
        float cz = (a0 - b0) * (y - b1); cz = cz - (x - b0) * (a1 - b1);
        uint32_t w3 = (uint32_t)(int32_t)(fog * 16.0f);
        if (cz * cs >= FMIN_N) w3 |= 0x8000;
        o[2].u[0] = vu_f2u(vu_ftoi(x, 16.0f)); o[2].u[1] = vu_f2u(vu_ftoi(y, 16.0f));   /* saturating (x / y unbounded) */
        o[2].u[2] = vu_f2u(vu_ftoi(z, 16.0f)); o[2].u[3] = w3;
        b0 = a0; b1 = a1; b2 = a2; a0 = x; a1 = y; a2 = z;
    }
    h->q = q; h->cs = cs; h->a0 = a0; h->a1 = a1; h->a2 = a2; h->b0 = b0; h->b1 = b1; h->b2 = b2;
    FM_END(0);
    return gsum & 0xFFFF;
}
#if !(defined(DC_VU_SH4) && DC_VU1N_ASM)
/* pass 3: colour = clamp(C (VF9-12) * max(L * (n, 1), 0)) */
AI void pass3_c(const float *K3, const dc_vq_t *in, const skrec_t *rec, dc_vq_t *o0, const uint32_t n, const int fl) {
    const int skin = fl & (K_SKIN2 | K_SKIN1);
    const float capc = K3[1], capa = K3[2];
    dc_vq_t *o = o0 + 1;
    for (uint32_t i = 0; i < n; i++, o += 3) {
        float nx, ny, nz;
        if (skin) {               /* the skin pass's normalisation */
            const float *N = rec[i].N, qn = rcp(vsqrt(fabsf(nrm_l2(N))));
            nx = N[0] * qn; ny = N[1] * qn; nz = N[2] * qn;
        } else { const float *pn = in[3 * i + 1].f; nx = pn[0]; ny = pn[1]; nz = pn[2]; }
        if (fl & K_ITOF_N) { nx = itof12(nx); ny = itof12(ny); nz = itof12(nz); }
        const float l0 = vmax(((K3[KL(0, 0)] * nx + K3[KL(0, 1)] * ny) + K3[KL(0, 2)] * nz) + K3[KL(0, 3)], 0.0f);
        const float l1 = vmax(((K3[KL(1, 0)] * nx + K3[KL(1, 1)] * ny) + K3[KL(1, 2)] * nz) + K3[KL(1, 3)], 0.0f);
        const float l2 = vmax(((K3[KL(2, 0)] * nx + K3[KL(2, 1)] * ny) + K3[KL(2, 2)] * nz) + K3[KL(2, 3)], 0.0f);
        const float l3 = vmax(((K3[KL(3, 0)] * nx + K3[KL(3, 1)] * ny) + K3[KL(3, 2)] * nz) + K3[KL(3, 3)], 0.0f);
        const float k0 = ((K3[KC(0, 0)] * l0 + K3[KC(0, 1)] * l1) + K3[KC(0, 2)] * l2) + K3[KC(0, 3)] * l3;
        const float k1 = ((K3[KC(1, 0)] * l0 + K3[KC(1, 1)] * l1) + K3[KC(1, 2)] * l2) + K3[KC(1, 3)] * l3;
        const float k2 = ((K3[KC(2, 0)] * l0 + K3[KC(2, 1)] * l1) + K3[KC(2, 2)] * l2) + K3[KC(2, 3)] * l3;
        const float k3 = ((K3[KC(3, 0)] * l0 + K3[KC(3, 1)] * l1) + K3[KC(3, 2)] * l2) + K3[KC(3, 3)] * l3;
        o->u[0] = (uint32_t)(int32_t)vmax(vmin(k0, capc), 0.0f);
        o->u[1] = (uint32_t)(int32_t)vmax(vmin(k1, capc), 0.0f);
        o->u[2] = (uint32_t)(int32_t)vmax(vmin(k2, capc), 0.0f);
        o->u[3] = (uint32_t)(int32_t)vmax(vmin(k3, capa), 0.0f);
    }
}
#endif
/* pass 3 of a lit program over the packet's n vertices */
AI void pass3(const float *K3, const dc_vq_t *in, const skrec_t *rec, dc_vq_t *o0, const uint32_t n, const int fl) {
    const int skin = fl & (K_SKIN2 | K_SKIN1);
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    vu1n_p3_t a = { K3, skin ? &rec[0].N[0] : in[1].f, o0 + 1, n, kc.a3 };
    if (kc.k3) { if (skin) vu1n_p3k_S(&a); else if (fl & K_ITOF_N) vu1n_p3k_LI(&a); else vu1n_p3k_L(&a); }
    else if (skin) vu1n_p3_S(&a); else if (fl & K_ITOF_N) vu1n_p3_LI(&a); else vu1n_p3_L(&a);
#else
    (void)skin; pass3_c(K3, in, rec, o0, n, fl);
#endif
}
#if DC_VU1_TA
/* batch_k's packet as the compact records (dc_vu1_ta.h; SH-4: passes 2 and 3 write them, the GIF words only where read) */
AI uint32_t iv_c(const uint32_t *c) { return (c[0] & 255) | (c[1] & 255) << 8 | (c[2] & 255) << 16 | (c[3] & 255) << 24; }
#if !(defined(DC_VU_SH4) && DC_VU1N_ASM)
AI void iv_from_gif(const dc_vq_t *o0, uint32_t *iv, const uint32_t n, const int prelit) {   /* the C passes' GIF words */
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t *w = o0[3 * i].u;
        uint32_t *e = iv + 8 * i;
        e[DC_IV_T] = w[1]; e[DC_IV_Q] = w[2]; e[DC_IV_S] = w[0]; e[DC_IV_Z] = w[10]; e[DC_IV_X] = w[8]; e[DC_IV_Y] = w[9];
        e[DC_IV_F] = w[11];
        if (prelit) e[DC_IV_C] = iv_c(w + 4);
    }
}
#endif
/* pass 3 with the colour into the records' C (the RGBAQ words' low bytes) */
AI void pass3_iv(const float *K3, const dc_vq_t *in, const skrec_t *rec, dc_vq_t *o0, uint32_t *iv, const uint32_t n,
                 const int fl) {
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    const int skin = fl & (K_SKIN2 | K_SKIN1);
    vu1n_p3_t a = { K3, skin ? &rec[0].N[0] : in[1].f, (dc_vq_t *)(void *)(iv + DC_IV_C), n, kc.a3 };
    if (kc.k3) { if (skin) vu1n_p3kv_S(&a); else if (fl & K_ITOF_N) vu1n_p3kv_LI(&a); else vu1n_p3kv_L(&a); }
    else if (skin) vu1n_p3v_S(&a); else if (fl & K_ITOF_N) vu1n_p3v_LI(&a); else vu1n_p3v_L(&a);
    (void)o0;
#else
    pass3_c(K3, in, rec, o0, n, fl);
    for (uint32_t i = 0; i < n; i++) iv[8 * i + DC_IV_C] = iv_c(o0[3 * i + 1].u);
#endif
}
/* the GIF words of vertices [i, e) from the records (SH-4; the C passes wrote them all): ST lane 3 as pass 2 (uv.w, the
 * 2-bone pass 1.0), prelit the input's colour words (pass 2 copies them) */
AI void bk_gif(dc_vq_t *o0, const uint32_t *iv, const dc_vq_t *in, uint32_t i, const uint32_t e, const int fl) {
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    for (; i < e; i++) {
        dc_vu1_iv_gif(&o0[3 * i], iv + 8 * i, (fl & K_SKIN2) ? 0x3F800000u : in[3 * i + 2].u[3]);
        if (fl & K_PRELIT) cpq(&o0[3 * i + 1], &in[3 * i + 1]);
    }
#else
    (void)o0; (void)iv; (void)in; (void)i; (void)e; (void)fl;
#endif
}
AI void bk_gif1(dc_vq_t *o0, const uint32_t *iv, const dc_vq_t *in, const uint32_t i, const int fl) {   /* vertex i alone */
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    dc_vu1_iv_gif(&o0[3 * i], iv + 8 * i, (fl & K_SKIN2) ? 0x3F800000u : in[3 * i + 2].u[3]);
    if (fl & K_PRELIT) cpq(&o0[3 * i + 1], &in[3 * i + 1]);
#else
    (void)o0; (void)iv; (void)in; (void)i; (void)fl;
#endif
}
/* tests (meshview -DDC_VU1N_IV_TEST): VU1 qwords [lo, hi) a records batch left unwritten (SH-4 asm passes; the C passes
 * write every GIF word) */
#if defined(DC_VU1N_IV_TEST) && defined(DC_VU_SH4) && DC_VU1N_ASM
void (*dc_vu1n_iv_hook)(uint32_t lo, uint32_t hi);
#define IV_LEFT(lo, hi) do { if (dc_vu1n_iv_hook) dc_vu1n_iv_hook(lo, hi); } while (0)
#else
#define IV_LEFT(lo, hi) ((void)0)
#endif
#elif defined(DC_VU_SH4) && DC_VU1N_ASM
#error "passes 2 / 3 in assembly write the compact records: DC_VU1_TA builds only"
#endif

/* ends the open VU1 batch (fans of lib_emit, or strips: DC_VU1_TA_SBATCH) before anything else reaches the GS */
AI void fan_close(void) {
#if DC_VU1_TA
    if (fb_open) dc_vu1_caller_fp(fb_end, NULL);
#endif
}
#if DC_VU1_TA_SBATCH
void dc_vu1_ta_close(void) { fan_close(); }
#endif
/* a GIF packet of the batch (tag at qword ta, n PACKED ST / RGBAQ / XYZF2 vertices): direct TA or XGKICK */
static void kick(dc_vu1_t *v, const uint32_t ta, const uint32_t n) {
#if DC_VU1_TA
#if DC_VU1_TA_SBATCH
    if (dc_vu1_ta_on && gs_pvr_vu_begin && ta_direct(v, ta, n, gs_pvr_vu_next != 0)) return;   /* strip batch */
#else
    if (dc_vu1_ta_on && gs_pvr_vu_begin && ta_direct(v, ta, n, 0)) return;
#endif
#endif
    (void)n; fan_close(); dc_vu1_xgkick(v, ta);
}
/* the clipper's polygon (fan): may join the open batch; fan_close ends the batch before anything else reaches the GS */
static void kick_fan(dc_vu1_t *v, const uint32_t ta, const uint32_t n) {
#if DC_VU1_TA
    if (dc_vu1_ta_on && gs_pvr_vu_begin && ta_direct(v, ta, n, 1)) return;
#endif
    (void)n; fan_close(); dc_vu1_xgkick(v, ta);
}
#if DC_VU1_TA
static uint32_t fb_fan[36] __attribute__((aligned(8)));   /* a caller-buffer fan's end vertices v0, v[n-2], v[n-1] */
/* dc_vu1.h: tag (4 words) + n PACKED ST / RGBAQ / XYZF2 vertices (12 words, 4-byte aligned is enough: ta_conv / ta_fan
 * use 32-bit loads) from any buffer: PRIM 4 strips / PRIM 5 fans, as kick / kick_fan; 1 = taken, 0 = refused (an open
 * batch may have been closed, as any XGKICK does).  A fan joining a batch keeps copies of the three vertices the
 * batch's end reads (vu_fan_end: v0, v[n-2], v[n-1]; strips: fb_keep copies the last) */
int dc_vu1n_ta_packet(dc_vu1_t *v, const uint32_t *tag, const uint32_t *gif, uint32_t n, int batch) {
    (void)v;
    if (!dc_vu1_ta_on || !gs_pvr_vu_begin) return 0;
    const uint32_t b = batch && gs_pvr_vu_next != 0;
    if (!b) fan_close();                      /* ta_run with a local k must not see an open batch */
    dc_vu1_ta_t k __attribute__((aligned(32)));
    const ta_arg_t a = { b ? &fb_k : &k, tag, gif, n, b };
    if (!dc_vu1_caller_fp(ta_run, (void *)&a)) return 0;
    if (fb_open && fb_g == gif) { memcpy(fb_fan, gif, 48); memcpy(fb_fan + 12, gif + 12 * (n - 2), 96); fb_g = fb_fan; fb_n = 3; }
    DC_STAT(dc_vu1_stats.xgkick++; dc_vu1_stats.ta_direct++);
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    dc_vu1_prof_direct(n);
#endif
    return 1;
}
#else
int dc_vu1n_ta_packet(dc_vu1_t *v, const uint32_t *tag, const uint32_t *gif, uint32_t n, int batch) {
    (void)v; (void)tag; (void)gif; (void)n; (void)batch; return 0;
}
#endif
/* Relaxed guard band (direct TA path, clipping on): a packet with x / y beyond the guard band but every w inside goes
 * to the TA unclipped -- the PVR clips at the tile / screen edges what the library clipped at the GS window, far
 * outside the screen (same geometry on screen; colour / fog gradients over such a triangle differ slightly from the
 * clipped polygon's; ta_vert takes the whole X / Y words).  Such a packet never
 * reaches the GS parser (its 16-bit X / Y would wrap): when the TA does not take it, the exact library path runs. */
AI int rx_on(const dc_vq_t *m) {
#if DC_VU1_TA
    return (dc_vu1_ta_on != 0) & (gs_pvr_vu_begin != 0) & ((m[220].u[0] & m[221].u[0] & 0xFFFF) != 0);   /* (no branch) */
#else
    (void)m; return 0;
#endif
}
/* the packet to the TA only; 1 = taken */
static int kick_ta(dc_vu1_t *v, const uint32_t ta, const uint32_t n) {
#if DC_VU1_TA
#if DC_VU1_TA_SBATCH
    return dc_vu1_ta_on && gs_pvr_vu_begin && ta_direct(v, ta, n, gs_pvr_vu_next != 0);
#else
    return dc_vu1_ta_on && gs_pvr_vu_begin && ta_direct(v, ta, n, 0);
#endif
#else
    (void)v; (void)ta; (void)n; return 0;
#endif
}
/* every vertex of the packet (o0: first vertex qword, n) inside the guard band on x and y, judged on the XYZF2
 * integers with a margin (X in (16 g0, 16 h0 - 1) implies g0 < x < h0 for the float the program truncated) */
AI int xy_in(const dc_vq_t *o0, const uint32_t n, const float *K) {
    const uint32_t xl = (uint32_t)(int32_t)(K[29] * 16.0f) + 1u, xs = (uint32_t)(int32_t)(K[30] * 16.0f) - 1u - xl;
    const uint32_t yl = (uint32_t)(int32_t)(K[31] * 16.0f) + 1u, ys = (uint32_t)(int32_t)(K[32] * 16.0f) - 1u - yl;
    uint32_t bad = 0;
    for (uint32_t i = 0; i < n; i++) bad |= (uint32_t)(o0[3 * i + 2].u[0] - xl >= xs) | (uint32_t)(o0[3 * i + 2].u[1] - yl >= ys);
    return !bad;
}
AI int xy_in_iv(const uint32_t *iv, const uint32_t n, const float *K) {   /* xy_in on the records */
    const uint32_t xl = (uint32_t)(int32_t)(K[29] * 16.0f) + 1u, xs = (uint32_t)(int32_t)(K[30] * 16.0f) - 1u - xl;
    const uint32_t yl = (uint32_t)(int32_t)(K[31] * 16.0f) + 1u, ys = (uint32_t)(int32_t)(K[32] * 16.0f) - 1u - yl;
    uint32_t bad = 0;
    for (uint32_t i = 0; i < n; i++) bad |= (uint32_t)(iv[8 * i + DC_IV_X] - xl >= xs) | (uint32_t)(iv[8 * i + DC_IV_Y] - yl >= ys);
    return !bad;
}

/* [lo, hi] (qwords) holds a constant the kernels cache (218-219, 730-731, 1008-1011, 1016-1019) */
AI int kc_hit(const uint32_t lo, const uint32_t hi) {   /* (no branch) */
    return (hi >= 218) & ((lo <= 219) | ((lo <= 731) & (hi >= 730)) | (hi >= 1008));
}

/* ---- library path: the library at micro 1024 (units 264c204a / 68b5f971 / 2f77f5b7 / 82fefe1a; docs/VU1.md
 * "Library path") ----
 * A batch with a vertex outside the guard band (VI6 != n * 208): the program XGKICKs nothing, it JALRs to the library,
 * which reads the packet (TOP+112) and the clip array (TOP+192) and per strip triangle (vertices t, t+1, t+2; outcode
 * per vertex: 16 = clip w < VF16.w, 0x3C0 = outside the window |X - 2048|, |Y - 2048| <= |mem[731].w| on the packet's
 * integer XYZF2 (ITOF4), Z bits 0xC00 ignored):
 *   OR & 976 == 0     inside: appended to the open strip piece (a piece is its own packet: tag copy with NLOOP | EOP,
 *                     PRE / PRIM as the batch's; built in TOP+224 / TOP+304 alternately, XGKICKed when the run of
 *                     inside triangles ends);
 *   else dropped when mem[220].x & mem[221].x == 0 (clipping off), all three are behind, or none is behind and the third
 *   vertex's ADC is set or the three share an outside plane (AND & 960);
 *   else clipped (lib_clip): its own packet, a polygon (tag with mem[220].y: PRE, PRIM) from the triangle clipped
 *   against w = VF16.w (when a vertex is behind; then culled by its screen winding) and the window planes it crosses.
 * The batch is dropped whole (the tag at TOP+112 kicked with NLOOP 0, EOP: only its PRIM write reaches the GS) when no
 * vertex is inside the guard band on any of x, y, w (VI6 == 0), when every vertex is behind, or n < 3; the empty packet
 * is also what ends a batch whose last triangle is not inside.
 * Everything here is the library's own arithmetic in its order (VU DIV, ITOF / FTOI, MAC / CLIP flags as the
 * translation computes them), its memory writes at its addresses (TOP+110 / 111 scratch, pieces, polygon buffers
 * TOP+384 / TOP+432, the register save area TOP+425 / TOP+473, mem[220].z) and the registers it leaves that the
 * comparison covers (tests/vu1/meshrun.c compare_lib).  Not reproduced: the w lanes of VF13-15 (program loop
 * temporaries; in the save area too) and the clip array (TOP+192, never written: the values come from pass 2). */
uint32_t dc_vu1n_lib_last;            /* the last library-path batch: 0 after the triangle loop, 2 an exit before it (tests) */
/* nq >= 1 qwords from s to d (VU memory: 16-byte aligned, the ranges never overlap).  SH-4: FMOV.D pairs with FPSCR.SZ
 * set (bits unchanged; as dc_vu1.c qcopy), 4 memory operations per qword instead of 8 */
AI void qrun(dc_vq_t *d, const dc_vq_t *s, uint32_t nq) {
#ifdef DC_VU_SH4
    uint32_t fp, t;
    __asm__ __volatile__(
        "sts fpscr,%[fp]\n\t"
        "mov %[fp],%[t]\n\t"
        "or %[sz],%[t]\n\t"
        "lds %[t],fpscr\n"
        "1:\n\t"
        "fmov @%[s]+,dr0\n\t"
        "fmov @%[s]+,dr2\n\t"
        "dt %[n]\n\t"
        "fmov dr0,@%[d]\n\t"
        "add #8,%[d]\n\t"
        "fmov dr2,@%[d]\n\t"
        "bf.s 1b\n\t"
        "add #8,%[d]\n\t"
        "lds %[fp],fpscr\n"
        : [s] "+r"(s), [d] "+r"(d), [n] "+r"(nq), [fp] "=&r"(fp), [t] "=&r"(t)
        : [sz] "r"(0x100000u)
        : "fr0", "fr1", "fr2", "fr3", "t", "memory");
#else
    memcpy(d, s, 16u * nq);
#endif
}
AI void itof4_x(float *d, const dc_vq_t *x, const float zc) {
    d[0] = (float)(int32_t)x->u[0] * 0.0625f - zc; d[1] = (float)(int32_t)x->u[1] * 0.0625f - zc; d[2] = (float)(int32_t)x->u[2] * 0.0625f;
}
AI uint32_t clipj(const float *p, const float wl) {    /* CLIPw.xyz judgement (|w| = wl) */
    return (p[0] > wl) | (p[0] < -wl) << 1 | (p[1] > wl) << 2 | (p[1] < -wl) << 3 | (p[2] > wl) << 4 | (p[2] < -wl) << 5;
}
AI uint32_t le0(const float d) { const uint32_t u = vu_f2u(d); return (u >> 31) | (((u >> 23) & 255) == 0); }   /* MAC S | Z */
AI void vset(float *d, const float *s) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; }
/* qword moves as 4 explicit loads / stores (a 16-byte memcpy is a newlib call on SH-4; FMOV.S moves bits unchanged) */
AI void vld(float *d, const dc_vq_t *s) { const float a = s->f[0], b = s->f[1], c = s->f[2], e = s->f[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
AI void vst(dc_vq_t *d, const float *s) { const float a = s[0], b = s[1], c = s[2], e = s[3]; d->f[0] = a; d->f[1] = b; d->f[2] = c; d->f[3] = e; }
AI void vcp0(float *d, const float *s) { d[0] = s[0] + 0.0f; d[1] = s[1] + 0.0f; d[2] = s[2] + 0.0f; d[3] = s[3] + 0.0f; }  /* ADD vf0.x */
AI void vlerp(float *d, const float *a, const float *b, const float q) {   /* SUB, MUL q, ADD: (b - a) * q + a */
    for (int k = 0; k < 4; k++) { float t = b[k] - a[k]; t = t * q; d[k] = t + a[k]; }
}
#define LM(a) m[(a) & 0x3FF]
typedef struct {                      /* the library loop's state a clip call reads / changes */
    const dc_vq_t *g; const float (*cq)[4]; const uint32_t *oc; dc_vq_t tag;
    float f16[4], I, Q;
    uint32_t top, n, ret, p4, np, clip;
    uint32_t save_t;                  /* the batch's last clipped triangle: only its register save survives in memory */
} lib_t;
/* clipper (1344-1827) state */
typedef struct {
    dc_vq_t *m; lib_t *L;
    float f10[4], f11[4], f12[4], f13[4], f14[4], f15[4], f16[4], f17[4], f18[4], f19[4], f25[4], f27[4], f28[4];
    uint32_t vi4, vi6, vi8, vi14, link;
} clp_t;
static void c_close(clp_t *restrict c) {       /* 1609: copy the first vertex after the last, flip the polygon buffers */
    dc_vq_t *const restrict m = c->m; const uint32_t top = c->L->top;
    uint32_t a = LM(top + 111).u[0 + 2] & 0xFFFF;
    vld(c->f18, &LM(a)); vld(c->f25, &LM(a + 1)); vld(c->f27, &LM(a + 2)); vld(c->f28, &LM(a + 3));
    vst(&LM(c->vi6), c->f18); vst(&LM(c->vi6 + 1), c->f25); vst(&LM(c->vi6 + 2), c->f27); vst(&LM(c->vi6 + 3), c->f28);
    const uint32_t tg = ((LM(top + 111).u[0] & 0xFFFF) + 1) & 1;
    LM(top + 111).u[0] = tg;
    if (tg) { c->vi14 = top + 432; c->vi6 = top + 384; } else { c->vi14 = top + 384; c->vi6 = top + 432; }
    LM(c->vi14).u[0] = c->vi8 & 0xFFFF;
}
static void c_near_isect(clp_t *restrict c) {  /* 1682: the edge's point at w = VF19.w */
    dc_vq_t *const restrict m = c->m;
    c->f18[3] = c->f19[3] - c->f13[3];
    c->f25[3] = c->f17[3] - c->f13[3];
    const float q = c->L->Q = vu_div(c->f18[3], c->f25[3]);
    c->f25[0] = c->f10[0] * c->f13[3]; c->f25[1] = c->f10[1] * c->f13[3];
    c->f27[0] = c->f14[0] * c->f17[3]; c->f27[1] = c->f14[1] * c->f17[3];
    for (int k = 0; k < 2; k++) { float t = c->f27[k] - c->f25[k]; t = t * q; c->f28[k] = t + c->f25[k]; }
    c->f28[2] = 0.0f + 1.0f;
    for (int k = 0; k < 3; k++) c->f28[k] = c->f28[k] * c->f19[2];
    vst(&LM(c->vi6), c->f28);                                  /* ST (w lane: VF28's, stale) */
    vlerp(c->f28, c->f11, c->f15, q);
    vst(&LM(c->vi6 + 1), c->f28);
    c->f25[2] = m[220].f[2]; c->f25[3] = m[220].f[3];
    for (int k = 0; k < 2; k++) { float t = c->f17[k] - c->f13[k]; t = t * q; t = t + c->f13[k]; c->f25[k] = t * c->f19[2]; }
    c->f27[0] = m[731].f[0]; c->f27[1] = m[731].f[1];
    for (int k = 0; k < 2; k++) { c->f25[k] = c->f25[k] + c->f27[k]; c->f25[k] = c->f25[k] - c->L->I; }
    vst(&LM(c->vi6 + 2), c->f25);                              /* XYZF: near-plane z / fog from mem[220] */
    c->vi8++; c->vi6 += 4;
}
static __attribute__((unused)) void c_near_edge(clp_t *restrict c) {   /* 1633: edge against the near plane (SH-4: near_plane) */
    dc_vq_t *const restrict m = c->m;
    c->L->I = 2048.0f;
    vcp0(c->f10, c->f14); vcp0(c->f11, c->f15); vcp0(c->f12, c->f16); vcp0(c->f13, c->f17);
    vld(c->f14, &LM(c->vi14)); vld(c->f15, &LM(c->vi14 + 1)); vld(c->f16, &LM(c->vi14 + 2)); vld(c->f17, &LM(c->vi14 + 3));
    c->vi14 += 4;
    const uint32_t pb = le0(c->f13[3] - c->f19[3]), cb = le0(c->f17[3] - c->f19[3]);
    if (pb && cb) return;
    if (!pb) {                                                 /* the previous vertex is in front: output it */
        c->f12[0] = c->f12[0] - c->L->I; c->f12[1] = c->f12[1] - c->L->I;
        c->vi8++;
        vst(&LM(c->vi6), c->f10); vst(&LM(c->vi6 + 1), c->f11); vst(&LM(c->vi6 + 2), c->f12); vst(&LM(c->vi6 + 3), c->f13);
        c->vi6 += 4;
        if (!cb) return;
    }
    LM(c->L->top + 111).u[1] = c->link;
    c_near_isect(c);
}
static void c_xy_isect(clp_t *restrict c, const int ax) {   /* 1759: the edge's point on the plane VF18.w of axis ax */
    dc_vq_t *const restrict m = c->m;
    c->f18[ax] = c->f12[ax] - c->f18[3];
    c->f25[ax] = c->f16[ax] - c->f12[ax];
    c->f18[ax] = c->f18[ax] * c->L->I;
    const float q = c->L->Q = vu_div(c->f18[ax], c->f25[ax]);
    vlerp(c->f28, c->f10, c->f14, q); vst(&LM(c->vi6), c->f28);
    vlerp(c->f28, c->f11, c->f15, q); vst(&LM(c->vi6 + 1), c->f28);
    vlerp(c->f25, c->f12, c->f16, q); vst(&LM(c->vi6 + 2), c->f25);
    c->vi8++; c->vi6 += 4;
}
static void c_xy_edge(clp_t *restrict c, const uint32_t cbit, const uint32_t pbit, const int ax) {   /* 1710 */
    dc_vq_t *const restrict m = c->m;
    vcp0(c->f10, c->f14); vcp0(c->f11, c->f15); vcp0(c->f12, c->f16);
    vld(c->f14, &LM(c->vi14)); vld(c->f15, &LM(c->vi14 + 1)); vld(c->f16, &LM(c->vi14 + 2));
    c->vi14 += 4;
    const float wl = fabsf(c->f18[3]);
    const uint32_t jc = clipj(c->f16, wl), jp = clipj(c->f12, wl);
    c->L->clip = ((c->L->clip << 12) | jc << 6 | jp) & 0xFFFFFF;
    const uint32_t f = jc << 6 | jp;
    if (f & pbit) { if (f & cbit) return; }
    else {
        vst(&LM(c->vi6), c->f10); vst(&LM(c->vi6 + 1), c->f11); vst(&LM(c->vi6 + 2), c->f12);
        c->vi6 += 4; c->vi8++;
        if (!(f & cbit)) return;
    }
    LM(c->L->top + 111).u[1] = c->link;
    c_xy_isect(c, ax);
}
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* x / y plane in assembly (native_sh4.s vu1n_xyplane): the do c_xy_edge loop of one plane; 1 = not taken (|w| not
 * normal), c / L untouched.  The C loop leaves c->f10-16, f18[ax], f25, f28 behind: nothing reads them after the plane
 * (the next plane reloads f14-16, c_close overwrites f18 / f25 / f27 / f28, the polygon out reads memory only). */
typedef struct { const float *cur; float *out; uint32_t k, ax4, pbit; float w; uint32_t clip; float q; uint32_t nout;
                 uint32_t *link_dst, link; } vu1n_xyp_t;
int vu1n_xyplane(vu1n_xyp_t *a);
#ifdef DC_VU1N_XYCHECK
uint32_t dc_vu1n_xyck[3];           /* tests: planes compared, planes differing, planes not taken */
#endif
static void xy_plane(clp_t *restrict c, uint32_t k, const uint32_t pbit, const int ax) {
    dc_vq_t *const m = c->m;
    const uint32_t top = c->L->top;
    vu1n_xyp_t a = { &LM(c->vi14).f[0], &LM(c->vi6).f[0], k, (uint32_t)ax * 4, pbit, c->f18[3], c->L->clip, c->L->Q, 0,
                     &LM(top + 111).u[1], c->link };
#ifdef DC_VU1N_XYCHECK   /* both ways from the same state: memory TOP+110..TOP+495, clip, Q, vi6 / vi8 / vi14 */
    static dc_vq_t s0[386], s1[386];
    memcpy(s0, &m[top + 110], sizeof s0);
    const int r = vu1n_xyplane(&a);
    if (r) { dc_vu1n_xyck[2]++; do c_xy_edge(c, pbit << 6, pbit, ax); while (--k); return; }
    memcpy(s1, &m[top + 110], sizeof s1); memcpy(&m[top + 110], s0, sizeof s0);
    const uint32_t vi6 = c->vi6, vi8 = c->vi8, vi14 = c->vi14;
    do c_xy_edge(c, pbit << 6, pbit, ax); while (--k);
    dc_vu1n_xyck[0]++;
    if (memcmp(s1, &m[top + 110], sizeof s1) || a.clip != c->L->clip || vu_f2u(a.q) != vu_f2u(c->L->Q)
        || vi6 + 4 * a.nout != c->vi6 || vi8 + a.nout != c->vi8 || vi14 + 4 * a.k != c->vi14) dc_vu1n_xyck[1]++;
#else
    if (vu1n_xyplane(&a)) { do c_xy_edge(c, pbit << 6, pbit, ax); while (--k); return; }
    c->vi14 += 4 * k; c->vi6 += 4 * a.nout; c->vi8 += a.nout; c->L->clip = a.clip; c->L->Q = a.q;
#endif
}
#endif
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* near plane in assembly (native_sh4.s vu1n_nearplane): the do c_near_edge loop.  The C loop leaves c->f10-17, f18.w,
 * f25, f27, f28 and L->I behind: nothing reads them after the loop (c_close overwrites f18 / f25 / f27 / f28, the cull
 * reloads f14-16 and sets L->I, the x / y planes reload f14-16 and copy f10-12 from them). */
typedef struct { const float *cur; float *out; uint32_t k; float f19z, f19w; const dc_vq_t *m220, *m731; float q;
                 uint32_t nout; uint32_t *link_dst, link, f28w; } vu1n_nrp_t;
int vu1n_nearplane(vu1n_nrp_t *a);
#ifdef DC_VU1N_XYCHECK
uint32_t dc_vu1n_nrck[2];           /* tests: near loops compared, differing */
#endif
static void near_plane(clp_t *restrict c, uint32_t k) {
    dc_vq_t *const m = c->m;
    const uint32_t top = c->L->top;
    vu1n_nrp_t a = { &LM(c->vi14).f[0], &LM(c->vi6).f[0], k, c->f19[2], c->f19[3], &m[220], &m[731], c->L->Q, 0,
                     &LM(top + 111).u[1], c->link, vu_f2u(c->f28[3]) };
#ifdef DC_VU1N_XYCHECK   /* both ways from the same state: memory TOP+110..TOP+495 and 220 / 731, Q, vi6 / vi8 / vi14 */
    static dc_vq_t s0[386], s1[386];
    dc_vq_t z0[2], z1[2];
    memcpy(s0, &m[top + 110], sizeof s0); z0[0] = m[220]; z0[1] = m[731];
    vu1n_nearplane(&a);
    memcpy(s1, &m[top + 110], sizeof s1); z1[0] = m[220]; z1[1] = m[731];
    memcpy(&m[top + 110], s0, sizeof s0); m[220] = z0[0]; m[731] = z0[1];
    const uint32_t vi6 = c->vi6, vi8 = c->vi8, vi14 = c->vi14;
    do c_near_edge(c); while (--k);
    dc_vu1n_nrck[0]++;
    if (memcmp(s1, &m[top + 110], sizeof s1) || memcmp(&z1[0], &m[220], 16) || memcmp(&z1[1], &m[731], 16)
        || vu_f2u(a.q) != vu_f2u(c->L->Q) || vi6 + 4 * a.nout != c->vi6 || vi8 + a.nout != c->vi8 || vi14 + 4 * a.k != c->vi14)
        dc_vu1n_nrck[1]++;
#else
    vu1n_nearplane(&a);
    c->vi14 += 4 * k; c->vi6 += 4 * a.nout; c->vi8 += a.nout; c->L->Q = a.q; c->L->I = 2048.0f;
#endif
}
#endif
/* clip setup (1208-1340 after the register save): VF19.w, Q, VF19.z, mem[220].z, mem[TOP+111], polygon buffer A */
AI void clip_setup_c(clp_t *restrict c, lib_t *L, dc_vq_t *m, const dc_vq_t *g, const uint32_t t, const uint32_t top,
                     const uint32_t vi13) {
    float x22[4], x21[4], x26[4], x25[4], x30[4], x29[4];
    c->f19[3] = m[506].f[3];
    L->Q = vu_div(1.0f, c->f19[3]);
    {
        uint32_t w22 = g[3 * t + 2].u[3] & 0x3FFF, w26 = g[3 * t + 5].u[3] & 0x3FFF, w30 = g[3 * t + 8].u[3] & 0x3FFF;
        L->I = 2048.0f;
        for (int k = 0; k < 3; k++) {
            x22[k] = (float)(int32_t)g[3 * t + 2].u[k] * 0.0625f; x26[k] = (float)(int32_t)g[3 * t + 5].u[k] * 0.0625f;
            x30[k] = (float)(int32_t)g[3 * t + 8].u[k] * 0.0625f;
        }
        x22[3] = (float)(int32_t)w22 * 0.0625f; x26[3] = (float)(int32_t)w26 * 0.0625f; x30[3] = (float)(int32_t)w30 * 0.0625f;
        for (int k = 0; k < 4; k++) {
            x21[k] = (float)(int32_t)g[3 * t + 1].u[k]; x25[k] = (float)(int32_t)g[3 * t + 4].u[k]; x29[k] = (float)(int32_t)g[3 * t + 7].u[k];
        }
    }
    c->f19[2] = 0.0f + L->Q;
    {
        const float z10 = m[730].f[2] * c->f19[2];
        m[220].f[2] = z10 + m[731].f[2];                       /* near-plane Z */
    }
    LM(top + 111).u[0] = 0; LM(top + 384).u[0] = 3;
    {   /* polygon buffer A: ST, RGBA (float), XYZF (float), clip; vertex 0 again at the end */
        dc_vq_t *p = &LM(top + 384);
        cpq(&p[1], &g[3 * t]); vst(&p[2], x21); vst(&p[4], L->cq[t]);
        cpq(&p[5], &g[3 * t + 3]); vst(&p[6], x25); vst(&p[8], L->cq[t + 1]);
        cpq(&p[9], &g[3 * t + 6]); vst(&p[10], x29); vst(&p[12], L->cq[t + 2]);
        cpq(&p[13], &g[3 * t]); vst(&p[14], x21); vst(&p[16], L->cq[t]);
        LM(top + 111).u[3] = vi13;
        if (!(vi13 & 16)) { x22[0] -= L->I; x22[1] -= L->I; x26[0] -= L->I; x26[1] -= L->I; x30[0] -= L->I; x30[1] -= L->I; }
        vst(&p[3], x22); vst(&p[7], x26); vst(&p[11], x30); vst(&p[15], x22);
    }
}
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* clip setup in assembly (native_sh4.s vu1n_clipsetup): clip_setup_c, when the triangle's packet qwords do not cover
 * mem[220] (written between the program's reads of them) */
typedef struct { const dc_vq_t *g; const float *cq; dc_vq_t *m, *p, *s111; uint32_t vi13; float q, f19z, f19w; } vu1n_cs_t;
void vu1n_clipsetup(vu1n_cs_t *a);
#ifdef DC_VU1N_XYCHECK
uint32_t dc_vu1n_csck[2];           /* tests: setups compared, differing */
#endif
static void clip_setup(clp_t *restrict c, lib_t *L, dc_vq_t *m, const dc_vq_t *g, const uint32_t t, const uint32_t top,
                       const uint32_t vi13) {
    vu1n_cs_t a = { &g[3 * t], L->cq[t], m, &LM(top + 384), &LM(top + 111), vi13, 0.0f, 0.0f, 0.0f };
#ifdef DC_VU1N_XYCHECK   /* both ways from the same state: memory TOP+110..TOP+495 and 220, Q, I, VF19 */
    static dc_vq_t s0[386], s1[386];
    dc_vq_t z0 = m[220], z1;
    memcpy(s0, &m[top + 110], sizeof s0);
    vu1n_clipsetup(&a);
    memcpy(s1, &m[top + 110], sizeof s1); z1 = m[220];
    memcpy(&m[top + 110], s0, sizeof s0); m[220] = z0;
    clip_setup_c(c, L, m, g, t, top, vi13);
    dc_vu1n_csck[0]++;
    if (memcmp(s1, &m[top + 110], sizeof s1) || memcmp(&z1, &m[220], 16) || vu_f2u(a.q) != vu_f2u(L->Q)
        || vu_f2u(a.f19z) != vu_f2u(c->f19[2]) || vu_f2u(a.f19w) != vu_f2u(c->f19[3]) || L->I != 2048.0f) dc_vu1n_csck[1]++;
#else
    vu1n_clipsetup(&a);
    L->I = 2048.0f; L->Q = a.q; c->f19[2] = a.f19z; c->f19[3] = a.f19w;
#endif
}
#endif
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* polygon out in assembly (native_sh4.s vu1n_polyout): the 1590 loop below over k >= 1 vertices */
void vu1n_polyout(const float *src, uint32_t *dst, uint32_t k);
#ifdef DC_VU1N_XYCHECK
uint32_t dc_vu1n_pock[2];           /* tests: polygons compared (assembly out, C over it), differing */
#endif
#endif
/* the clip path (1186-1297) for triangle t: register save, clipper, the polygon packet */
static void lib_clip(dc_vu1_t *v, lib_t *L, const uint32_t t, const uint32_t vi7) {
    dc_vq_t *const restrict m = v->mem;   /* writes: TOP+110.. scratch, save areas, polygon buffers, pieces, mem[220].z;
                                             never the packet (L->g) or the clip values (L->cq) read here */
    DC_STAT(dc_vu1_stats.lib_clip++);
    SP_T(t16);
    const uint32_t top = L->top, *oc = L->oc;
    const dc_vq_t *const g = L->g;
    const uint32_t vi13 = (oc[t] | oc[t + 1] | oc[t + 2]) & 976;
    const uint32_t vi9 = L->p4, vi4 = L->p4 + 1;
    /* 1190 / 1208: the register save areas (TOP+425-428, TOP+473-495) are written at every clip and read only by
     * its own restore, so the memory after the batch holds the last clip's: written for that triangle only */
    const int save = t == L->save_t;
    if (save) {   /* 1190: VI save (ISWR: 16 bits, zero-extended) */
        dc_vq_t *s = &LM(top + 425);
        s[0].u[0] = L->ret & 0xFFFF; s[0].u[1] = (top + 110) & 0xFFFF; s[0].u[2] = vi13; s[0].u[3] = oc[t + 2];
        s[1].u[0] = oc[t + 1]; s[1].u[1] = oc[t]; s[1].u[2] = vi9 & 0xFFFF;
        s[2].u[0] = vi7; s[2].u[1] = L->np & 0xFFFF; s[2].u[2] = (top + 113 + 3 * (t + 3)) & 0xFFFF; s[2].u[3] = vi4 & 0xFFFF;
        s[3].u[0] = (top + 192 + t + 3) & 0xFFFF; s[3].u[1] = (L->n - 2 - t) & 0xFFFF;
    }
    float f13[4], f14[4], f15[4], f18[4], f19[4];
    const float zc = v->vf[17][2];
    itof4_x(f13, &g[2], zc); f13[3] = v->vf[13][3];
    itof4_x(f14, &g[5], zc); f14[3] = v->vf[14][3];
    itof4_x(f15, &g[3 * t + 8], zc); f15[3] = v->vf[15][3];
    f18[0] = v->vf[18][0]; f18[1] = v->vf[18][1]; f18[2] = v->vf[18][2]; f18[3] = m[731].f[3];
    vld(f19, &L->tag);
    if (save) {   /* 1208: VF31 .. VF9 to TOP+473 .. */
        dc_vq_t *s = &LM(top + 473);
        vst(&s[0], L->cq[t + 2]); cpq(&s[1], &g[3 * t + 8]); cpq(&s[2], &g[3 * t + 7]); cpq(&s[3], &g[3 * t + 6]);
        vst(&s[4], L->cq[t + 1]); cpq(&s[5], &g[3 * t + 5]); cpq(&s[6], &g[3 * t + 4]); cpq(&s[7], &g[3 * t + 3]);
        vst(&s[8], L->cq[t]); cpq(&s[9], &g[3 * t + 2]); cpq(&s[10], &g[3 * t + 1]); cpq(&s[11], &g[3 * t]);
        vst(&s[12], f19); vst(&s[13], f18); vst(&s[14], v->vf[17]); vst(&s[15], L->f16); vst(&s[16], f15); vst(&s[17], f14); vst(&s[18], f13);
        vst(&s[19], v->vf[12]); vst(&s[20], v->vf[11]); vst(&s[21], v->vf[10]); vst(&s[22], v->vf[9]);
    }
    /* clipper (1344): the degenerate-triangle test (MAC & 13 == 13 after SUB.xyz) never holds: Zw stays clear */
    clp_t C; clp_t *const c = &C;
    c->m = m; c->L = L; c->vi4 = vi4; c->vi8 = 0;
    vset(c->f18, f18); vset(c->f19, f19);
    vld(c->f28, &g[3 * t + 6]);                                /* VF28 = ST of vertex t + 2: a near point's ST w lane */
    for (int k = 0; k < 4; k++) c->f10[k] = c->f11[k] = 0.0f;   /* the rest: written before any read */
    vld(c->f25, &g[3 * t + 4]); vset(c->f27, L->cq[t + 1]);
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    if (220 - (top + 113 + 3 * t) > 8) clip_setup(c, L, m, g, t, top, vi13);   /* else the packet qwords cover mem[220] */
    else
#endif
    clip_setup_c(c, L, m, g, t, top, vi13);
    c->vi14 = top + 384; c->vi6 = top + 432;
    int out = 1;
    SP_ACC(16, t16); SP_T(t17);
    if (vi13 & 16) {                                           /* near plane (1431), then the winding cull (1787) */
        uint32_t k = LM(c->vi14).u[0] & 0xFFFF; c->vi14++;
        if (k) {
            LM(c->vi6).u[0] = 0; c->vi6++; c->vi8 = 0; LM(top + 111).u[2] = c->vi6 & 0xFFFF;
            c->f19[3] = m[506].f[3];
            vld(c->f14, &LM(c->vi14)); vld(c->f15, &LM(c->vi14 + 1)); vld(c->f16, &LM(c->vi14 + 2)); vld(c->f17, &LM(c->vi14 + 3));
            c->vi14 += 4;
            c->link = 1450;
#if defined(DC_VU_SH4) && DC_VU1N_ASM
            near_plane(c, k);
#else
            do c_near_edge(c); while (--k);
#endif
        }
        LM(top + 111).u[3] = 960;
        c_close(c);
        {   /* 1787: cull by the winding of the first three vertices (cullsign mem[506].z, odd triangles flipped) */
            const uint32_t k2 = LM(c->vi14).u[0] & 0xFFFF;
            L->I = -1.0f;
            if (k2) {
                c->f28[2] = m[506].f[2];
                if (!(((vu_f2u(1.0f * c->f28[2]) >> 23) & 255) == 0)) {
                    const uint32_t par = ((LM(top + 110).u[1] & 0xFFFF) - (LM(top + 110).u[2] & 0xFFFF)) & 1;
                    vld(c->f14, &LM(c->vi14 + 3)); vld(c->f15, &LM(c->vi14 + 7)); vld(c->f16, &LM(c->vi14 + 11));
                    for (int j = 0; j < 3; j++) { c->f25[j] = c->f15[j] - c->f14[j]; c->f27[j] = c->f16[j] - c->f14[j]; }
                    if (par) c->f28[2] = c->f28[2] * L->I;
                    const float a0 = c->f25[1] * c->f27[2], a1 = c->f25[2] * c->f27[0], a2 = c->f25[0] * c->f27[1];
                    c->f18[0] = a0 - c->f27[1] * c->f25[2]; c->f18[1] = a1 - c->f27[2] * c->f25[0]; c->f18[2] = a2 - c->f27[0] * c->f25[1];
                    if (le0(c->f18[2] * c->f28[2])) c->vi8 = 0;
                }
            }
        }
        out = c->vi8 != 0;
    }
    SP_ACC(17, t17); SP_T(t18);
    if (out) {
        static const struct { uint16_t bit, pbit, ax, neg, link; } pl[4] = {
            { 128, 2, 0, 1, 1488 }, { 64, 1, 0, 0, 1520 }, { 512, 8, 1, 1, 1552 }, { 256, 4, 1, 0, 1584 } };
        for (int p = 0; p < 4; p++) {                          /* 1462: -x, +x, -y, +y planes the outcodes cross */
            L->I = -1.0f;
            c->f18[3] = m[731].f[3];
            const uint32_t mk = LM(top + 111).u[3] & 0xFFFF;
            if (pl[p].neg) c->f18[3] = c->f18[3] * L->I;
            if (!(mk & pl[p].bit)) continue;
            uint32_t k = LM(c->vi14).u[0] & 0xFFFF; c->vi14++;
            if (k) {
                LM(c->vi6).u[0] = 0; c->vi6++; c->vi8 = 0; LM(top + 111).u[2] = c->vi6 & 0xFFFF;
                vld(c->f14, &LM(c->vi14)); vld(c->f15, &LM(c->vi14 + 1)); vld(c->f16, &LM(c->vi14 + 2));
                c->vi14 += 4;
                c->link = pl[p].link;
#if defined(DC_VU_SH4) && DC_VU1N_ASM
                xy_plane(c, k, pl[p].pbit, pl[p].ax);
#else
                do c_xy_edge(c, (uint32_t)pl[p].pbit << 6, pl[p].pbit, pl[p].ax); while (--k);
#endif
            }
            c_close(c);
        }
        SP_ACC(18, t18); SP_T(t19);
        {   /* 1590: the polygon out: ST, RGBA FTOI0, XYZF + 2048 FTOI4 */
            uint32_t k = LM(c->vi14).u[0] & 0xFFFF; c->vi14++;
            c->vi8 = k;
            L->I = 2048.0f;
            uint32_t o = c->vi4;
#if defined(DC_VU_SH4) && DC_VU1N_ASM && !defined(DC_VU1N_XYCHECK)
            if (k) { vu1n_polyout(&LM(c->vi14).f[0], &LM(o).u[0], k); c->vi14 += 4 * k; k = 0; }
#elif defined(DC_VU_SH4) && DC_VU1N_ASM
            if (k) {   /* tests: both ways from the same state, the piece buffer compared */
                static dc_vq_t s0[3 * 16];
                const uint32_t kk = k < 16 ? k : 16;
                vu1n_polyout(&LM(c->vi14).f[0], &LM(o).u[0], kk);
                memcpy(s0, &LM(o), 48 * kk);
                dc_vu1n_pock[0]++;
                for (uint32_t i = 0; i < kk; i++) {
                    float s1[4], s2[4];
                    vld(s1, &LM(c->vi14 + 4 * i + 1)); vld(s2, &LM(c->vi14 + 4 * i + 2));
                    s2[0] = s2[0] + 2048.0f; s2[1] = s2[1] + 2048.0f;
                    for (int j = 0; j < 4; j++) { s1[j] = vu_ftoi(s1[j], 1.0f); s2[j] = vu_ftoi(s2[j], 16.0f); }
                    if (memcmp(&s0[3 * i], &LM(c->vi14 + 4 * i), 16) || memcmp(&s0[3 * i + 1], s1, 16) || memcmp(&s0[3 * i + 2], s2, 16)) {
                        dc_vu1n_pock[1]++; break;
                    }
                }
            }
#endif
            for (; k; k--) {
                float s0[4], s1[4], s2[4];
                vld(s0, &LM(c->vi14)); vld(s1, &LM(c->vi14 + 1)); vld(s2, &LM(c->vi14 + 2));
                c->vi14 += 4;
                s2[0] = s2[0] + L->I; s2[1] = s2[1] + L->I;
                for (int j = 0; j < 4; j++) { s1[j] = vu_ftoi(s1[j], 1.0f); s2[j] = vu_ftoi(s2[j], 16.0f); }
                vst(&LM(o), s0); vst(&LM(o + 1), s1); vst(&LM(o + 2), s2); o += 3;
            }
        }
        SP_ACC(19, t19);
    }
    /* 1278: the polygon packet: tag, NLOOP | EOP, PRE / PRIM from mem[220].y; XGKICK; next piece buffer */
    SP_T(t20);
    cpq(&LM(vi9), &L->tag); LM(vi9).u[0] = (c->vi8 | 0x8000) & 0xFFFF; LM(vi9).u[1] = m[220].u[1];
    kick_fan(v, vi9, c->vi8 & 0x7FFF);             /* direct TA as a triangle fan when gs_pvr.c takes it, else XGKICK */
    SP_ACC(20, t20);
    L->np++;
    L->p4 = top + 224 + (L->np & 1) * 80;
}
/* Relaxed library (rx_on): triangle t with a vertex behind the w plane, clipped against that plane alone in clip space
 * (the x / y planes are the PVR's), culled as the library's clipper culls (winding of the first three polygon vertices,
 * cullsign mem[506].z, odd triangles flipped), sent to the TA as a fan packet in the piece buffer.  Front vertices are
 * the packet's own qwords less their ADC bit (clip setup's w & 0x3FFF); a new vertex on edge A (front) -> B:
 * clip xy, S / Q, T / Q and RGBA linear in clip space at w = VF16.w, then as the clipper's near-plane vertex
 * (c_near_isect): Q = 1 / VF16.w, x y = clip * Q + mem[731], S T = (S / Q) * Q, Z = mem[730].z * Q + mem[731].z (clip setup's mem[220].z), F = mem[220].w, FTOI4.
 * 0 = not done (a vertex with |Q| beyond 2^60, or the TA did not take it; nothing written that counts): lib_clip. */
static int near_fast(dc_vu1_t *v, lib_t *L, const uint32_t t) {
#if DC_VU1_TA
    dc_vq_t *const m = v->mem;
    const float *const K = kc.K2;
    const dc_vq_t *const g = L->g;
    const float g3 = L->f16[3], qn = 1.0f / g3, zn = m[730].f[2] * qn + m[731].f[2];
    const uint32_t fn = vu_f2u(vu_ftoi(m[220].f[3], 16.0f));
    float sv[3][2], xy[4][2];
    uint32_t fr[3];
    for (int k = 0; k < 3; k++) {
        const dc_vq_t *const st = &g[3 * (t + k)];
        const float Q = st->f[2];
        if (!(fabsf(Q) < 0x1p60f)) return 0;
        fr[k] = !(L->oc[t + k] & 16);
        sv[k][0] = st->f[0] / Q; sv[k][1] = st->f[1] / Q;
    }
    const uint32_t pt = L->p4;
    dc_vq_t *o = &m[pt + 1];
    uint32_t no = 0;
    for (int k = 0; k < 3; k++) {
        const int k1 = k == 2 ? 0 : k + 1;
        const uint32_t ia = t + k, ib = t + k1;
        if (fr[k]) {                                       /* the front vertex as the program wrote it */
            cpq(&o[0], &g[3 * ia]); cpq(&o[1], &g[3 * ia + 1]); cpq(&o[2], &g[3 * ia + 2]);
            o[2].u[3] &= 0x3FFF;                           /* F alone, as clip_setup: the vertex's ADC is a strip triangle's
                                                            * backface bit (computed with the vertices behind the camera) */
            const float *c = L->cq[ia], Q = g[3 * ia].f[2];
            xy[no][0] = c[0] * Q + K[25]; xy[no][1] = c[1] * Q + K[27];
            o += 3; no++;
        }
        if (fr[k] != fr[k1]) {                             /* the edge crosses w = VF16.w */
            const uint32_t a = fr[k] ? ia : ib, b = fr[k] ? ib : ia;
            const int ka = fr[k] ? k : k1, kb = fr[k] ? k1 : k;
            const float *A = L->cq[a], *B = L->cq[b];
            const float u = (A[3] - g3) / (A[3] - B[3]);
            const float c0 = A[0] + (B[0] - A[0]) * u, c1 = A[1] + (B[1] - A[1]) * u;
            const float x = c0 * qn + K[25], y = c1 * qn + K[27];
            const float ss = sv[ka][0] + (sv[kb][0] - sv[ka][0]) * u, tt = sv[ka][1] + (sv[kb][1] - sv[ka][1]) * u;
            o[0].f[0] = ss * qn; o[0].f[1] = tt * qn; o[0].f[2] = qn; o[0].u[3] = g[3 * a].u[3];
            for (int j = 0; j < 4; j++) {
                const float ca = (float)(int32_t)g[3 * a + 1].u[j], cb = (float)(int32_t)g[3 * b + 1].u[j];
                o[1].u[j] = (uint32_t)(int32_t)(ca + (cb - ca) * u);
            }
            o[2].u[0] = vu_f2u(vu_ftoi(x, 16.0f)); o[2].u[1] = vu_f2u(vu_ftoi(y, 16.0f)); o[2].u[2] = vu_f2u(vu_ftoi(zn, 16.0f));
            o[2].u[3] = fn;
            xy[no][0] = x; xy[no][1] = y;
            o += 3; no++;
        }
    }
    {   /* every vertex beyond one window plane: nothing visible (the clipper's window planes would empty it) */
        const float wl = fabsf(m[731].f[3]), zc = v->vf[17][2], lo = zc - wl, hi = zc + wl;
        uint32_t and_ = 15;
        for (uint32_t k = 0; k < no; k++)
            and_ &= (uint32_t)(xy[k][0] < lo) | (uint32_t)(xy[k][0] > hi) << 1 | (uint32_t)(xy[k][1] < lo) << 2 | (uint32_t)(xy[k][1] > hi) << 3;
        if (and_) { dc_vu1_stats.lib_clip++; return 1; }
    }
    {   /* the clipper's winding cull (1787) */
        const float cs = m[506].f[2];
        if (((vu_f2u(cs) >> 23) & 255) != 0) {
            const float e = (xy[1][0] - xy[0][0]) * (xy[2][1] - xy[0][1]) - (xy[2][0] - xy[0][0]) * (xy[1][1] - xy[0][1]);
            if (le0(e * ((t & 1) ? -cs : cs))) { dc_vu1_stats.lib_clip++; return 1; }
        }
    }
    cpq(&m[pt], &L->tag); m[pt].u[0] = no | 0x8000; m[pt].u[1] = m[220].u[1];
    if (!ta_direct(v, pt, no, 1)) return 0;
    DC_STAT(dc_vu1_stats.lib_clip++);
    L->np++;
    L->p4 = L->top + 224 + (L->np & 1) * 80;
    return 1;
#else
    (void)v; (void)L; (void)t; return 0;
#endif
}
/* a strip piece: nv vertices from vertex s0 into the piece buffer, tag, kick (TA or XGKICK) */
static void lib_piece(dc_vu1_t *v, lib_t *L, const uint32_t s0, const uint32_t nv) {
    dc_vq_t *const m = v->mem;
    fan_close();
    const uint32_t pt = L->p4;
    qrun(&m[pt + 1], &L->g[3 * s0], 3 * nv);
    cpq(&m[pt], &L->tag); m[pt].u[0] = nv | 0x8000;
    kick(v, pt, nv);
    L->np++;
    L->p4 = L->top + 224 + (L->np & 1) * 80;
}
/* a relaxed piece the TA did not take (triangles t0 .. t0 + nt - 1, none with a vertex behind): as the exact loop
 * does them -- pieces of the triangles inside the window, the others clipped at the window planes (or dropped) */
static void lib_redo(dc_vu1_t *v, lib_t *L, const uint32_t t0, const uint32_t nt) {
    dc_vq_t *const m = v->mem;
    const dc_vq_t *const g = L->g;
    const uint32_t *const oc = L->oc, top = L->top, n = L->n;
    uint32_t cnt = 0, s0 = 0;
    for (uint32_t t = t0; t < t0 + nt; t++) {
        const uint32_t a = oc[t], b = oc[t + 1], cc = oc[t + 2], o = (a | b | cc) & 976;
        if (!o) { if (!cnt) { s0 = t; cnt = 2; } else cnt++; continue; }
        if (cnt) { lib_piece(v, L, s0, cnt + 1); cnt = 0; }
        m[top + 110].u[2] = (n - 2 - t) & 0xFFFF;
        if ((g[3 * t + 8].u[3] & 0x8000) || (a & b & cc & 960)) continue;
        lib_clip(v, L, t, 960);
    }
    if (cnt) lib_piece(v, L, s0, cnt + 1);
}
/* the end of a run of inside triangles (cnt vertices from t0, in the piece buffer at pt): relaxed (om 16) to the TA,
 * else (or not taken) as the exact loop */
AI void lib_pend(dc_vu1_t *v, lib_t *L, const uint32_t pt, const uint32_t t0, const uint32_t cnt, const uint32_t om) {
    if (om == 16) {
        if (!kick_ta(v, pt, cnt)) { lib_redo(v, L, t0, cnt - 2); return; }
    } else kick(v, pt, cnt);
    L->np++;
    L->p4 = L->top + 224 + (L->np & 1) * 80;
}
/* The drawn-area window (gs_pvr_vu_window: x0 x1 y0 y1 in screen units, depth-fit Q lo hi) for the drop tests below.
 * A cached copy from the last successful query only pre-selects: a batch is dropped only after a fresh query (the state,
 * the target, its scene, the fit as they are now) agrees; the copy is asked again after 256 uses (a target change
 * could leave it never pre-selecting).  Unknown (dirty state, off-target, no open scene): asked again after 16 batches. */
static struct { float r[6]; uint32_t ok, wait; int32_t ri[4]; } wc;   /* ri: xy_out_iv's x0 x1 y0 y1 of r */
static uint32_t sph_ok;                                      /* the sphere test's planes are the cached window's (below) */
static int win_now(const uint32_t *tag, vwin_t *q) {          /* a fresh query (refreshes the cache) */
    q->tag = tag;
    if (!gs_pvr_vu_window || !dc_vu1_caller_fp(win_fn, q)) return 0;
    if ((wc.r[0] != q->r[0]) | (wc.r[1] != q->r[1]) | (wc.r[2] != q->r[2]) | (wc.r[3] != q->r[3])) sph_ok = 0;
#pragma GCC unroll 6
    for (int k = 0; k < 6; k++) wc.r[k] = q->r[k];
#pragma GCC unroll 4
    for (int k = 0; k < 4; k++) wc.ri[k] = (int32_t)(wc.r[k] * 16.0f);
    wc.ok = 256;
    return 1;
}
static __attribute__((noinline)) const float *win_pre_ask(const uint32_t *tag) {   /* win_pre with the cached copy used up */
    if (wc.wait) { wc.wait--; return NULL; }
    vwin_t q;
    if (win_now(tag, &q)) return wc.r;
    wc.wait = 16;
    return NULL;
}
AI const float *win_pre(const uint32_t *tag) {                 /* the cached window, NULL = none yet */
    if (__builtin_expect(wc.ok, 1)) { wc.ok--; return wc.r; }
    return win_pre_ask(tag);
}
/* dc_vu1.h "Batch spheres against the drawn area".  In grid units (a centre is three integers).  Plane k (0-3: x0 x1 y0
 * y1): p[k] = a b c -n d, a x + b y + c z + d > 0 beyond edge k (times w > 0), n = |a b c| rounded up, d less the float
 * slack, 2^-17 of the terms' magnitudes over the whole grid (both FP modes, the kernels' own evaluation and FIPR
 * included): the whole sphere is beyond when a x + b y + c z - n R + d > 0.  w: the w row, its n and slack.  Set once
 * per packet and window */
dc_vu1n_sph_key_t dc_vu1n_sph_key;
static struct { float p[4][5]; float L[3][4], w[6]; } sph;
void dc_vu1n_sph_set(const float L[3][4], const float *g) {
    const float s = g[3], gx = g[0], gy = g[1], gz = g[2], e = 65536.0f * s;
    const float mx = fabsf(gx) + e, my = fabsf(gy) + e, mz = fabsf(gz) + e;
    float *o = sph.L[0];                         /* the rows in grid units: x y z 1, then the magnitudes in w[3..5] */
#pragma GCC unroll 3
    for (int k = 0; k < 3; k++, o += 4) {
        const float a = L[k][0], b = L[k][1], c = L[k][2], d = L[k][3];
        o[0] = a * s; o[1] = b * s; o[2] = c * s; o[3] = ((a * gx + b * gy) + c * gz) + d;
        sph.w[3 + k] = ((fabsf(a) * mx + fabsf(b) * my) + fabsf(c) * mz) + fabsf(d);
    }
    o -= 4;
    sph.w[0] = __builtin_sqrtf((o[0] * o[0] + o[1] * o[1]) + o[2] * o[2]) * 1.0001f; sph.w[1] = sph.w[5] * 0x1p-17f;
    sph_ok = 0;
    dc_vu1n_sph_key.grid = g;
}
static __attribute__((noinline)) void sph_planes(const float *r) {
    const float *const W = sph.L[2];
    float *p = sph.p[0];
#pragma GCC unroll 4
    for (int k = 0; k < 4; k++, p += 5) {        /* x0 w - x, x - x1 w, .. */
        const float *const A = sph.L[k >> 1];
        const float e = (k & 1) ? -r[k] : r[k];
        float a = e * W[0], b = e * W[1], c = e * W[2], d = e * W[3];
        if (k & 1) { a += A[0]; b += A[1]; c += A[2]; d += A[3]; } else { a -= A[0]; b -= A[1]; c -= A[2]; d -= A[3]; }
        p[0] = a; p[1] = b; p[2] = c;
        p[3] = __builtin_sqrtf((a * a + b * b) + c * c) * -1.0001f;
        p[4] = d - (fabsf(e) * sph.w[5] + sph.w[3 + (k >> 1)]) * 0x1p-17f;
    }
    sph_ok = 1;
}
static __attribute__((noinline)) int sph_sure(const uint32_t *tag, const dc_nnmesh_pk_t *t, const float lo, const float hi) {
    const float *const W = sph.L[2], e = (float)t->r * sph.w[0] + sph.w[1];
    const float w = ((W[0] * (float)t->q[0] + W[1] * (float)t->q[1]) + W[2] * (float)t->q[2]) + W[3], w0 = w - e, w1 = w + e;
    if (!((w0 > lo) & (w1 < hi))) return 0;
    vwin_t q;
    if (!win_now(tag, &q) || !sph_ok) return 0;             /* (not ok: another window) */
    return (w1 * q.r[4] < 0.9999f) & (w0 * q.r[5] > 1.0001f);        /* Q = 1 / w inside (lo, hi) for every vertex (q_in) */
}
#ifdef DC_VU1N_TA_CAP
int dc_vu1n_sph_no;                      /* tests/vu1/sdview.c: without the sphere test */
#endif
int dc_vu1n_sph_out(const uint32_t *tag, const struct dc_nnmesh_pk *t, const float lo, const float hi) {
#ifdef DC_VU1N_TA_CAP
    if (dc_vu1n_sph_no) return 0;
#endif
    const float *const r = win_pre(tag);
    if (!r) return 0;
    if (__builtin_expect(!sph_ok, 0)) sph_planes(r);
    const float *p = sph.p[0];
    uint32_t o = 0;
#ifdef DC_VU_SH4
    register float x __asm__("fr0") = (float)t->q[0], y __asm__("fr1") = (float)t->q[1], z __asm__("fr2") = (float)t->q[2],
                   R __asm__("fr3") = (float)t->r;
#define SPH_P "fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\tfmov.s @%[p]+,fr7\n\tfmov.s @%[p]+,fr8\n\t" \
              "fipr fv0,fv4\n\tfadd fr7,fr8\n\tfcmp/gt fr9,fr8\n\trotcl %[o]\n\t"
    __asm__("fldi0 fr9\n\t" SPH_P SPH_P SPH_P SPH_P : [p] "+r"(p), [o] "+r"(o) : "f"(x), "f"(y), "f"(z), "f"(R), "m"(sph)
            : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "t");
#undef SPH_P
#else
    const float x = (float)t->q[0], y = (float)t->q[1], z = (float)t->q[2], R = (float)t->r;
    for (int k = 0; k < 4; k++, p += 5) o |= (uint32_t)((((p[0] * x + p[1] * y) + p[2] * z) + p[3] * R) + p[4] > 0.0f);
#endif
    return __builtin_expect(o, 0) ? sph_sure(tag, t, lo, hi) : 0;    /* (NaN: 0) */
}
/* The library's output for a batch (relaxed: the clipper cuts only w, vi7 = 16; near_fast / lib_clip): front vertices
 * as pass 2 wrote them (XYZF2), near-plane vertices at clip_lerp * (1 / VF16.w) + VF27 (c_near_isect, near_fast), the
 * lerp of two vertices' clip values: beyond an edge when every vertex's clip * (1 / VF16.w) + VF27 is, by more than the
 * lerp's rounding (2^-20 x the largest magnitude).  1 = every output vertex beyond the same edge of r. */
AI int lib_out(const dc_vq_t *g, const float (*cq)[4], const uint32_t *oc, const uint32_t n, const float *r, const float qn,
               const float *K, const int mixed) {
    const int32_t x0 = (int32_t)(r[0] * 16.0f), x1 = (int32_t)(r[1] * 16.0f), y0 = (int32_t)(r[2] * 16.0f), y1 = (int32_t)(r[3] * 16.0f);
    uint32_t a = 15;
    for (uint32_t i = 0; i < n && a; i++)
        if (!(oc[i] & 16)) {
            const int32_t X = (int32_t)g[3 * i + 2].u[0], Y = (int32_t)g[3 * i + 2].u[1];
            a &= (uint32_t)(X < x0) | (uint32_t)(X > x1) << 1 | (uint32_t)(Y < y0) << 2 | (uint32_t)(Y > y1) << 3;
        }
    if (a && mixed) {
        float lx = 3e38f, hx = -3e38f, ly = 3e38f, hy = -3e38f;
        for (uint32_t i = 0; i < n; i++) {
            const float x = cq[i][0] * qn + K[25], y = cq[i][1] * qn + K[27];
            if (!(fabsf(x) < 0x1p100f && fabsf(y) < 0x1p100f)) return 0;
            lx = x < lx ? x : lx; hx = x > hx ? x : hx; ly = y < ly ? y : ly; hy = y > hy ? y : hy;
        }
        const float e = (fmaxf(fmaxf(fabsf(lx), fabsf(hx)), fmaxf(fabsf(ly), fabsf(hy))) + 2.0f * fmaxf(fabsf(K[25]), fabsf(K[27])))
                      * 0x1p-20f;
        a &= (uint32_t)(hx + e < r[0]) | (uint32_t)(lx - e > r[1]) << 1 | (uint32_t)(hy + e < r[2]) << 2 | (uint32_t)(ly - e > r[3]) << 3;
    }
    return a != 0;
}
/* ... and its Q values leave the depth fit alone: front vertices' Q strictly inside (r[4], r[5]), the near-plane Q
 * (1 / VF16.w) not above r[5] (the fit moves only on a new extreme) */
AI int lib_qin(const dc_vq_t *g, const uint32_t *oc, const uint32_t n, const float *r, const float qn, const int mixed) {
    const float lo = r[4], hi = r[5];
    if (mixed && !(qn > lo && qn <= hi)) return 0;
    for (uint32_t i = 0; i < n; i++)
        if (!(oc[i] & 16)) { const float q = g[3 * i].f[2]; if (q > 0.0f && !(q > lo && q < hi)) return 0; }
    return 1;
}
/* pass 2's packet (every w in front, inside the guard band): every triangle ADC (the program's backface test: nothing
 * drawn); every Q > 0 strictly inside the depth-fit extremes r[4], r[5] (the packet leaves the fit alone) */
AI int all_adc(const dc_vq_t *o0, const uint32_t n) {
    if (n < 3) return 0;
    uint32_t a = 0x8000;
    for (uint32_t i = 2; i < n && a; i++) a &= o0[3 * i + 2].u[3];
    return a != 0;
}
AI int q_in(const dc_vq_t *o0, const uint32_t n, const float *r) {
    const float lo = r[4], hi = r[5];
    for (uint32_t i = 0; i < n; i++) { const float q = o0[3 * i].f[2]; if (q > 0.0f && !(q > lo && q < hi)) return 0; }
    return 1;
}
#if DC_VU1_TA
/* lib_emit's drop test (below; also dc_sd.c's near-plane batches): relaxed, clipping on, the piece buffers free of
 * cached constants, every output vertex beyond one edge of the drawn area and the depth fit left alone (cull_lib) */
AI int lib_cull(dc_vq_t *m, const uint32_t top, const dc_vq_t *g, const float (*cq)[4], const uint32_t *oc, const uint32_t n,
                const uint32_t front, const float f16w, const float *K) {
    if (!(rx_on(m) && (m[220].u[0] & m[221].u[0] & 0xFFFF) && !kc_hit(top + 224, top + 495))) return 0;
    const float *r = win_pre(m[top + 112].u), qn = 1.0f / f16w;
    const int mixed = front < n;
    vwin_t w;
    if (!(r && lib_out(g, cq, oc, n, r, qn, K, mixed) && win_now(m[top + 112].u, &w)
          && lib_out(g, cq, oc, n, w.r, qn, K, mixed) && lib_qin(g, oc, n, w.r, qn, mixed))) return 0;
    DC_STAT(dc_vu1_stats.cull_lib++);
    return 1;
}
#endif
/* returns 0 (done, after the triangle loop), 2 (done, an exit before it: the program's VF registers stay) */
static int lib_emit(dc_vu1_t *v, const uint32_t top, const uint32_t n, const uint32_t gsum, const float (*cq)[4], const float *f16,
                    const uint32_t ret, float *q, float *ii) {
    dc_vq_t *const m = v->mem;
    const uint32_t P = top + 112;
    const dc_vq_t *const g = &m[P + 1];                  /* vertex i: ST g[3i], RGBAQ g[3i+1], XYZF2 g[3i+2] */
    const float wl = fabsf(m[731].f[3]), zc = v->vf[17][2];
    uint32_t oc[NV_MAX], jj[NV_MAX], front = 0;
    /* window outcodes on the packet's integers: ITOF4(x) - zc > wl <=> x > 16 (zc + wl) (and < -wl, z against +-16 wl)
     * when 16 zc and 16 wl are integers below 2^22: below 2^24 the ITOF4 and the subtraction are exact near the
     * thresholds, and anything rounded is >= 2^19 away from them; else the float compares (CLIPw) as the library */
    const float zs = zc * 16.0f, ws = wl * 16.0f;
    if (fabsf(zc) < 262144.0f && wl < 262144.0f && zs == (float)(int32_t)zs && ws == (float)(int32_t)ws) {
        const int32_t zi = (int32_t)zs, wi = (int32_t)ws, hx = zi + wi, lx = zi - wi;
        for (uint32_t i = 0; i < n; i++) {
            const int32_t x = (int32_t)g[3 * i + 2].u[0], y = (int32_t)g[3 * i + 2].u[1], z = (int32_t)g[3 * i + 2].u[2];
            const uint32_t j = (uint32_t)(x > hx) | (uint32_t)(x < lx) << 1 | (uint32_t)(y > hx) << 2 | (uint32_t)(y < lx) << 3
                             | (uint32_t)(z > wi) << 4 | (uint32_t)(z < -wi) << 5, b = vsgn(cq[i][3] - f16[3]);
            front += !b;
            oc[i] = j << 6 | b << 4; jj[i] = j;
        }
    } else
        for (uint32_t i = 0; i < n; i++) {
            float X[3];
            itof4_x(X, &g[3 * i + 2], zc);
            const uint32_t j = clipj(X, wl), b = vsgn(cq[i][3] - f16[3]);
            front += !b;
            oc[i] = j << 6 | b << 4; jj[i] = j;
        }
    m[top + 110].u[0] = P & 0xFFFF;
    if (gsum && front) m[top + 110].u[1] = (n - 2) & 0xFFFF;
    if (!(gsum && front && n >= 3)) { m[P].u[0] = 0x8000; fan_close(), dc_vu1_xgkick(v, P); return 2; }
    lib_t L;
    L.g = g; L.cq = cq; L.oc = oc; L.tag = m[P]; vset(L.f16, f16); L.I = *ii; L.Q = *q;
    L.top = top; L.n = n; L.ret = ret; L.p4 = top + 224; L.np = 0;
    L.clip = ((v->clip << 12) | jj[0] << 6) & 0xFFFFFF;
    L.clip = ((L.clip << 12) | jj[1] << 6) & 0xFFFFFF;
    L.save_t = ~0u;                                       /* the last triangle the loop below clips */
    uint32_t lastclip = 0;
#if DC_VU1_TA
    /* relaxed (direct TA path, clipping on): every vertex the triangle loop would send beyond one edge of the drawn area
     * and the depth fit left alone -> what the loop leaves without its pieces: TOP+110.z of the last triangle with a
     * vertex behind, CLIP, the closing empty packet when that triangle is the last, the loop's registers below; Q / I as
     * near_fast leaves them.  Not when the piece buffers / save areas (TOP+224..495) hold a cached constant. */
    {
        if (lib_cull(m, top, g, cq, oc, n, front, f16[3], kc.K2)) {
            uint32_t tl = n - 2;
            while (tl-- > 0 && !((oc[tl] | oc[tl + 1] | oc[tl + 2]) & 16)) {}
            if (tl < n - 2) m[top + 110].u[2] = (n - 2 - tl) & 0xFFFF;
            L.clip = (jj[n - 2] << 18 | jj[n - 1] << 6) & 0xFFFFFF;
            fan_close();
            if (tl == n - 3) {                                /* the last triangle ends no piece: the empty packet */
                lastclip = !(oc[tl] & oc[tl + 1] & oc[tl + 2] & 16);
                m[P].u[0] = 0x8000; dc_vu1_xgkick(v, P);
            }
            goto regs;
        }
    }
#endif
    /* relaxed (rx_on): only w is clipped here; a triangle with x / y beyond the window joins a piece for the TA */
    const uint32_t om = rx_on(m) ? 16u : 976u;
    if (m[220].u[0] & m[221].u[0] & 0xFFFF)
        for (uint32_t t = n - 2; t-- > 0;) {
            const uint32_t a = oc[t], b = oc[t + 1], cc = oc[t + 2], o = (a | b | cc) & om;
            if (!o) continue;
            if (o & 16) { if (a & b & cc & 16) continue; }
            else if ((g[3 * t + 8].u[3] & 0x8000) || (a & b & cc & 960)) continue;
            L.save_t = t; break;
        }
    /* an open strip piece is cnt vertices from t0, copied into its buffer (tag at L.p4, vertices after it) as one run
     * when it ends: the same qwords as the library's per-triangle copies (nothing reads the buffer before) */
    uint32_t pt = 0, cnt = 0, t0 = 0;
    for (uint32_t t = 0; t + 2 < n; t++) {
        L.clip = ((L.clip << 12) | jj[t + 2] << 6) & 0xFFFFFF;
        const uint32_t a = oc[t], b = oc[t + 1], cc = oc[t + 2], o = (a | b | cc) & om;
        if (!o) {
            if (!cnt) { t0 = t; cnt = 2; } else cnt++;
            continue;
        }
        if (cnt) {                                        /* the piece ends: its last vertex, tag, XGKICK */
            fan_close();
            cnt++;
            pt = L.p4; qrun(&m[pt + 1], &g[3 * t0], 3 * cnt);
            cpq(&m[pt], &L.tag); m[pt].u[0] = cnt | 0x8000;
            { LP_T0(tk); SP_T(t23); lib_pend(v, &L, pt, t0, cnt, om); SP_ACC(23, t23); LP_ADD(3, tk); }
            cnt = 0;
        }
        m[top + 110].u[2] = (n - 2 - t) & 0xFFFF;
        lastclip = 0;
        if (!(m[220].u[0] & m[221].u[0] & 0xFFFF)) continue;   /* clipping off: dropped */
        if (o & 16) {
            if (a & b & cc & 16) continue;
            LP_T0(tc);
            if (!(om == 16 && near_fast(v, &L, t))) lib_clip(v, &L, t, 16);
            LP_ADD(2, tc); lastclip = t + 2 == n - 1; continue;
        }
        if ((g[3 * t + 8].u[3] & 0x8000) || (a & b & cc & 960)) continue;
        { LP_T0(tc); lib_clip(v, &L, t, 960); LP_ADD(2, tc); }
        lastclip = t + 2 == n - 1;
    }
    {
        LP_T0(tk);
        fan_close();
        if (cnt) {
            cnt++;
            pt = L.p4; qrun(&m[pt + 1], &g[3 * t0], 3 * cnt);
            cpq(&m[pt], &L.tag); m[pt].u[0] = cnt | 0x8000;
            { SP_T(t23); lib_pend(v, &L, pt, t0, cnt, om); SP_ACC(23, t23); }
        } else { m[P].u[0] = 0x8000; fan_close(), dc_vu1_xgkick(v, P); }
        LP_ADD(3, tk);
    }
#if DC_VU1_TA
regs:;
#endif
    /* the triangle loop's registers (a clip call restores VF9-31; VF15.y = mem[220].y after the last one) */
    float (*f)[4] = v->vf;
    itof4_x(f[13], &g[2], zc); itof4_x(f[14], &g[5], zc); itof4_x(f[15], &g[3 * n - 1], zc);
    if (lastclip) f[15][1] = m[220].f[1];
    f[18][3] = m[731].f[3];
    vld(f[19], &L.tag);
    for (int k = 0; k < 3; k++) { vld(f[20 + k], &g[3 * n - 9 + k]); vld(f[28 + k], &g[3 * n - 3 + k]); }   /* VF20-22 = vertex n - 3, VF28-30 = n - 1 */
    v->clip = L.clip;
    *q = L.Q; *ii = L.I;
    return 0;
}

#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* the library path's pass 2 of an unskinned program in assembly (native_sh4.s vu1n_p2l_*): pass2_c lib 1 */
#ifdef DC_VU1N_XYCHECK
uint32_t dc_vu1n_p2ck[2];           /* tests: batches compared, batches differing */
#endif
static uint32_t pass2_lib(const float *K, const dc_vq_t *in, dc_vq_t *o0, const uint32_t n, hist_t *h, const int fl,
                          float (*cq)[4]) {
    vu1n_p2_t a __attribute__((aligned(8))) = { K, in, NULL, o0, n, NULL, { (uint32_t)(uintptr_t)cq, 0 },
                                                { h->a0, h->a1, h->a2, h->b0, h->b1, h->b2, h->cs, h->q } };
    const uint32_t r = (fl & K_PRELIT) ? ((fl & K_ITOF_UV) ? vu1n_p2l_PI(&a) : vu1n_p2l_P(&a))
                     : ((fl & K_ITOF_UV) ? vu1n_p2l_LI(&a) : vu1n_p2l_L(&a));
#ifdef DC_VU1N_XYCHECK   /* both ways: the packet's GIF qwords, the clip array, the flag sum, the cull history / Q */
    {
        static dc_vq_t s[3 * NV_MAX]; static float c2[NV_MAX][4];
        hist_t h2 = *h;
        memcpy(s, o0, 48 * n);
        const uint32_t g = pass2_c(K, in, NULL, o0, n, &h2, fl, 1, c2);
        dc_vu1n_p2ck[0]++;
        if (g != (r & 0xFFFF) || memcmp(s, o0, 48 * n) || memcmp(c2, cq, 16 * n) || memcmp(&h2, a.h, sizeof a.h))
            dc_vu1n_p2ck[1]++;
    }
#endif
    h->a0 = a.h[0]; h->a1 = a.h[1]; h->a2 = a.h[2]; h->b0 = a.h[3]; h->b1 = a.h[4]; h->b2 = a.h[5]; h->cs = a.h[6]; h->q = a.h[7];
    return r & 0xFFFF;
}
#endif
/* fl: K_*; first / cont: batch entry pcs (the TPC after the MSCAL 0 init / after a batch's E-bit delay slot); ret: the
 * program's JALR return address (the library's VI15) */
/* The library path (lib_emit): the whole batch in C with the program's VI6 and clip w, then the library.  One copy for
 * all six programs (fl at run time): pass 2 in C, pass 3, the library; registers as the program leaves them after the
 * JALR.  rec: the skinned positions / normals of every vertex (skinned programs); h0: the cull history at entry. */
/* lib_guess[fl] (unskinned programs, fl < 8): the last batch of the program took the library path, so the next one
 * starts in library mode (lib_path with guess 1) instead of running pass 2 until its first vertex outside the guard
 * band and then again in library mode.  An all-inside batch found there leaves as the program's direct path does. */
static uint8_t lib_guess[8];
/* pass 2's packet (every w in front): every XYZF2 X (or Y, 1/16 px) beyond the same edge of r (x0 x1 y0 y1, screen units) */
AI int xy_out(const dc_vq_t *o0, const uint32_t n, const float *r) {
    const int32_t x0 = (int32_t)(r[0] * 16.0f), x1 = (int32_t)(r[1] * 16.0f), y0 = (int32_t)(r[2] * 16.0f), y1 = (int32_t)(r[3] * 16.0f);
    uint32_t a = 15;
    for (uint32_t i = 0; i < n && a; i++) {
        const int32_t X = (int32_t)o0[3 * i + 2].u[0], Y = (int32_t)o0[3 * i + 2].u[1];
        a &= (uint32_t)(X < x0) | (uint32_t)(X > x1) << 1 | (uint32_t)(Y < y0) << 2 | (uint32_t)(Y > y1) << 3;
    }
    return a != 0;
}
/* every vertex clearly behind the w plane (clip w = M3 . (pos, 1) * VF26.w below VF16.w with a margin that covers any
 * rounding of the exact pass): the library draws nothing of such a batch (its exit before the triangle loop) */
AI int lib_behind(const float *K, const dc_vq_t *in, const uint32_t n) {
    const float m0 = K[KMVP(3, 0)], m1 = K[KMVP(3, 1)], m2 = K[KMVP(3, 2)], m3 = K[KMVP(3, 3)], s = K[28], g3 = K[33];
    for (uint32_t i = 0; i < n; i++) {
        const float *p = in[3 * i].f;
        const float w = (((m0 * p[0] + m1 * p[1]) + m2 * p[2]) + m3) * s;
        if (!(w + fabsf(w) * 0x1p-10f + 0x1p-10f < g3)) return 0;
    }
    return 1;
}
/* the library's relaxed packet (every w inside, colours done): beyond one edge of the drawn area with the depth fit
 * left alone -> not sent (the registers as when the TA takes it) */
static int lib_drop(dc_vq_t *m, const uint32_t top, const dc_vq_t *o0, const uint32_t n) {
#if DC_VU1_TA
    const float *r = n >= 3 ? win_pre(m[top + 112].u) : NULL;
    vwin_t w;
    if (!r || !xy_out(o0, n, r) || !win_now(m[top + 112].u, &w) || !xy_out(o0, n, w.r) || !q_in(o0, n, w.r)) return 0;
    DC_STAT(dc_vu1_stats.native_cull++);
    ta_drop_gif(m[top + 112].u, o0, n);
    return 1;
#else
    (void)m; (void)top; (void)o0; (void)n; return 0;
#endif
}
/* guess: 1 the guess entry above; 2 the TA refused the relaxed packet (no second try) */
static __attribute__((noinline)) int lib_path(dc_vu1_t *v, const uint32_t top, const uint32_t n, const int fl, const uint32_t ret,
                                              const uint32_t cont, const skrec_t *rec, const hist_t *h0, const int guess,
                                              const dc_vq_t *in) {   /* in: the batch input (TOP+2, or its DMA source) */
    dc_vq_t *m = v->mem;
    if (top > 528) return 1;                                      /* the library's scratch up to TOP+495 */
    const float *K = kc.K2, *K3 = kc.K3;
    if (!(fl & (K_SKIN2 | K_SKIN1)) && rx_on(m) && n >= 3 && (m[top + 112].u[0] & 0x7FFF) == n && lib_behind(K, in, n)) {
        /* all behind (direct TA path on): the library's exit before the triangle loop without computing the packet --
         * the empty packet (its PRIM write), the registers it leaves; VF28 / VF29 / Q (pass 2's, not computed) are
         * read only by the next batch's first two backface tests, which draw nothing */
        m[top + 112].u[0] = 0x8000; fan_close(); dc_vu1_xgkick(v, top + 112);
        const float f16n[4] = { K[29], K[31], (n & 1) ? -h0->cs : h0->cs, K[33] };
        vset(v->vf[16], f16n);
        vld(v->vf[26], &m[730]); vld(v->vf[27], &m[731]); vld(v->vf[24], &m[218]); vld(v->vf[25], &m[219]);
        v->i = vu_u2f(0x437F0000u);
        v->vi[6] = 506; v->vi[7] = 730; v->vi[8] = 218;
        v->tpc = cont;
        DC_STAT(dc_vu1_stats.native_lib++);
        return -1;
    }
    dc_vq_t *const o0 = &m[top + 113];
    float cq[NV_MAX][4];
    hist_t h = *h0;
    LP_T0(t0);
    SP_T(t21);
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    const uint32_t gsum = (fl & (K_SKIN2 | K_SKIN1)) ? pass2_c(K, in, rec, o0, n, &h, fl, 1, cq) : pass2_lib(K, in, o0, n, &h, fl, cq);
#else
    const uint32_t gsum = pass2_c(K, in, rec, o0, n, &h, fl, 1, cq);
#endif
    if (!(fl & K_PRELIT)) pass3(K3, in, rec, o0, n, fl);
    SP_ACC(21, t21);
    LP_ADD(0, t0);
    int dx = (guess & 1) && (gsum & 0xFFFF) == ((n * 208) & 0xFFFF);   /* VI6 = n * 208: the program XGKICKs the packet */
    if (!dx && !(guess & 2) && rx_on(m)) {                        /* every w inside: relaxed, the TA (x / y beyond) */
        uint32_t allw = 1;
        for (uint32_t i = 0; i < n; i++) allw &= (uint32_t)(K[33] < cq[i][3]) & (uint32_t)(cq[i][3] < K[34]);
        dx = allw && (lib_drop(m, top, o0, n) || kick_ta(v, top + 112, n)) ? 2 : 0;   /* dropped: as taken */
    }
    if (dx) {
        if (!(fl & (K_SKIN2 | K_SKIN1))) lib_guess[fl] = 0;       /* (the same packet, history and Q: library mode */
        if (dx == 1) kick(v, top + 112, n);                       /* computes every vertex as pass 2 does) */
        if (kc_hit(top + 112, top + 112 + 3 * n)) dc_vu1_kgen++;
        v->vf[16][0] = K[29]; v->vf[16][1] = K[31]; v->vf[16][2] = h.cs; v->vf[16][3] = K[33];
        v->vf[28][0] = h.a0; v->vf[28][1] = h.a1; v->vf[28][2] = h.a2;
        v->vf[29][0] = h.b0; v->vf[29][1] = h.b1; v->vf[29][2] = h.b2;
        v->q = h.q; v->i = vu_u2f(0x437F0000u);
        v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF;
        v->tpc = cont;
        return -1;
    }
#if DC_VU1_TA_SBATCH
    fan_close();                    /* an open strip batch ends before the library (it holds copies, not VU memory) */
#endif
    if ((m[top + 112].u[0] & 0x7FFF) != n) return 1;             /* the library walks the tag's NLOOP */
    const float f16n[4] = { K[29], K[31], h.cs, K[33] };          /* VF16 at the JALR */
    float ii = vu_u2f(0x437F0000u);
    LP_T0(t1);
    SP_T(t22);
    const int r = lib_emit(v, top, n, gsum, cq, f16n, ret, &h.q, &ii);
    SP_ACC(22, t22);
    LP_ADD(1, t1);
    dc_vu1_stats.native_lib++; dc_vu1n_lib_last = (uint32_t)r;
    vset(v->vf[16], f16n);
    if (r == 2) {                                                 /* an exit before the triangle loop: the program's */
        v->vf[28][0] = h.a0; v->vf[28][1] = h.a1; v->vf[28][2] = h.a2;   /* cull history stays */
        v->vf[29][0] = h.b0; v->vf[29][1] = h.b1; v->vf[29][2] = h.b2;
    }
    if (kc_hit(top + 110, top + 112 + 3 * n) || kc_hit(top + 224, top + 495)) dc_vu1_kgen++;
    /* the program after the JALR: VF26 / VF27 / VF24 / VF25 reloaded, VI7 730, VI8 218; E-bit delay slot VI6 506 */
    vld(v->vf[26], &m[730]); vld(v->vf[27], &m[731]); vld(v->vf[24], &m[218]); vld(v->vf[25], &m[219]);
    v->q = h.q; v->i = ii;
    v->vi[6] = 506; v->vi[7] = 730; v->vi[8] = 218;
    v->tpc = cont;
    return -1;
}
#if defined(DC_VU1N_SPROF) && defined(DC_VU_SH4)
uint64_t dc_vu1n_sp[29]; uint32_t dc_vu1n_spc[29], dc_vu1n_spv;
#endif
#if DC_VU1_TA
/* batch_k's drop after pass 2 (also dc_sd.c's prelit batches): every vertex beyond one edge of the drawn area or every
 * triangle ADC, the depth fit left alone; not when the packet covers a cached constant (pass 3 would write it) */
AI int post_drop(dc_vq_t *m, const uint32_t top, const uint32_t *tag, const dc_vq_t *o0, const uint32_t n) {
    if (!(n >= 3 && rx_on(m) && !kc_hit(top + 112, top + 112 + 3 * n))) return 0;
    const float *r = win_pre(tag);
    if (!(r && (xy_out(o0, n, r) || all_adc(o0, n)))) return 0;
    vwin_t w;
    if (!win_now(tag, &w)) return 0;
    const int xo = xy_out(o0, n, w.r), bf = !xo && all_adc(o0, n);
    if (!((xo || bf) && q_in(o0, n, w.r))) return 0;
    if (xo) dc_vu1_stats.native_cull++; else { dc_vu1_stats.cull_bf++; dc_vu1_stats.cull_bf_tris += n - 2; }
    ta_drop_gif(tag, o0, n);
    return 1;
}
#endif
/* the skin pass leaves its last vertex in VF28 / VF29: the first two cull tests read them (out of line: inside batch_k
 * the skin's values spilled) */
static __attribute__((noinline)) void bk_hist2(skrec_t *r, const dc_vq_t *p, hist_t *h) {
    skin_c(r, p, K_SKIN2, 0);
    const float l2 = nrm_l2(r->N), qn = rcpb(vsqrt(fabsf(l2)));
    h->a0 = l2; h->a1 = r->N[1] * r->N[1]; h->a2 = r->N[2] * r->N[2];
    h->b0 = r->N[0] * qn; h->b1 = r->N[1] * qn; h->b2 = r->N[2] * qn;
}
static __attribute__((noinline)) void bk_hist1(skrec_t *r, const dc_vq_t *p, hist_t *h) {
    skin_c(r, p, K_SKIN1, 0);
    h->b0 = r->N[0]; h->b1 = r->N[1]; h->b2 = r->N[2];
}
/* batch_k's skin records and pass 2 arguments: static (a VLA / large frame made gcc address every local through a
 * frame pointer plus an offset; VU1 batches never nest); rec: room for P2SLA's record n */
static skrec_t bk_rec[NV_MAX + 1];
/* pass 1, the bone rows of vertices [i0, i1) into rec: row = (u + 384) & 0x3FF (51e3322a: A = bone[uv.w], B =
 * bone[uv.z]; 3c86d23c: A = B = bone[pos.w]); bit 10 of the result: a row > 1020 (row + 3 >= 1024), its 4 rows wrap VU
 * memory.  native_sh4.s P2SLA computes the same */
AI uint32_t bk_bones(const dc_vq_t *const m, const dc_vq_t *const in, skrec_t *const rec, const uint32_t i0,
                     const uint32_t i1, const int fl) {
    uint32_t wrap = 0, c384 = 384, c3ff = 0x3FF;
    __asm__("" : "+r"(c384), "+r"(c3ff));                        /* (in registers: gcc reloaded them per use) */
    if (fl & K_SKIN2) {
#pragma GCC unroll 2
        for (uint32_t i = i0; i < i1; i++) {
            const uint32_t ba = (in[3 * i + 2].u[2] + c384) & c3ff, bb = (in[3 * i + 2].u[3] + c384) & c3ff;
            wrap |= (ba + 3) | (bb + 3);
            rec[i].A = m[bb].f; rec[i].B = m[ba].f;
        }
    } else {
#pragma GCC unroll 2
        for (uint32_t i = i0; i < i1; i++) {
            const uint32_t b = (in[3 * i].u[3] + c384) & c3ff;
            wrap |= b + 3;
            rec[i].A = rec[i].B = m[b].f;
        }
    }
    return wrap;
}
AI uint32_t bk_bone1(const dc_vq_t *const m, const dc_vq_t *const in, skrec_t *const rec, const uint32_t i, const int fl) {
    if (fl & K_SKIN2) {                                           /* (bk_bones of one vertex, no loop) */
        const uint32_t ba = (in[3 * i + 2].u[2] + 384) & 0x3FF, bb = (in[3 * i + 2].u[3] + 384) & 0x3FF;
        rec[i].A = m[bb].f; rec[i].B = m[ba].f;
        return (ba + 3) | (bb + 3);
    }
    const uint32_t b = (in[3 * i].u[3] + 384) & 0x3FF;
    rec[i].A = rec[i].B = m[b].f;
    return b + 3;
}
#if defined(DC_VU_SH4) && DC_VU1N_ASM
static vu1n_p2_t bk_p2 __attribute__((aligned(8)));
#endif
static hist_t bk_h;                   /* the cull history at pass 2's entry (lib_path's h0) */
typedef uint32_t __attribute__((may_alias)) u32a;   /* register copies as words (bit-exact; mov.l takes a displacement) */
/* src: the batch's header, tag and input (TOP, TOP+1, TOP+2..), NULL = VU memory at TOP; else its 16-byte aligned VIF
 * source (dc_vu1n_sd_skin: the UNPACK skipped, VU memory [TOP, TOP+2+3n) keeps its old words) */
AI int batch_k(dc_vu1_t *v, uint32_t pc, const uint32_t first, const uint32_t cont, const uint32_t ret, const int fl,
               const dc_vq_t *const src) {
    {
        uint32_t pe = (uint32_t)(pc != first) & (uint32_t)(pc != cont);
        __asm__("" : "+r"(pe));                                   /* one branch */
        if (pe) return 0;
    }
    SP_T(t0); { SP_T(tc); SP_ACC(13, tc); }
    dc_vq_t *m = v->mem;
    const uint32_t top = v->tops & 0x3FF;
    /* the checks as one branch (the header is read before the TOP test: TOP <= 1023) */
#define BK_ACC(x) do { bad |= (uint32_t)(x); __asm__("" : "+r"(bad)); } while (0)   /* one term at a time, no branch */
    const dc_vq_t *const S = src ? src : &m[top];
    const uint32_t n = S[0].u[0] & 0xFFFF, hw = S[0].u[3] & 0xFFFF;
    uint32_t bad = top + 192 + NV_MAX > 1024;
    BK_ACC(n - 1 >= NV_MAX);
    BK_ACC(hw != ((n * 208) & 0xFFFF));                           /* hw = n * 208: "every vertex inside" sum */
    const int skin = fl & (K_SKIN2 | K_SKIN1);
    const float *f16;                                             /* cont entry: LQ VF16 in the branch delay slot */
    {
        const uintptr_t pa = (uintptr_t)m[v->vi[6] & 0x3FF].f, pb = (uintptr_t)v->vf[16];
        uintptr_t k = -(uintptr_t)(pc == cont);
        __asm__("" : "+r"(k));
        f16 = (const float *)(pb ^ ((pa ^ pb) & k));
    }
    if (__builtin_expect((kc.gen != dc_vu1_kgen) | (kc.key != (uint32_t)fl), 0) && !bad) {
        kc_build(v, fl); kc.gen = dc_vu1_kgen; kc.key = (uint32_t)fl;
    }
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3];
    BK_ACC(!kc.ok);
    BK_ACC(!gb_okb(g0));
    BK_ACC(!gb_okb(g1));
    BK_ACC(!gb_okb(g3));
#undef BK_ACC
    if (bad) return 1;
    kc.K2[29] = g0; kc.K2[31] = g1; kc.K2[33] = g3;
    const float *K = kc.K2, *K3 = kc.K3;
#if DC_VU1_TA
    if (off_guess[fl] && dc_vu1_ta_on && gs_pvr_vu_off) {         /* the last batch was off-target: ask first */
        fan_close();
        if (dc_vu1_caller_fp(ta_off_fn, (void *)S[1].u)) {        /* consumed: the registers the direct path leaves */
            v->vf[16][0] = g0; v->vf[16][1] = g1; v->vf[16][2] = (n & 1) ? -f16[2] : f16[2]; v->vf[16][3] = g3;
            v->i = vu_u2f(0x437F0000u);                           /* (VF28 / VF29 / Q: pass 2's, not computed; read */
            v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF;          /* only by the next batch's first two backface */
            v->tpc = cont;                                        /* tests, which draw nothing) */
            return -1;
        }
    }
#endif
    /* cull history: VF28 = previous screen xyz, VF29 = the one before; cullsign VF16.z; Q */
    hist_t *const h = &bk_h;
    {
        const u32a *const s = (const u32a *)v->vf[28];
        u32a *const d = (u32a *)h;
        d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[4]; d[4] = s[5]; d[5] = s[6];
        d[6] = ((const u32a *)f16)[2]; d[7] = *(const u32a *)&v->q;
    }
    const dc_vq_t *in = S + 2;
    skrec_t *const rec = bk_rec;
    SP_ACC(0, t0); SP_T(t1);
    if (skin) {                       /* pass 1: bone rows (the program skins in place; here into rec); a bone's 4 rows
                                       * wrap VU memory: declined (nothing written yet) */
#if SKIN_IN_P2                        /* the assembly pass 2 writes rec 1 .. n - 1 (P2SLA): here vertex 0 and the last */
        if ((bk_bone1(m, in, rec, 0, fl) | bk_bone1(m, in, rec, n - 1, fl)) & 0x400) return 1;
#else
        if (bk_bones(m, in, rec, 0, n, fl) & 0x400) return 1;
#endif
        if (fl & K_SKIN2) bk_hist2(&rec[n - 1], &in[3 * (n - 1)], h); else bk_hist1(&rec[n - 1], &in[3 * (n - 1)], h);
#if !SKIN_IN_P2
        for (uint32_t i = 0; i < n; i++) skin_c(&rec[i], &in[3 * i], fl, 1);
#endif
    }
    SP_ACC(1, t1); SP_T(t2);
    dc_vq_t *const o0 = &m[top + 113];                            /* vertex i: ST o0[3i], RGBAQ o0[3i+1], XYZF2 o0[3i+2] */
    cpq(&m[top + 112], &S[1]);                                    /* GIF tag */
    const u32a *hr;                                               /* the history after pass 2: a0 a1 a2 b0 b1 b2 cs q */
    int lg = 0;                                                   /* lib_path's guess argument */
    if (!skin && lib_guess[fl] && top <= 528) return lib_path(v, top, n, fl, ret, cont, rec, h, 1, in);
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    {   /* pass 2 (assembly; skinned: with the skin of each vertex): the compact records into dc_vu1n_ivb */
        vu1n_p2_t *const a = &bk_p2;
        a->K = K; a->in = in; a->rec = rec; a->out = (dc_vq_t *)(void *)dc_vu1n_ivb; a->n = n; a->M = v->vf[1];
        a->pad[0] = (uint32_t)(uintptr_t)m - 48; a->pad[1] = 0;  /* (S2 / S1: P2SLA's VU memory - 48) */
        {
            const u32a *const s = (const u32a *)h;
            u32a *const d = (u32a *)a->h;
            d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4]; d[5] = s[5]; d[6] = s[6]; d[7] = s[7];
        }
        const int r = (fl & K_SKIN2) ? P2FN(S2)(a) : (fl & K_SKIN1) ? P2FN(S1)(a)
                    : (fl & K_PRELIT) ? ((fl & K_ITOF_UV) ? P2FN(PI)(a) : P2FN(P)(a))
                    : ((fl & K_ITOF_UV) ? P2FN(LI)(a) : P2FN(L)(a));
        if (r) { if (r != 1) return 1; goto lib; }                /* 1 guard band: the library path; 0x4000 (S2 / S1):
                                                                  * a bone's rows wrap, declined (the tag at TOP+112 is
                                                                  * the program's own store: as lib_path's TOP > 528) */
        hr = (const u32a *)a->h;                                  /* (read there, not copied back) */
    }
#else
    static hist_t hc;
    hc = *h;
    if (pass2_c(K, in, rec, o0, n, &hc, fl, 0, NULL)) goto lib;
    hr = (const u32a *)&hc;
#endif
    SP_ACC(2, t2); SP_T(t3);
#if DC_VU1_TA
    /* The packet as compact records (dc_vu1n_ivb; dc_sd.c's form): passes 2 and 3 write them on SH-4, the C passes' GIF
     * words are converted.  The TA path (dc_vu1n_ta_iv) scans them itself: no GIF-word scan and repack per packet. */
    uint32_t *const iv = dc_vu1n_ivb;
#if !(defined(DC_VU_SH4) && DC_VU1N_ASM)
    iv_from_gif(o0, iv, n, fl & K_PRELIT);
#endif
    /* pass 2 took no library exit (every vertex in front, inside the guard band): every vertex beyond one edge of the
     * drawn area (skinned: the positions exist only now) or every triangle ADC (back-facing), and the depth fit left
     * alone -> no colours, no packet (the registers are pass 2's); post_drop on the records, tag at TOP+112 */
    const int drop = sd_drop_iv_test(v, top, iv, n);
    if (!(fl & K_PRELIT)) {                      /* dropped: the last two vertices' colours (ta_drop: GS registers, history) */
        if (!drop) pass3_iv(K3, in, rec, o0, iv, n, fl);
        else pass3_iv(K3, in + 3 * (n - 2), skin ? rec + (n - 2) : rec, o0 + 3 * (n - 2), iv + 8 * (n - 2), 2, fl);
    }
    if (drop) ta_drop(v->mem[top + 112].u, iv + 8 * (n - 2), n);
    SP_ACC(3, t3); SP_T(t4);
    if (drop) IV_LEFT(top + 113, top + 113 + 3 * n);        /* nothing drawn, no cached constant under the packet */
    else {
        /* the GIF words gs_pvr reads (begin's off-target answer, end, fb_keep: the last vertex); the whole packet first
         * when dc_vu1n_ta_iv cannot take it (n < 3, a fan tag: ta_direct on the GIF words as before) or it covers a
         * cached constant (later batches read the program's stores there) */
        uint32_t full = (n < 3) | (((S[1].u[1] >> 15) & 7) == 5) | (uint32_t)kc_hit(top + 112, top + 112 + 3 * n);
        __asm__("" : "+r"(full));
        if (__builtin_expect(full, 0)) bk_gif(o0, iv, in, 0, n, fl); else bk_gif1(o0, iv, in, n - 1, fl);
        uint32_t rt = (uint32_t)rx_on(m) & !full;                /* (read after the GIF words: they may cover m[220] / m[221]) */
        __asm__("" : "+r"(rt));
        if (__builtin_expect(rt, 1) ? !dc_vu1n_ta_iv(v, top + 112, iv, n)
            : (rx_on(m) ? !kick_ta(v, top + 112, n) : 1)) {      /* relaxed: the TA first (x / y may be beyond) */
            if (!xy_in_iv(iv, n, K)) { lg = 2; goto lib; }        /* not taken: beyond the guard band -> the library */
            if (full) kick(v, top + 112, n);                      /* inside: as kick (XGKICK when not taken) */
            else if (!dc_vu1n_ta_iv(v, top + 112, iv, n)) {
                bk_gif(o0, iv, in, 0, n - 1, fl);                 /* the rest of the GIF packet */
                fan_close(); dc_vu1_xgkick(v, top + 112);
            } else IV_LEFT(top + 113, top + 110 + 3 * n);
        } else if (!full) IV_LEFT(top + 113, top + 110 + 3 * n);
    }
#else
    if (!(fl & K_PRELIT)) pass3(K3, in, rec, o0, n, fl);
    if (!xy_in(o0, n, K)) { lg = 2; goto lib; }                   /* beyond the guard band -> the library */
    kick(v, top + 112, n);
#endif
    SP_ACC(4, t4); SP_T(t9);
    dc_vu1_kgen += (uint32_t)kc_hit(top + 112, top + 112 + 3 * n);   /* the packet overwrote a cached constant qword */
    /* registers the program leaves that later runs read */
    {   /* (as words: one base register per group, no float address arithmetic) */
        const u32a *const k = (const u32a *)K;
        u32a *const d16 = (u32a *)v->vf[16], *const d28 = (u32a *)v->vf[28];
        d16[0] = k[29]; d16[1] = k[31]; d16[2] = hr[6]; d16[3] = k[33];
        d28[0] = hr[0]; d28[1] = hr[1]; d28[2] = hr[2];
        d28[4] = hr[3]; d28[5] = hr[4]; d28[6] = hr[5];
        *(u32a *)&v->q = hr[7];
        *(u32a *)&v->i = 0x437F0000u;
    }
    v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF;
    v->tpc = cont;
    SP_ACC(9, t9);
#if defined(DC_VU1N_SPROF) && defined(DC_VU_SH4)
    dc_vu1n_spv += n;
#endif
    return -1;
lib:
    if (!skin) lib_guess[fl] = 1;
#if SKIN_IN_P2
    if (skin && top <= 528) {         /* (pass 2 may have left before P2SLA wrote every record) */
        if (bk_bones(m, in, rec, 0, n, fl) & 0x400) return 1;
        for (uint32_t i = 0; i < n; i++) skin_c(&rec[i], &in[3 * i], fl, 1);
    }
#endif
    return lib_path(v, top, n, fl, ret, cont, rec, h, lg, in);
}
AI int batch(dc_vu1_t *v, uint32_t pc, const uint32_t first, const uint32_t cont, const uint32_t ret, const int fl) {
    const uint32_t c0 = ta_offc;
    const int r = batch_k(v, pc, first, cont, ret, fl, NULL);
    if (r < 0) off_guess[fl] = ta_offc != c0;
    return r;
}
/* dc_vu1.h: a skinned batch (51e3322a / 3c86d23c) from its VIF source (dc_sd.c shape S: header, tag, 3n input qwords
 * contiguous, 16-byte aligned), the UNPACK into TOP skipped; as n_51e3322a / n_3c86d23c otherwise (-1 done, else
 * nothing sent: the caller unpacks and runs it code by code) */
int dc_vu1n_sd_skin(dc_vu1_t *v, const dc_vq_t *src, uint32_t pc, int two) {
    if (!src) __builtin_unreachable();                            /* dc_sd.c: the batch's VIF source */
    const uint32_t c0 = ta_offc;
    const int fl = two ? K_SKIN2 : K_SKIN1;
    const int r = two ? batch_k(v, pc, 33, 196, 185, K_SKIN2, src) : batch_k(v, pc, 33, 170, 159, K_SKIN1, src);
    if (r < 0) off_guess[fl] = ta_offc != c0;
    return r;
}
/* dc_vu1.h: a lit batch (41493c4e itof = 0 / 5914e443 itof = 1) from a gathered input buffer (dc_sd.c shape L) */
int dc_vu1n_sd_lit(dc_vu1_t *v, const dc_vq_t *src, uint32_t pc, int itof) {
    const uint32_t c0 = ta_offc;
    const int fl = itof ? K_ITOF_UV | K_ITOF_N : 0;
    const int r = itof ? batch_k(v, pc, 34, 112, 100, K_ITOF_UV | K_ITOF_N, src) : batch_k(v, pc, 34, 110, 99, 0, src);
    if (r < 0) off_guess[fl] = ta_offc != c0;
    return r;
}
/* dc_vu1.h: dc_sd.c's prelit batches (fl = K_PRELIT [| K_ITOF_UV]) keep batch_k's state and decisions */
int dc_vu1n_sd_guess(int fl, uint32_t top) {     /* bit 0: the off-target query first; bit 1: library mode first */
    return (off_guess[fl] ? 1 : 0) | (lib_guess[fl] && top <= 528 ? 2 : 0);
}
int dc_vu1n_sd_off(const uint32_t *tag) {        /* batch_k's off-target query (after its constant checks) */
#if DC_VU1_TA
    if (!(dc_vu1_ta_on && gs_pvr_vu_off)) return 0;
    fan_close();
    return dc_vu1_caller_fp(ta_off_fn, (void *)tag);
#else
    (void)tag; return 0;
#endif
}
void dc_vu1n_sd_done(int fl, uint32_t offc0, int lib) {        /* after a taken batch (batch()); lib: 1 the library path */
    off_guess[fl] = ta_offc != offc0;                          /* ran, -1 library mode left through its direct exit */
    if (lib) lib_guess[fl] = lib > 0;
}
int dc_vu1n_sd_libdrop(dc_vu1_t *v, uint32_t top, uint32_t n) { return lib_drop(v->mem, top, &v->mem[top + 113], n); }
uint32_t dc_vu1n_sd_offc(void) { return ta_offc; }
/* the same three for dc_sd.c inline (its per-batch path: three calls less): the guesses and the off-target counter */
extern __typeof__(off_guess) dc_vu1n_off_guess __attribute__((alias("off_guess")));
extern __typeof__(lib_guess) dc_vu1n_lib_guess __attribute__((alias("lib_guess")));
extern __typeof__(ta_offc) dc_vu1n_ta_offc __attribute__((alias("ta_offc")));
int dc_vu1n_sd_drop(dc_vu1_t *v, uint32_t top, uint32_t n) {   /* post_drop on the packet at TOP+112 */
#if DC_VU1_TA
    return post_drop(v->mem, top, v->mem[top + 112].u, &v->mem[top + 113], n);
#else
    (void)v; (void)top; (void)n; return 0;
#endif
}
#if DC_VU1_TA
/* xy_out / all_adc / q_in on the compact packet */
AI int xy_out_iv(const uint32_t *iv, const uint32_t n, const float *r) {
    const int32_t x0 = (int32_t)(r[0] * 16.0f), x1 = (int32_t)(r[1] * 16.0f), y0 = (int32_t)(r[2] * 16.0f), y1 = (int32_t)(r[3] * 16.0f);
    uint32_t a = 15;
    for (uint32_t i = 0; i < n && a; i++) {
        const int32_t X = (int32_t)iv[8 * i + DC_IV_X], Y = (int32_t)iv[8 * i + DC_IV_Y];
        a &= (uint32_t)(X < x0) | (uint32_t)(X > x1) << 1 | (uint32_t)(Y < y0) << 2 | (uint32_t)(Y > y1) << 3;
    }
    return a != 0;
}
AI int all_adc_iv(const uint32_t *iv, const uint32_t n) {
    if (n < 3) return 0;
    uint32_t a = 0x8000;
    for (uint32_t i = 2; i < n && a; i++) a &= iv[8 * i + DC_IV_F];
    return a != 0;
}
AI int q_in_iv(const uint32_t *iv, const uint32_t n, const float *r) {
    const float lo = r[4], hi = r[5];
    for (uint32_t i = 0; i < n; i++) { const float q = vu_u2f(iv[8 * i + DC_IV_Q]); if (q > 0.0f && !(q > lo && q < hi)) return 0; }
    return 1;
}
#endif
/* dc_vu1.h dc_vu1n_sd_drop_ta_iv: post_drop on records (complete: the last two vertices' colours are read), tag at
 * TOP+112; not dropped, dc_vu1n_ta_iv on the packet */
#if DC_VU1_TA
/* sd_drop_iv_test in parts: the entry checks, the cached window and a test that rejects most batches (dc_vu1n_sd_drop_ta_iv:
 * no call on that path, dc_vu1n_ta_iv its tail call), then the rest out of line */
AI int sd_drop_iv_ok(const dc_vq_t *m, const uint32_t top, const uint32_t n) {   /* (one branch) */
    uint32_t ok = (n >= 3) & (uint32_t)rx_on(m);
    __asm__("" : "+r"(ok));
    return ok & !kc_hit(top + 112, top + 112 + 3 * n);
}
AI int sd_drop_iv_xy(const uint32_t *iv) {
    /* xy_out_iv's mask over vertices 0 and 1 and all_adc_iv's vertex 2 (n >= 3), no branch: 0 = neither test passes
     * (win_pre's r is wc.r: wc.ri are its x0 x1 y0 y1) */
    const int32_t *const ri = wc.ri;
    const int32_t X0 = (int32_t)iv[DC_IV_X], Y0 = (int32_t)iv[DC_IV_Y], X1 = (int32_t)iv[8 + DC_IV_X], Y1 = (int32_t)iv[8 + DC_IV_Y];
    uint32_t a = (uint32_t)(X0 < ri[0]) | (uint32_t)(X0 > ri[1]) << 1 | (uint32_t)(Y0 < ri[2]) << 2 | (uint32_t)(Y0 > ri[3]) << 3;
    __asm__("" : "+r"(a));
    a &= (uint32_t)(X1 < ri[0]) | (uint32_t)(X1 > ri[1]) << 1 | (uint32_t)(Y1 < ri[2]) << 2 | (uint32_t)(Y1 > ri[3]) << 3;
    __asm__("" : "+r"(a));
    return (a | (iv[16 + DC_IV_F] & 0x8000)) != 0;
}
static __attribute__((noinline)) int sd_drop_iv_rest(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n) {   /* after win_pre (r = wc.r) */
    const float *const r = wc.r;
    const int xo0 = xy_out_iv(iv, n, r), bf0 = !xo0 && all_adc_iv(iv, n);
    if (!(xo0 || bf0)) return 0;
    uint32_t r0[4];                                  /* the cached x0 x1 y0 y1 (win_now rewrites wc) */
    memcpy(r0, r, sizeof r0);
    vwin_t w;
    if (!win_now(v->mem[top + 112].u, &w)) return 0;
    uint32_t r1[4];
    memcpy(r1, w.r, sizeof r1);
    /* xy_out_iv reads only x0 x1 y0 y1 of its window and all_adc_iv none: the same bits, the same answers (the usual
     * case: the cache is a copy of the last fresh query) */
    const uint32_t same = !((r0[0] ^ r1[0]) | (r0[1] ^ r1[1]) | (r0[2] ^ r1[2]) | (r0[3] ^ r1[3]));
    const int xo = same ? xo0 : xy_out_iv(iv, n, w.r), bf = same ? bf0 : !xo && all_adc_iv(iv, n);
    if (!((xo || bf) && q_in_iv(iv, n, w.r))) return 0;
    if (xo) dc_vu1_stats.native_cull++; else { dc_vu1_stats.cull_bf++; dc_vu1_stats.cull_bf_tris += n - 2; }
    return 1;
}
static int sd_drop_iv_test(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n) {   /* the rule alone */
    return sd_drop_iv_ok(v->mem, top, n) && win_pre(v->mem[top + 112].u) && sd_drop_iv_xy(iv) && sd_drop_iv_rest(v, top, iv, n);
}
/* (4 arguments: in registers, so the calls below are tail calls) */
static __attribute__((noinline)) int sd_drop_iv_tail(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n) {
    if (!sd_drop_iv_rest(v, top, iv, n)) return dc_vu1n_ta_iv(v, top + 112, iv, n);
    ta_drop(v->mem[top + 112].u, iv + 8 * (n - 2), n);
    return 3;
}
static __attribute__((noinline)) int sd_drop_iv_ask(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n) {   /* win_pre without a cached copy */
    if (!(win_pre_ask(v->mem[top + 112].u) && sd_drop_iv_xy(iv))) return dc_vu1n_ta_iv(v, top + 112, iv, n);
    return sd_drop_iv_tail(v, top, iv, n);
}
#endif
#if DC_VU1_TA && DC_VU1_TA_SBATCH && defined(DC_VU_SH4) && DC_VU1N_ASM && !defined(DC_VU1N_XYCHECK)
/* dc_vu1n_ta_iv's usual answer in this frame: ta_iv_fuse's fold path when nothing is left to decide on the way (the
 * fused join on, the strip batch open and no fan, the caller's FPSCR the VU mode, the batch's converter the ivf_s one,
 * vertex 2 drawn, ta_fuse_d's cached room): the same calls and writes (capture, fold, its fallback); the caller
 * (dc_vu1n_sd_drop_ta_iv) knows the direct TA path on (rx_on) and NLOOP n.  ta_fuse_d's cache missed and all else
 * standing: ta_iv_fuse's own way from there (its tests passed: fuse2, then the fold or ta_iv_slow); anything else
 * dc_vu1n_ta_iv from the start (nothing changed) */
AI int ta_iv_go(dc_vu1_t *v, const uint32_t tagqw, const uint32_t *iv, const uint32_t n) {
    if (__builtin_expect(iv_gs_out(iv, n) != 0, 0)) return 0;   /* beyond the GS range (g_gs_out): the caller clips */
    dc_vu1_ta_t *const k = &fb_k;
    const uint32_t *const tag = v->mem[tagqw].u;
    uintptr_t f2 = (uintptr_t)gs_pvr_vu_fuse2;
    __asm__("" : "+r"(f2));
    uint32_t b1 = (uint32_t)(f2 == 0) | (uint32_t)!fb_open | (uint32_t)(k->fan != 0) | (uint32_t)!dc_vu1_fp_same();
    __asm__("" : "+r"(b1));
    b1 |= IV_ADC(iv + 16) | (tif_fgen ^ dc_vu1n_fb_gen) | (tif_fok ^ 1u);
    __asm__("" : "+r"(b1));
    const uint32_t bad = b1 | ta_fuse_miss(tag, k, n);
    uint32_t *d = k->d;
    if (__builtin_expect(bad, 0)) {
        if (b1) return dc_vu1n_ta_iv(v, tagqw, iv, n);
#ifdef DC_VU1N_TA_CAP
        if (dc_vu1n_ta_cap) dc_vu1n_ta_cap(tag, iv, n);
#endif
        if (!(d = ta_fuse_d(tag, k, n, n))) return ta_iv_slow(tag, iv, n);
    } else {
#ifdef DC_VU1N_TA_CAP
        if (dc_vu1n_ta_cap) dc_vu1n_ta_cap(tag, iv, n);
#endif
    }
    if (__builtin_expect(ta_iv_fuse_fold(k, tag, iv, n, d), 1)) {
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
        dc_vu1_prof_direct(n);
#endif
        return 1;
    }
    return ta_iv_slow(tag, iv, n);
}
#else
#define ta_iv_go dc_vu1n_ta_iv
#endif
/* (the callers, dc_sd.c sd_prelit / sd_fast, checked n >= 3, NLOOP n of the tag they wrote at TOP+112 and no cached
 * constant in [TOP+112, TOP+112+3n]: of sd_drop_iv_ok only rx_on is left, read after their writes) */
int dc_vu1n_sd_drop_ta_iv(dc_vu1_t *v, uint32_t top, const uint32_t *iv, uint32_t n) {
#if DC_VU1_TA
    /* one branch for the pretest: the direct TA path off (no drop test, wc.ok kept, dc_vu1n_ta_iv), or the cached
     * window and neither test passing (wc.ri read whatever wc.ok: only used when it is not 0) */
    const uint32_t ok = (uint32_t)rx_on(v->mem), w = wc.ok;
    uint32_t x = (ok ^ 1u) | (uint32_t)(w == 0) | (uint32_t)sd_drop_iv_xy(iv);
    __asm__("" : "+r"(x));
    if (__builtin_expect(x, 0)) {
        if (!ok) return dc_vu1n_ta_iv(v, top + 112, iv, n);
        if (!w) return sd_drop_iv_ask(v, top, iv, n);
        wc.ok = w - 1;
        return sd_drop_iv_tail(v, top, iv, n);
    }
    wc.ok = w - 1;
    return ta_iv_go(v, top + 112, iv, n);                 /* (one call site: the fold inline once) */
#else
    (void)v; (void)top; (void)iv; (void)n; return 0;
#endif
}
int dc_vu1n_sd_libcull(dc_vu1_t *v, uint32_t top, const float (*cq)[4], const uint32_t *oc, uint32_t n, uint32_t front,
                       float f16w, const float *K) {          /* lib_cull on the packet at TOP+112 */
#if DC_VU1_TA
    return lib_cull(v->mem, top, &v->mem[top + 113], cq, oc, n, front, f16w, K);
#else
    (void)v; (void)top; (void)cq; (void)oc; (void)n; (void)front; (void)f16w; (void)K; return 0;
#endif
}

/* MSCAL 0: the programs' init chunk exactly (build-vu1/gen, L0 to the E-bit XGKICK): constant registers from VU memory,
 * VI3-9, the PRIM packet at 504 kicked, TPC = the batch entry.  0: c7a466da / d8dd38e2 (prelit); 1: 41493c4e /
 * 5914e443 (lit: the light colours VF9-12 times VF16 / VF17 as loaded from 496 / 497, then VF16 / VF17 from 506 /
 * 507); 2: 51e3322a / 3c86d23c (skinned: as 1 with VI1 kept and 221.x = VI0).  The constant cache is rebuilt after it
 * (dc_vu1_kgen, as after a translated run). */
/* The registers an init sets are still there when it ran last with these inputs and nothing changed them since: the generation
 * covers translated runs, the other inits, dc_strip.c layer() (whoever writes VF1-12 or 16-18 moves it) and the constants at 218-219, 730-731, 1008-1023; the rest is compared here.  Then
 * no new generation: what the kernels derived from the constants holds (a mesh's materials differ in nothing here). */
int dc_vu1n_nokick;
static struct { uint32_t gen; int kind; uint32_t z, a[40], clip; } im __attribute__((aligned(32))) = { .kind = -1 };
void dc_vu1n_init_new(void) { im.gen = ++dc_vu1_kgen; }
int dc_vu1n_init_same(const dc_vq_t *const m, const int kind, const uint32_t z) {   /* 1: as the last init; 0: the inputs are noted */
    static const uint16_t at[3] = { 496, 506, 508 }, n[3] = { 16, 8, 16 };
    uint32_t x = (im.gen ^ dc_vu1_kgen) | (uint32_t)(im.kind ^ kind) | (im.z ^ z) | (im.clip ^ m[220].u[0]), *d = im.a;
    for (int i = 0; i < 3; i++) {
        const uint32_t *s = m[at[i]].u, *const e = s + n[i];
        do { const uint32_t a = s[0], b = s[1]; x |= (d[0] ^ a) | (d[1] ^ b); d[0] = a; d[1] = b; s += 2; d += 2; } while (s != e);
    }
    im.kind = kind; im.z = z; im.clip = m[220].u[0];              /* (220: read by dc_strip.c rows) */
    return x == 0 && z == 0;
}
static __attribute__((noinline)) int init_k(dc_vu1_t *v, const int kind, const uint32_t tpc) {
    dc_vq_t *const m = v->mem;
    uint32_t *const vi = v->vi;
    float (*const f)[4] = v->vf;
    const uint32_t z = vi[0];
    const int same = dc_vu1n_init_same(m, kind, z);
#define IA(k) ((z + (k)) & 0xFFFF)
#define LQ(r, a) vld(f[r], &m[(a) & 0x3FF])
    vi[3] = IA(496); vi[4] = IA(508);
    vi[5] = IA(1016); vi[6] = IA(506); vi[7] = IA(730); vi[8] = IA(218); vi[9] = IA(221);
    if (same) {                                                   /* (the batches change these) */
        LQ(18, vi[3] + 3); LQ(16, vi[6]); LQ(17, vi[6] + 1); LQ(24, vi[8]); LQ(25, vi[8] + 1); LQ(26, vi[7]); LQ(27, vi[7] + 1);
        if (kind != 2) vi[1] = 1;
    } else if (kind == 0) {
        LQ(18, vi[3] + 3);
        LQ(1, vi[4]); LQ(2, vi[4] + 1); LQ(3, vi[4] + 2); LQ(4, vi[4] + 3);
        LQ(16, vi[6]); LQ(17, vi[6] + 1); LQ(24, vi[8]); LQ(25, vi[8] + 1);
        LQ(26, vi[7]); vi[1] = IA(1); LQ(27, vi[7] + 1);
    } else {
        LQ(16, vi[3]); LQ(17, vi[3] + 1); LQ(18, vi[3] + 3);
        LQ(1, vi[4]); LQ(2, vi[4] + 1); LQ(3, vi[4] + 2); LQ(4, vi[4] + 3);
        LQ(9, vi[5] + 4); LQ(10, vi[5] + 5); LQ(11, vi[5] + 6); LQ(12, vi[5] + 7);
        for (int l = 0; l < 4; l++) {
            f[9][l] = f[9][l] * f[16][l]; f[10][l] = f[10][l] * f[16][l];
            f[11][l] = f[11][l] * f[16][l]; f[12][l] = f[12][l] * f[17][l];
        }
        LQ(5, vi[5]); LQ(6, vi[5] + 1); LQ(7, vi[5] + 2); LQ(8, vi[5] + 3);
        LQ(16, vi[6]); LQ(17, vi[6] + 1); LQ(24, vi[8]); LQ(25, vi[8] + 1); LQ(26, vi[7]);
        if (kind == 1) vi[1] = IA(1);
        LQ(27, vi[7] + 1);
    }
#undef IA
#undef LQ
    vi[3] = (z + 504) & 0xFFFF;
    m[vi[9] & 0x3FF].u[0] = kind == 2 ? z : vi[1];
    if (!same) dc_vu1n_init_new();
    if (!dc_vu1n_nokick) dc_vu1_xgkick(v, vi[3] & 0x3FF);
    v->tpc = tpc;
    return -1;
}
int dc_vu1n_init_kind(const uint32_t key) {
    switch (key) {
    case 0xd8dd38e2u: case 0xc7a466dau: return 0;
    case 0x41493c4eu: case 0x5914e443u: return 1;
    case 0x51e3322au: case 0x3c86d23cu: return 2;
    case 0x6acba9e3u: case 0xc515657bu: case 0xdb955cfau: case 0xfa46111fu: case 0x3948d9adu: case 0x45920168u: return dc_vu1n_nc_init ? 3 : -1;
    default: return -1;
    }
}
void dc_vu1n_init_regs(dc_vu1_t *v, const int kind) {
    static const uint8_t pc[3] = { 24, 34, 33 };
    dc_vu1n_nokick = 1;
    if (kind == 3) dc_vu1n_nc_init(v); else init_k(v, kind, pc[kind]);
    dc_vu1n_nokick = 0;
}
/* program entries: the init (pc 0) and the batch (first / cont; its frame is built only then: b84 n_c7a466da, ~50 of
 * 488 samples were calls at other pcs); any other pc: the translated program */
#define BATCH_ENTRY(key, first, cont, ret, fl, kind) \
    static __attribute__((noinline)) int nb_##key(dc_vu1_t *v, uint32_t pc) { return batch(v, pc, first, cont, ret, fl); } \
    static int n_##key(dc_vu1_t *v, uint32_t pc) { \
        return pc == (first) || pc == (cont) ? nb_##key(v, pc) : pc == 0 ? init_k(v, kind, first) : 0; }
BATCH_ENTRY(d8dd38e2, 24, 96, 85, K_PRELIT, 0)
BATCH_ENTRY(c7a466da, 24, 96, 85, K_PRELIT | K_ITOF_UV, 0)
BATCH_ENTRY(41493c4e, 34, 110, 99, 0, 1)
BATCH_ENTRY(5914e443, 34, 112, 100, K_ITOF_UV | K_ITOF_N, 1)
BATCH_ENTRY(51e3322a, 33, 196, 185, K_SKIN2, 2)
BATCH_ENTRY(3c86d23c, 33, 170, 159, K_SKIN1, 2)
#undef BATCH_ENTRY

/* 8a6fabee: the render-state 0x10000 variant of the 2-bone skinned program (program keys 0x10820-0x1083F; the
 * character's extruded silhouette in play, e.g. Sonic in Dragon Road).  Init (MSCAL 0): VF1-4 MVP, VF5-7.x the light
 * direction L, VF8 the material colour, VF9 = L.xyz * L.w (the extrusion), VF16 / VF17 guard band, VF28.w / VF29.w
 * fog, mem[221].x = 0 (the library's clipping off).  Batch (entry 24, after a batch 169: VF16 reloaded from mem[506]):
 * XGKICK of the PRMODE A+D packet (mem[504]) first, then per vertex (pos, w = weight; normal; s, t, bone a, bone b):
 *   P = (A * (pos, 1)) * w + (B * (pos, 1)) * (1 - w), N = (A3 * n) * w + (B3 * n) * (1 - w)  (A = bone a, B = bone b)
 *   P.xyz += VF9 when 0 - L . N has MAC S or Z (the vertex faces the light)
 *   clip = MVP * (P, 1), Q = 1 / clip.w, STQ = (s, t, 1) * Q (w lane: bone b), RGBA = FTOI0(VF8), screen / guard band /
 *   fog (VF28.w + VF29.w * Q) / backface ADC as the family's pass 2; the program's lighting (L . N clamped into VF13) is
 *   dead (VF13 is the FTOI4 output before any read).
 * Every float operation the program's, in its order (fp-contract off; products by VF0.w = 1 dropped, exact).  All
 * vertices inside the guard band: the packet (direct TA or XGKICK); else the library (lib_emit, clipping off: whole
 * triangles inside the window or dropped).  Registers left as the program leaves them for the comparisons (VF16, the
 * cull history VF28 / VF29 xyz, VF24-27, Q, I = -1, VI6, VI7, VI8, TPC).
 * ea11290f (keys 0x10860-0x1087F): the same program for 1-bone skins, 19 instructions shorter (batch end 150, library
 * return 141): bone a = mem[pos.w + 384], P = A * (pos, 1) + 0, N = A3 * n + 0 (ADD VF0.x: -0 -> +0). */
/* one bone of the silhouette programs: P = A * (pos, 1) (MULA / MADDA x2 / MADD by VF0.w), N = A3 * n.  The empty asm
 * statements (memory barriers; one more after the extrusion) keep GCC from hoisting all the loads of a vertex ahead of
 * its arithmetic (16 FP registers: it spilled them to the stack and read them back).  Flycast meshview, 8a6fabee:
 * 3,590 ns/v without them, 3,202 with (one loop; a separate skin pass: 3,586). */
#define SIL_SEQ() __asm__ __volatile__("" ::: "memory")
AI void sil_bone(const float *A, const float x, const float y, const float z, const float nx, const float ny,
                 const float nz, float *P0, float *P1, float *P2, float *N0, float *N1, float *N2) {
    *P0 = ((A[0] * x + A[4] * y) + A[8] * z) + A[12];
    *P1 = ((A[1] * x + A[5] * y) + A[9] * z) + A[13];
    *P2 = ((A[2] * x + A[6] * y) + A[10] * z) + A[14];
    SIL_SEQ();
    *N0 = (A[0] * nx + A[4] * ny) + A[8] * nz;
    *N1 = (A[1] * nx + A[5] * ny) + A[9] * nz;
    *N2 = (A[2] * nx + A[6] * ny) + A[10] * nz;
    SIL_SEQ();
}
static float sil_cq[NV_MAX][4] __attribute__((aligned(32)));   /* off the stack: a small frame */
/* the registers after an off-target batch: n vertices at TOP, bone: the last vertex's second bone (1-bone: its bone), f16: its VF16 at entry */
AI void sil_off_regs(dc_vu1_t *v, const float *const f16, const uint32_t top, const uint32_t n, const uint32_t bone, const uint32_t cont) {
    dc_vq_t *const m = v->mem;
    const uint32_t bz = (bone + 384) & 0x3FF;
    const float f16o[4] = { f16[0], f16[1], (n & 1) ? -f16[2] : f16[2], f16[3] };
    vld(v->vf[24], &m[bz]); vld(v->vf[25], &m[bz + 1]); vld(v->vf[26], &m[730]); vld(v->vf[27], &m[731]);
    vset(v->vf[16], f16o);
    v->vi[6] = 506; v->tpc = cont;
    v->i = vu_u2f(0xBF800000u); v->vi[7] = top; v->vi[8] = (top + 192 + n) & 0xFFFF;
}
AI int sil_batch(dc_vu1_t *v, const uint32_t pc, const int two, const uint32_t cont, const uint32_t ret) {
    if (pc != 24 && pc != cont) return 0;
    dc_vq_t *const m = v->mem;
    const uint32_t top = v->tops & 0x3FF;
    if (top > 528) return 1;                                      /* the library's scratch up to TOP+495 */
    const uint32_t n = m[top].u[0] & 0xFFFF, hw = m[top].u[3] & 0xFFFF;
    if (n - 1 >= NV_MAX || hw != ((n * 208) & 0xFFFF) || (m[top + 1].u[0] & 0x7FFF) != n) return 1;
    if (m[220].u[0] & m[221].u[0] & 0xFFFF) return 1;             /* clipping on: lib_clip models the family's registers */
    const float *const f16 = pc == cont ? m[v->vi[6] & 0x3FF].f : v->vf[16];
    const float *const f17 = v->vf[17];
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3], h0 = f17[0], h1 = f17[1], h3 = f17[3];
    if (!(gb_ok(g0) && gb_ok(g1) && gb_ok(g3) && gb_ok(h0) && gb_ok(h1) && gb_ok(h3) && v->vf[0][3] == 1.0f)) return 1;
    const dc_vq_t *const in = &m[top + 2];
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t ba = ((two ? in[3 * i + 2].u[2] : in[3 * i].u[3]) + 384) & 0x3FF, bb = (in[3 * i + 2].u[3] + 384) & 0x3FF;
        if (ba > 1020 || (two && bb > 1020)) return 1;            /* a bone's 4 rows wrap VU memory */
    }
    fan_close();                                                  /* 26: the PRMODE packet goes through the GS parser */
    dc_vu1_xgkick(v, 504);
    cpq(&m[top + 112], &m[top + 1]);                              /* 34: GIF tag */
#if DC_VU1_TA
    if (off_guess[32 + two] && dc_vu1_ta_on && gs_pvr_vu_off && dc_vu1_caller_fp(ta_off_fn, (void *)m[top + 1].u)) {
        /* off-target (the last batch was): consumed; the registers of the all-inside exit (VF28 / VF29 / Q: not
         * computed, read only by the next batch's first two backface tests, which draw nothing) */
        const dc_vq_t *const pl = &in[3 * (n - 1)];
        sil_off_regs(v, f16, top, n, two ? pl[2].u[3] : pl[0].u[3], cont);
        return -1;
    }
#endif
    const float L0 = v->vf[5][0], L1 = v->vf[6][0], L2 = v->vf[7][0], E0 = v->vf[9][0], E1 = v->vf[9][1], E2 = v->vf[9][2];
    const float *const M = v->vf[1];                              /* VF1-4: M[4 * j + i] = coefficient j of clip lane i */
    const float *const s26 = m[730].f, *const s27 = m[731].f;
    const float fa = v->vf[28][3], fb = v->vf[29][3];
    const float k0 = vu_ftoi(v->vf[8][0], 1.0f), k1 = vu_ftoi(v->vf[8][1], 1.0f), k2 = vu_ftoi(v->vf[8][2], 1.0f), k3 = vu_ftoi(v->vf[8][3], 1.0f);
    float a0 = v->vf[28][0], a1 = v->vf[28][1], a2 = v->vf[28][2], b0 = v->vf[29][0], b1 = v->vf[29][1], b2 = v->vf[29][2];
    float cs = f16[2], q = v->q;
    float (*const cq)[4] = sil_cq;
    uint32_t gsum = 0, bl = 0;
    dc_vq_t *o = &m[top + 113];
    for (uint32_t i = 0; i < n; i++, o += 3) {
        const dc_vq_t *const p = &in[3 * i];
        const float x = p[0].f[0], y = p[0].f[1], z = p[0].f[2], nx = p[1].f[0], ny = p[1].f[1], nz = p[1].f[2];
        float P0, P1, P2, N0, N1, N2;
        if (two) {                                                /* skin: bone rows as the program reads them */
            bl = (p[2].u[3] + 384) & 0x3FF;
            const float w = p[0].f[3], omw = 1.0f - w;
            float u0, u1, u2, t0, t1, t2;
            sil_bone(m[(p[2].u[2] + 384) & 0x3FF].f, x, y, z, nx, ny, nz, &P0, &P1, &P2, &u0, &u1, &u2);
            sil_bone(m[bl].f, x, y, z, nx, ny, nz, &N0, &N1, &N2, &t0, &t1, &t2);
            P0 = P0 * w + N0 * omw; P1 = P1 * w + N1 * omw; P2 = P2 * w + N2 * omw;
            N0 = u0 * w + t0 * omw; N1 = u1 * w + t1 * omw; N2 = u2 * w + t2 * omw;
        } else {
            bl = (p[0].u[3] + 384) & 0x3FF;
            sil_bone(m[bl].f, x, y, z, nx, ny, nz, &P0, &P1, &P2, &N0, &N1, &N2);
            P0 = P0 + 0.0f; P1 = P1 + 0.0f; P2 = P2 + 0.0f; N0 = N0 + 0.0f; N1 = N1 + 0.0f; N2 = N2 + 0.0f;
        }
        if (le0(0.0f - ((L0 * N0 + L1 * N1) + L2 * N2))) { P0 = P0 + E0; P1 = P1 + E1; P2 = P2 + E2; }
        SIL_SEQ();
        /* clip, Q, STQ, colour, screen, guard band, fog, backface (FTOI results stored as the lane bits) */
        const float c0 = ((M[0] * P0 + M[4] * P1) + M[8] * P2) + M[12];
        const float c1 = ((M[1] * P0 + M[5] * P1) + M[9] * P2) + M[13];
        const float c2 = ((M[2] * P0 + M[6] * P1) + M[10] * P2) + M[14];
        const float c3 = ((M[3] * P0 + M[7] * P1) + M[11] * P2) + M[15];
        q = rcp(c3);
        const float t0 = c0 * s26[0], t1 = c1 * s26[1], t2 = c2 * s26[2], t3 = c3 * s26[3];
        cq[i][0] = t0; cq[i][1] = t1; cq[i][2] = t2; cq[i][3] = t3;
        const float sx = t0 * q + s27[0], sy = t1 * q + s27[1], sz = t2 * q + s27[2];
        o[0].f[0] = p[2].f[0] * q; o[0].f[1] = p[2].f[1] * q; o[0].f[2] = q; o[0].u[3] = p[2].u[3];
        o[1].f[0] = k0; o[1].f[1] = k1; o[1].f[2] = k2; o[1].f[3] = k3;
        /* guard band: sign flags of VF16 - s and s - VF17 on x, y, w (gb_ok: the compares give the same bits) */
        gsum += ((uint32_t)(g0 < sx) & (uint32_t)(sx < h0)) << 7 | ((uint32_t)(g1 < sy) & (uint32_t)(sy < h1)) << 6
              | ((uint32_t)(g3 < t3) & (uint32_t)(t3 < h3)) << 4;
        const float fog = vmin(vmax(fa + fb * q, 0.0f), 255.0f);   /* [0, 255]: FTOI4 is the plain conversion */
        cs = -cs;
        float cz = (a0 - b0) * (sy - b1); cz = cz - (sx - b0) * (a1 - b1);
        o[2].f[0] = vu_ftoi(sx, 16.0f); o[2].f[1] = vu_ftoi(sy, 16.0f); o[2].f[2] = vu_ftoi(sz, 16.0f);
        o[2].u[3] = (uint32_t)(int32_t)(fog * 16.0f) | (cz * cs >= FMIN_N ? 0x8000u : 0u);
        b0 = a0; b1 = a1; b2 = a2; a0 = sx; a1 = sy; a2 = sz;
    }
    (void)b2;
    /* the last vertex's bone b (1-bone: its bone) rows in VF24 / VF25, the viewport reloaded into VF26 / VF27 */
    vld(v->vf[24], &m[bl]); vld(v->vf[25], &m[bl + 1]); vld(v->vf[26], &m[730]); vld(v->vf[27], &m[731]);
    const float f16n[4] = { g0, g1, cs, g3 };
    vset(v->vf[16], f16n);
    v->vi[6] = 506;
    v->tpc = cont;
    if ((gsum & 0xFFFF) == hw) {                                  /* 154: every vertex inside -> XGKICK the packet */
        kick(v, top + 112, n);
        if (kc_hit(top + 112, top + 112 + 3 * n)) dc_vu1_kgen++;
        v->vf[28][0] = a0; v->vf[28][1] = a1; v->vf[28][2] = a2;
        v->vf[29][0] = b0; v->vf[29][1] = b1; v->vf[29][2] = b2;
        v->q = q; v->i = vu_u2f(0xBF800000u); v->vi[7] = top; v->vi[8] = (top + 192 + n) & 0xFFFF;
        return -1;
    }
    /* 155: the library (JALR at 158, return 160); I = -1 at the JALR; after it VF28 / VF29 reloaded from 218 / 219 */
    float ii = vu_u2f(0xBF800000u);
    const int r = lib_emit(v, top, n, gsum & 0xFFFF, (const float (*)[4])cq, f16n, ret, &q, &ii);
    dc_vu1_stats.native_lib++; dc_vu1n_lib_last = (uint32_t)r;
    if (kc_hit(top + 110, top + 112 + 3 * n) || kc_hit(top + 224, top + 495)) dc_vu1_kgen++;
    if (r == 0) {                 /* the triangle loop's window (the family reloads these): VF24-26 vertex n - 2, VF27 its clip */
        vld(v->vf[24], &m[top + 113 + 3 * (n - 2)]); vld(v->vf[25], &m[top + 114 + 3 * (n - 2)]);
        vld(v->vf[26], &m[top + 115 + 3 * (n - 2)]); vset(v->vf[27], cq[n - 2]);
    }
    vld(v->vf[28], &m[218]); vld(v->vf[29], &m[219]);
    v->q = q; v->i = ii; v->vi[7] = 0x8000; v->vi[8] = 218;       /* VI7: the library's EOP word (clipping off) */
    return -1;
}
AI int sil_k(dc_vu1_t *v, const uint32_t pc, const int two, const uint32_t cont, const uint32_t ret) {
    const uint32_t c0 = ta_offc;
    const int r = sil_batch(v, pc, two, cont, ret);
    if (r < 0) off_guess[32 + two] = ta_offc != c0;
    return r;
}
int dc_vu1n_sil_off(dc_vu1_t *v, const uint32_t *tag) {
    fan_close();
    dc_vu1_xgkick(v, 504);
    return dc_vu1n_sd_off(tag);
}
int dc_vu1n_sil_ok(const dc_vu1_t *v, const int two, const uint32_t top, const uint32_t last) {   /* sil_batch's prechecks */
    const uint32_t pc = v->tpc & 0x7FF, cont = two ? 169 : 150;
    const dc_vq_t *const m = v->mem;
    if ((pc != 24 && (pc != cont || (v->vi[6] & 0x3FF) != 506)) || top > 528 || last > 528 || (m[220].u[0] & m[221].u[0] & 0xFFFF)) return 0;
    const float *const a = m[506].f, *const b = pc == cont ? a : v->vf[16], *const h = v->vf[17];
    return gb_ok(a[0]) && gb_ok(a[1]) && gb_ok(a[3]) && gb_ok(b[0]) && gb_ok(b[1]) && gb_ok(b[3]) && gb_ok(h[0]) && gb_ok(h[1]) && gb_ok(h[3]) && v->vf[0][3] == 1.0f;
}
void dc_vu1n_sil_end(dc_vu1_t *v, const int two, const uint32_t k, const uint32_t top, const uint32_t n, const uint32_t bone) {
    const uint32_t cont = two ? 169 : 150;
    const float *const f = k == 1 && (v->tpc & 0x7FF) == 24 ? v->vf[16] : v->mem[506].f, f16[4] = { f[0], f[1], f[2], f[3] };
    sil_off_regs(v, f16, top, n, bone, cont);
    off_guess[32 + two] = 1;
}
static __attribute__((noinline)) int n_8a6fabee(dc_vu1_t *v, uint32_t pc) { return sil_k(v, pc, 1, 169, 160); }
static __attribute__((noinline)) int n_ea11290f(dc_vu1_t *v, uint32_t pc) { return sil_k(v, pc, 0, 150, 141); }

/* kernels of other files (dc_vu1_native2.c): weak, NULL (translated) when not linked */
extern int dc_vu1n_61ab6261(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_6acba9e3(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_db955cfa(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_fa46111f(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_c515657b(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_emnc(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
extern int dc_vu1n_7b747471(dc_vu1_t *v, uint32_t pc) __attribute__((weak));
/* for those kernels: the batch's GIF packet (tag at qword tagqw + n PACKED ST / RGBAQ / XYZF2 vertices) to the direct TA
 * path or XGKICK; any other packet: XGKICK after the open strip batch */
void dc_vu1n_kick(dc_vu1_t *v, uint32_t tagqw, uint32_t n) { kick(v, tagqw, n); }
void dc_vu1n_xgkick(dc_vu1_t *v, uint32_t addr) { fan_close(); dc_vu1_xgkick(v, addr); }
/* the relaxed guard band (game path, the program's clipping on): a packet whose every w is inside but x / y beyond the
 * guard band, taken by the direct TA path (the PVR clips); 0 = not taken (TA off, clipping off, refused): the caller
 * runs its exact path */
int dc_vu1n_kick_relaxed(dc_vu1_t *v, uint32_t tagqw, uint32_t n) {
#if DC_VU1_TA
    return rx_on(v->mem) && kick_ta(v, tagqw, n);
#else
    (void)v; (void)tagqw; (void)n; return 0;
#endif
}

const dc_vu1n_t dc_vu1_natives[] = {   /* sorted by key */
    { 0x3948d9adu, dc_vu1n_emnc }, { 0x3c86d23cu, n_3c86d23c }, { 0x41493c4eu, n_41493c4e }, { 0x45920168u, dc_vu1n_emnc }, { 0x51e3322au, n_51e3322a },
    { 0x5914e443u, n_5914e443 }, { 0x61ab6261u, dc_vu1n_61ab6261 }, { 0x6acba9e3u, dc_vu1n_6acba9e3 },
    { 0x7b747471u, dc_vu1n_7b747471 }, { 0x8a6fabeeu, n_8a6fabee }, { 0xc515657bu, dc_vu1n_c515657b },
    { 0xc7a466dau, n_c7a466da }, { 0xd8dd38e2u, n_d8dd38e2 },
    { 0xdb955cfau, dc_vu1n_db955cfa }, { 0xea11290fu, n_ea11290f }, { 0xfa46111fu, dc_vu1n_fa46111f },
};
const unsigned dc_vu1_nnatives = sizeof dc_vu1_natives / sizeof dc_vu1_natives[0];
#endif
