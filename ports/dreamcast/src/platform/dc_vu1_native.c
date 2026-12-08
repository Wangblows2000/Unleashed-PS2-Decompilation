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

/* skinned vertex: bone rows (51e3322a: M = A * (1 - pos.w) + B * pos.w, A = bone[uv.w], B = bone[uv.z]; 3c86d23c:
 * M = A = bone[pos.w]), then P = M * (pos, 1) (xyz: the program's P.w is never read) and the unnormalised N = M3x3 * n.
 * 32 bytes on SH-4 (assembly offsets: A 0, B 4, P 8, N 20). */
typedef struct { const float *A, *B; float P[3], N[3]; } skrec_t;
#ifdef DC_VU_SH4
typedef char skrec_size_check[sizeof(skrec_t) == 32 ? 1 : -1];
#endif
/* skin of one vertex from its record (C pass; the SH-4 assembly does the same operations in the same order) */
AI void skin_c(skrec_t *r, const dc_vq_t *p, const int fl, int want_p) {
    const float x = p[0].f[0], y = p[0].f[1], z = p[0].f[2], nx = p[1].f[0], ny = p[1].f[1], nz = p[1].f[2];
    const float *A = r->A, *B = r->B;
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
P2DECL(P) P2DECL(PI) P2DECL(L) P2DECL(LI) P2DECL(S2) P2DECL(S1)
typedef struct { const float *K; const float *nrm; dc_vq_t *out; uint32_t n; } vu1n_p3_t;
int vu1n_p3_L(vu1n_p3_t *a); int vu1n_p3_LI(vu1n_p3_t *a); int vu1n_p3_S(vu1n_p3_t *a);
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
 * runs, reset, EE access, UNPACK into 218-219 / 730-731 / 1016-1019; here: a packet over them) and the kernel are
 * unchanged.  The guard band's lower limits (VF16: the register, or the qword at VI6 on a cont entry) are read and
 * checked per batch into K2 28 / 30 / 32.
 * K2: 0 2^-12, 1 MAXF bits, 2-17 MVP lane-major (lane i: M0i M1i M2i M3i), 18 FMIN, 19 s25x, 20 s24x, 21 s25y, 22 s24y,
 *     23 s26x, 24 s27x, 25 s26y, 26 s27y, 27 s26w, 28 g0, 29 h0, 30 g1, 31 h1, 32 g3, 33 h3, 34 s26z, 35 s27z, 36 s25w,
 *     37 s24w, 38 255, 39 16, 40 FMIN, 41 2^31
 * K3: 0 2^-12, 1 cap rgb (VF18.y), 2 cap a (VF18.z), 3 FMIN, 4 MAXF, 5-20 L lane-major, 21-36 C lane-major */
static struct {
    float K2[42] __attribute__((aligned(32)));
    float K3[37] __attribute__((aligned(32)));
    uint32_t gen, key; int ok;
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
    for (int i = 0; i < 4; i++) { K[2 + 4 * i] = M[i]; K[3 + 4 * i] = M[4 + i]; K[4 + 4 * i] = M[8 + i]; K[5 + 4 * i] = M[12 + i]; }
    K[18] = FMIN_N; K[19] = f25[0]; K[20] = f24[0]; K[21] = f25[1]; K[22] = f24[1];
    K[23] = f26[0]; K[24] = f27[0]; K[25] = f26[1]; K[26] = f27[1]; K[27] = f26[3];
    K[29] = h0; K[31] = h1; K[33] = h3;
    K[34] = f26[2]; K[35] = f27[2]; K[36] = f25[3]; K[37] = f24[3]; K[38] = 255.0f; K[39] = 16.0f; K[40] = FMIN_N;
    K[41] = 2147483648.0f;
    K3[0] = 0.000244140625f; K3[1] = capc; K3[2] = capa; K3[3] = FMIN_N; K3[4] = vu_u2f(VU_MAXF_BITS);
    for (int i = 0; i < 4; i++)
        for (int k = 0; k < 4; k++) { K3[5 + 4 * i + k] = L[4 * k + i]; K3[21 + 4 * i + k] = C[4 * k + i]; }
}

#ifndef DC_VU1_TA
#define DC_VU1_TA 1
#endif
#if DC_VU1_TA
/* ---- direct TA path (dc_vu1_ta.h, docs/VU1.md "Direct TA path"): the batch's GIF packet converted into the TA pool
 * here instead of XGKICK -> dc_gs_gif_stream, when src/pvr/gs_pvr.c takes it (weak: not linked in host tests).
 * Everything below runs in the caller's FPSCR (dc_vu1_caller_fp), the parser's arithmetic environment. */
#include "dc_vu1_ta.h"
extern __typeof__(gs_pvr_vu_begin) gs_pvr_vu_begin __attribute__((weak));
extern __typeof__(gs_pvr_vu_grow) gs_pvr_vu_grow __attribute__((weak));
extern __typeof__(gs_pvr_vu_end) gs_pvr_vu_end __attribute__((weak));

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
    const float fx = ((float)(int32_t)(w[8] & 0xFFFF) - k->ofx) * k->kx, fy = ((float)(int32_t)(w[9] & 0xFFFF) - k->ofy) * k->ky;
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
 * writes nothing.  A vertex is converted only when an entry is written (ADC runs convert nothing). */
#define TA_ADC(w) (((w)[11] >> 15) & 1)
static inline void ta_put_vert(dc_vu1_ta_t *k, uint32_t **pd, uint32_t **pdend, const uint32_t *w) {
    uint32_t *d = *pd;
    if (d == *pdend) { k->d = d; d = gs_pvr_vu_grow(k); *pdend = k->dend; }
    uint32_t e[8] __attribute__((aligned(8)));
    ta_vert(k, w, e);
    ta_put(d, e);
    k->last = d; *pd = d + 8; k->nput++;
}
/* vertex i (w = its words, i >= 2) */
static inline void ta_step(dc_vu1_ta_t *k, uint32_t **pd, uint32_t **pdend, const uint32_t *w, uint32_t i) {
    const int p3 = i >= 3 && !TA_ADC(w - 12);
    if (TA_ADC(w)) { if (p3) k->last[0] = TA_EOL; return; }
    if (!p3) { ta_put_vert(k, pd, pdend, w - 24); ta_put_vert(k, pd, pdend, w - 12); }
    ta_put_vert(k, pd, pdend, w);
}
#if defined(DC_VU_SH4) && DC_VU1N_ASM
/* pass 4 in assembly (native_sh4.s): from vertex i while the chunk has room for 3 entries; returns the next vertex */
uint32_t vu1n_ta_s(dc_vu1_ta_t *k, const uint32_t *w, uint32_t i, uint32_t n);
uint32_t vu1n_ta_z(dc_vu1_ta_t *k, const uint32_t *w, uint32_t i, uint32_t n);
#include <stddef.h>
typedef char ta_off_check[(offsetof(dc_vu1_ta_t, kx) == 8 && offsetof(dc_vu1_ta_t, fu0) == 40 && offsetof(dc_vu1_ta_t, zadd) == 56
                           && offsetof(dc_vu1_ta_t, fogmask) == 60 && offsetof(dc_vu1_ta_t, c8) == 72
                           && offsetof(dc_vu1_ta_t, last) == 104) ? 1 : -1];
#endif
/* the packet's n vertices (g: first vertex qword) into the TA pool */
static void ta_conv(dc_vu1_ta_t *k, const uint32_t *g, uint32_t n) {
    k->last = NULL; k->nput = 0;
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    uint32_t (*const fn)(dc_vu1_ta_t *, const uint32_t *, uint32_t, uint32_t) = k->mode ? vu1n_ta_s : vu1n_ta_z;
    for (uint32_t i = 2; i < n;) {
        uint32_t *const d0 = k->d;
        i = fn(k, g + 12 * i, i, n);
        k->nput += (uint32_t)(k->d - d0) / 8;
        if (i < n) {                  /* chunk end within 3 entries: this vertex in C (gs_pvr_vu_grow) */
            uint32_t *d = k->d, *dend = k->dend;
            ta_step(k, &d, &dend, g + 12 * i, i);
            k->d = d; i++;
        }
    }
#else
    uint32_t *d = k->d, *dend = k->dend;
    for (uint32_t i = 2; i < n; i++) ta_step(k, &d, &dend, g + 12 * i, i);
    k->d = d;
#endif
    k->ntri = k->ndraw;
    k->pre = TA_ADC(g + 12 * (n - 1)) ? 2 : 3;
    if (k->pre == 2) { ta_vert(k, g + 12 * (n - 2), k->pfx[0]); ta_vert(k, g + 12 * (n - 1), k->pfx[1]); }   /* unsent prefix */
}
typedef struct { dc_vu1_ta_t *k; const uint32_t *tag, *g; uint32_t n; } ta_arg_t;
static int ta_run(void *p) {      /* caller FPSCR: scan, begin, convert, end; 0 = not taken */
    const ta_arg_t *a = (const ta_arg_t *)p;
    dc_vu1_ta_t *k = a->k;
    const uint32_t n = a->n, *g = a->g;
    uint32_t npos = 0, ndraw = 0, ilo = 0, ihi = 0; float qlo = 0.0f, qhi = 0.0f;
    for (uint32_t i = 0; i < n; i++) {    /* depth-fit extremes (first vertex with the min / max Q > 0), drawn count */
        const uint32_t *w = g + 12 * i;
        const float q = vu_u2f(w[2]);
        if (q > 0.0f) {
            if (!npos++) { qlo = qhi = q; ilo = ihi = i; }
            else if (q < qlo) { qlo = q; ilo = i; }
            else if (q > qhi) { qhi = q; ihi = i; }
        }
        ndraw += i >= 2 && !((w[11] >> 15) & 1);
    }
    k->npos = npos; k->ndraw = ndraw;
    if (npos) { k->qlo = qlo; k->zlo = ta_zf(g + 12 * ilo); k->qhi = qhi; k->zhi = ta_zf(g + 12 * ihi); }
    if (!gs_pvr_vu_begin(a->tag, k)) return 0;
    ta_conv(k, g, n);
    gs_pvr_vu_end(k, g, n);
    return 1;
}
/* 1 = the packet at TOP+112 went to the TA pool directly */
static int ta_direct(dc_vu1_t *v, uint32_t top, uint32_t n) {
    dc_vu1_ta_t k __attribute__((aligned(32)));
    const ta_arg_t a = { &k, v->mem[top + 112].u, v->mem[top + 113].u, n };
    if (!dc_vu1_caller_fp(ta_run, (void *)&a)) return 0;
    dc_vu1_stats.xgkick++; dc_vu1_stats.ta_direct++;
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
    dc_vu1_prof_direct(n);
#endif
    return 1;
}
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
    if (kc.gen != dc_vu1_kgen || kc.key != (uint32_t)fl) { kc_build(v, fl); kc.gen = dc_vu1_kgen; kc.key = (uint32_t)fl; }
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3];
    if (!(kc.ok && gb_ok(g0) && gb_ok(g1) && gb_ok(g3))) return 1;
    kc.K2[28] = g0; kc.K2[30] = g1; kc.K2[32] = g3;
    const float *K = kc.K2, *K3 = kc.K3;
    float cs = f16[2];
    float a0 = v->vf[28][0], a1 = v->vf[28][1], a2 = v->vf[28][2];    /* cull history: VF28 = previous screen xyz, */
    float b0 = v->vf[29][0], b1 = v->vf[29][1], b2 = v->vf[29][2];    /* VF29 = the one before */
    const dc_vq_t *in = &m[top + 2];
    skrec_t rec[skin ? NV_MAX : 1];
    if (skin) {                       /* pass 1: bone rows (the program skins in place; here into rec) */
        for (uint32_t i = 0; i < n; i++) {
            const dc_vq_t *p = &in[3 * i];
            if (fl & K_SKIN2) {
                const uint32_t ba = (p[2].u[2] + 384) & 0x3FF, bb = (p[2].u[3] + 384) & 0x3FF;
                if (ba > 1020 || bb > 1020) return 1;              /* a bone's 4 rows wrap VU memory */
                rec[i].A = m[bb].f; rec[i].B = m[ba].f;
            } else {
                const uint32_t b = (p[0].u[3] + 384) & 0x3FF;
                if (b > 1020) return 1;
                rec[i].A = rec[i].B = m[b].f;
            }
        }
        {   /* the skin pass leaves its last vertex in VF28 / VF29: the first two cull tests read them */
            skrec_t *r = &rec[n - 1];
            skin_c(r, &in[3 * (n - 1)], fl, 0);
            if (fl & K_SKIN2) {
                const float l2 = nrm_l2(r->N), qn = rcp(vsqrt(fabsf(l2)));
                a0 = l2; a1 = r->N[1] * r->N[1]; a2 = r->N[2] * r->N[2];
                b0 = r->N[0] * qn; b1 = r->N[1] * qn; b2 = r->N[2] * qn;
            } else { b0 = r->N[0]; b1 = r->N[1]; b2 = r->N[2]; }
        }
#if !SKIN_IN_P2
        for (uint32_t i = 0; i < n; i++) skin_c(&rec[i], &in[3 * i], fl, 1);
#endif
    }
    dc_vq_t *const o0 = &m[top + 113];                            /* vertex i: ST o0[3i], RGBAQ o0[3i+1], XYZF2 o0[3i+2] */
    cpq(&m[top + 112], &m[top + 1]);                              /* GIF tag */
#if defined(DC_VU_SH4) && DC_VU1N_ASM
    {   /* pass 2 (assembly; skinned: with the skin of each vertex) */
        vu1n_p2_t a __attribute__((aligned(8))) = { K, in, rec, o0, n, v->vf[1], { 0, 0 }, { a0, a1, a2, b0, b1, b2, cs, v->q } };
        const int r = (fl & K_SKIN2) ? P2FN(S2)(&a) : (fl & K_SKIN1) ? P2FN(S1)(&a)
                    : (fl & K_PRELIT) ? ((fl & K_ITOF_UV) ? P2FN(PI)(&a) : P2FN(P)(&a))
                    : ((fl & K_ITOF_UV) ? P2FN(LI)(&a) : P2FN(L)(&a));
        if (r) return 1;                                          /* guard band: translated program (clipper) */
        a0 = a.h[0]; a1 = a.h[1]; a2 = a.h[2]; b0 = a.h[3]; b1 = a.h[4]; b2 = a.h[5]; cs = a.h[6]; v->q = a.h[7];
    }
    if (!(fl & K_PRELIT)) {           /* pass 3 (assembly) */
        vu1n_p3_t a = { K3, skin ? &rec[0].N[0] : in[1].f, o0 + 1, n };
        if (skin) vu1n_p3_S(&a); else if (fl & K_ITOF_N) vu1n_p3_LI(&a); else vu1n_p3_L(&a);
    }
#else
    {   /* pass 2: clip = MVP * (pos, 1), Q, ST, screen, guard band, fog, backface, XYZF2 (+ prelit colour) */
        const float g0 = K[28], h0 = K[29], g1 = K[30], h1 = K[31], g3 = K[32], h3 = K[33];
        float q = v->q;
        dc_vq_t *o = o0;
        for (uint32_t i = 0; i < n; i++, o += 3) {
            const dc_vq_t *p = &in[3 * i];
            float px, py, pz;
            if (skin) { px = rec[i].P[0]; py = rec[i].P[1]; pz = rec[i].P[2]; }
            else { px = p[0].f[0]; py = p[0].f[1]; pz = p[0].f[2]; }
            /* ((M0 x + M1 y) + M2 z) + M3 (times VF0.w = 1) per lane */
            const float c0 = ((K[2] * px + K[3] * py) + K[4] * pz) + K[5];
            const float c1 = ((K[6] * px + K[7] * py) + K[8] * pz) + K[9];
            const float c2 = ((K[10] * px + K[11] * py) + K[12] * pz) + K[13];
            const float c3 = ((K[14] * px + K[15] * py) + K[16] * pz) + K[17];
            q = rcp(c3);
            float u = p[2].f[0], t = p[2].f[1];
            if (fl & K_ITOF_UV) { u = itof12(u); t = itof12(t); }
            o[0].f[0] = (u * K[19] + K[20]) * q; o[0].f[1] = (t * K[21] + K[22]) * q; o[0].f[2] = q;
            o[0].u[3] = (fl & K_SKIN2) ? 0x3F800000u : p[2].u[3];   /* the 2-bone pass rewrites uv as (u, v, -, 1) */
            if (fl & K_PRELIT) cpq(&o[1], &p[1]);
            /* screen; guard band (the program: sign flags of VF16 - s and s - VF17 on x, y, w; all set = inside) */
            const float x = c0 * K[23] * q + K[24], y = c1 * K[25] * q + K[26], w = c3 * K[27];
            if (!(g0 < x && g1 < y && g3 < w && x < h0 && y < h1 && w < h3)) return 1;   /* clipper: translated program */
            const float z = c2 * K[34] * q + K[35];
            const float fog = vmin(vmax(K[37] + K[36] * q, 0.0f), 255.0f);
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
    if (!(fl & K_PRELIT)) {           /* pass 3: colour = clamp(C (VF9-12) * max(L * (n, 1), 0)) */
        const float capc = K3[1], capa = K3[2], *L = &K3[5], *C = &K3[21];   /* lane-major: L[4i + k] = L_k.lane i */
        dc_vq_t *o = o0 + 1;
        for (uint32_t i = 0; i < n; i++, o += 3) {
            float nx, ny, nz;
            if (skin) {               /* the skin pass's normalisation */
                const float *N = rec[i].N, qn = rcp(vsqrt(fabsf(nrm_l2(N))));
                nx = N[0] * qn; ny = N[1] * qn; nz = N[2] * qn;
            } else { const float *pn = in[3 * i + 1].f; nx = pn[0]; ny = pn[1]; nz = pn[2]; }
            if (fl & K_ITOF_N) { nx = itof12(nx); ny = itof12(ny); nz = itof12(nz); }
            const float l0 = vmax(((L[0] * nx + L[1] * ny) + L[2] * nz) + L[3], 0.0f);
            const float l1 = vmax(((L[4] * nx + L[5] * ny) + L[6] * nz) + L[7], 0.0f);
            const float l2 = vmax(((L[8] * nx + L[9] * ny) + L[10] * nz) + L[11], 0.0f);
            const float l3 = vmax(((L[12] * nx + L[13] * ny) + L[14] * nz) + L[15], 0.0f);
            const float k0 = ((C[0] * l0 + C[1] * l1) + C[2] * l2) + C[3] * l3;
            const float k1 = ((C[4] * l0 + C[5] * l1) + C[6] * l2) + C[7] * l3;
            const float k2 = ((C[8] * l0 + C[9] * l1) + C[10] * l2) + C[11] * l3;
            const float k3 = ((C[12] * l0 + C[13] * l1) + C[14] * l2) + C[15] * l3;
            o->u[0] = (uint32_t)(int32_t)vmax(vmin(k0, capc), 0.0f);
            o->u[1] = (uint32_t)(int32_t)vmax(vmin(k1, capc), 0.0f);
            o->u[2] = (uint32_t)(int32_t)vmax(vmin(k2, capc), 0.0f);
            o->u[3] = (uint32_t)(int32_t)vmax(vmin(k3, capa), 0.0f);
        }
    }
#endif
#if DC_VU1_TA
    if (!(dc_vu1_ta_on && gs_pvr_vu_begin && ta_direct(v, top, n)))
#endif
        dc_vu1_xgkick(v, top + 112);
    {   /* the packet (TOP+112 ..) overwrote a cached constant qword (218-219, 730-731, 1016-1019) */
        const uint32_t lo = top + 112, hi = top + 112 + 3 * n;
        if (hi >= 218 && (lo <= 219 || (lo <= 731 && hi >= 730) || hi >= 1016)) dc_vu1_kgen++;
    }
    /* registers the program leaves that later runs read */
    v->vf[16][0] = K[28]; v->vf[16][1] = K[30]; v->vf[16][2] = cs; v->vf[16][3] = K[32];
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
