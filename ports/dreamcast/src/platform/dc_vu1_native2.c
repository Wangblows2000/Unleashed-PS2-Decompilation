/* Native SH-4 kernels for four more Ninja mesh programs (docs/VU1.md "Native kernels"; dc_vu1_native.c covers the
 * family programs).  dc_vu1_run calls dc_vu1n_<key>(v, pc) at every dispatch of the program: -1 batch done (packet
 * kicked, TPC and every register the program leaves set), 0 not a batch entry, 1 handed back (nothing the program
 * reads changed; the translated program runs the batch).
 *
 * No-clip programs (render state 0x2000: the family program without guard band, backface cull or library call):
 *   6acba9e3  k 0x80003000 (rigid prelit; c7a466da without clipping)   colour = the batch's RGBA qword, uv ITOF12
 *   db955cfa  k 0x2800 (lit; 41493c4e without clipping)                 colour = clamp(C * max(L * (n, 1), 0))
 *   fa46111f  k 0x80002800 (rigid lit; 5914e443 without clipping)       as db955cfa, uv + normal ITOF12
 *   c515657b  (rigid prelit; d8dd38e2 without clipping)                 as 6acba9e3, uv V2-32 floats (no ITOF12)
 * Init (MSCAL 0, translated): VF1-4 = viewport * MVP (VF20-23 from mem[730] / mem[731]), VF5-8 light matrix L
 * (mem[1016]), VF9-12 colour matrix C (mem[1020] * VF16 / VF17), VF15 / VF24 fog (mem[218] / mem[219]), VF18 caps,
 * VF27 = mem[731] (its w lane is the STQ qwords' w), XGKICK of the PRMODE packet.  Batch (entry 47 after the init,
 * then the program's resume address), n = mem[TOP].x vertices (pos, RGBA or normal, uv) at TOP+2, per vertex:
 *   P = VF1-4 * (pos, 1), Q = 1 / P.w, STQ = (s, t, 1) * Q, XYZF2 = FTOI4(P.xyz * Q, clamp(VF15.w + VF24.w * Q, 0, 255))
 * written after the tag copy at TOP+112 (ST, RGBAQ, XYZF2 per vertex) and kicked.
 * Hand back: n outside 1-35 (35: the reads past the last vertex stay below the packet at TOP+112, so the order of the
 * program's loads and stores does not matter) or the packet wrapping VU memory.
 *
 * 61ab6261 (k 0x80000810, render state 0x10: environment-mapped rigid lit meshes): see em_batch; 7b747471 the same
 * program with V3-32 normals (41493c4e's env variant: no ITOF12 on the normal).
 *
 * Exactness: every float operation is the program's, in its order (fp-contract off; products by VF0.w = 1 dropped,
 * exact); "k3" (the family's pass-3 shortcut, dc_vu1_native.c kc_build): L lane 3 = (+-0, +-0, +-0, 1) and C lane 3 =
 * (+-0, +-0, +-0, c) give l3 = 1, C3 * l3 = C3 and the alpha lane the per-batch constant FTOI0(clamp(c)) exactly for
 * finite normals.  Registers are left as the program leaves them, including its software pipeline's reads past the
 * last vertex (vertex n, the position / normal of n + 1).  Host test: tests/vu1/meshrun.c -N on mesh_corpus.py
 * --state 0x2000 / 0x10 corpora (GIF and every register / memory word equal to the translation).
 * SH-4: the constant blocks are read with FMOV.S @Rn+ (inline asm loads; GCC otherwise keeps one address register per
 * coefficient and spills them), all arithmetic stays C.
 */
#pragma GCC optimize("fp-contract=off")   /* the game Makefile builds src/platform with plain KOS_CFLAGS */
#include <math.h>
#include <stddef.h>
#include <string.h>
#include "dc_vu1.h"
#include "dc_vu1_rt.h"
#include "dc_sd.h"
#include "dc_nnmesh.h"
#include "../pvr/dc_stats.h"

#ifndef DC_VU1_NATIVE
#define DC_VU1_NATIVE 1
#endif
#if DC_VU1_NATIVE

#define AI static inline __attribute__((always_inline))
#define NC_MAX 35
#define FMIN_N 1.17549435e-38f
enum { NC_PRELIT = 1, NC_ITOF_UV = 2, NC_ITOF_N = 4, NC_EM = 8 };

/* dc_vu1_native.c: the batch packet (tag at qword tagqw + n PACKED ST / RGBAQ / XYZF2 vertices) direct to the TA when
 * gs_pvr takes it, else XGKICK.  Weak: XGKICK without it (dc_gs_gif_stream closes an open TA batch first). */
extern void dc_vu1n_kick(dc_vu1_t *v, uint32_t tagqw, uint32_t n) __attribute__((weak));
/* dc_vu1_native.c (relaxed guard band, docs/VU1.md): the packet to the TA unclipped when the program's clipping is on,
 * every w is inside and x / y may be beyond the guard band (the PVR clips at the tile edges); 1 = taken, 0 = not
 * (TA off, clipping off, refused: nothing changed).  Weak: never taken without it. */
extern int dc_vu1n_kick_relaxed(dc_vu1_t *v, uint32_t tagqw, uint32_t n) __attribute__((weak));
/* dc_vu1_native.c (dc_vu1.h "Compact packet"): weak, never taken without it */
extern int dc_vu1n_ta_iv(dc_vu1_t *v, uint32_t tagqw, const uint32_t *iv, uint32_t n) __attribute__((weak));
extern int dc_vu1n_ta_iv_on(void) __attribute__((weak));
extern void dc_vu1n_xgkick(dc_vu1_t *v, uint32_t addr) __attribute__((weak));

AI float itof12(float x) { return (float)(int32_t)vu_f2u(x) * 0.000244140625f; }
AI float vmax0(float a) { return a > 0.0f ? a : 0.0f; }
AI float vmin(float a, float b) { return a < b ? a : b; }
AI float rcp(float b) { return fabsf(b) < FMIN_N ? vu_u2f((vu_f2u(b) & 0x80000000u) | VU_MAXF_BITS) : 1.0f / b; }  /* vu_div(1, b) */
/* Branch-free forms for the per-vertex loops (flycast: a block per branch, its first 3 memory ops 5 cycles each with
 * the MMU on; a clamp branch split the loop into ~20 blocks): the results of the compare / select forms above for
 * every input, NaN included (FTRC: truncate, saturate, NaN -> INT_MIN) */
#ifdef DC_VU_SH4
AI uint32_t fbits(float f) { uint32_t u; __asm__("flds %1,fpul\n\tsts fpul,%0" : "=r"(u) : "f"(f) : "fpul"); return u; }
AI float ubits(uint32_t u) { float f; __asm__("lds %1,fpul\n\tfsts fpul,%0" : "=f"(f) : "r"(u) : "fpul"); return f; }
AI int32_t ftrc_i(float x) { int32_t r; __asm__("ftrc %1,fpul\n\tsts fpul,%0" : "=r"(r) : "f"(x) : "fpul"); return r; }
AI uint32_t fge(float a, float b) {             /* a >= b (FCMP/GT, FCMP/EQ) */
    uint32_t r, t;
    __asm__("fcmp/gt %3,%2\n\tmovt %0\n\tfcmp/eq %3,%2\n\tmovt %1\n\tor %1,%0" : "=&r"(r), "=&r"(t) : "f"(a), "f"(b) : "t");
    return r;
}
#else
AI uint32_t fbits(float f) { return vu_f2u(f); }
AI float ubits(uint32_t u) { return vu_u2f(u); }
AI int32_t ftrc_i(float x) { return (int32_t)vu_f2u(vu_ftoi(x, 1.0f)); }
AI uint32_t fge(float a, float b) { return a >= b; }
#endif
AI uint32_t msk(uint32_t c) { uint32_t m = -c; __asm__("" : "+r"(m)); return m; }   /* 0 / ~0, opaque: gcc no branch */
AI float itof12u(uint32_t u) { return (float)(int32_t)u * 0.000244140625f; }                  /* itof12 of the bits */
AI float vmax0b(float a) { return ubits(fbits(a) & msk(a > 0.0f)); }                   /* vmax0 */
AI float rcpb(float b) {                                                                       /* rcp */
    const uint32_t t = msk(fabsf(b) < FMIN_N), r = fbits(1.0f / b);
    return ubits((r & ~t) | (((fbits(b) & 0x80000000u) | VU_MAXF_BITS) & t));
}
/* vu_ftoi(vmax0(vmin(r, cap)), 1.0f) as an integer, tcap = FTRC(cap): FTRC is monotonic, so the select of the
 * truncated values (r < cap, false for NaN) then max 0 */
AI uint32_t ftoi0c(float r, float cap, int32_t tcap) {
    const int32_t t = (int32_t)((uint32_t)tcap ^ (((uint32_t)ftrc_i(r) ^ (uint32_t)tcap) & msk(r < cap)));
    return (uint32_t)(t & ~(t >> 31));
}
/* vu_ftoi(vmin(vmax0(x), 255), 16.0f) as an integer: FTRC(x * 16) clamped to 0 .. 4080 (x * 16 exact or saturating) */
AI uint32_t ftoi4f(float x) {
    int32_t t = ftrc_i(x * 16.0f);
    t &= ~(t >> 31);
    const int32_t d = t - 4080;
    return (uint32_t)(t - (d & ~(d >> 31)));
}
AI void cpq(dc_vq_t *d, const dc_vq_t *s) { const uint32_t a = s->u[0], b = s->u[1], c = s->u[2], e = s->u[3]; d->u[0] = a; d->u[1] = b; d->u[2] = c; d->u[3] = e; }
AI void vld(float *d, const dc_vq_t *s) { const float a = s->f[0], b = s->f[1], c = s->f[2], e = s->f[3]; d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
/* [lo, hi] (qwords) holds a constant the dc_vu1_native.c kernels cache (218-219, 730-731, 1016-1019) */
AI int kc_hit(const uint32_t lo, const uint32_t hi) {   /* bitwise: no branch */
    return (hi >= 218) & ((lo <= 219) | ((lo <= 731) & (hi >= 730)) | (hi >= 1016));
}
/* guard band limit usable with a direct compare (dc_vu1_native.c gb_ok): g - s < 0 <=> g < s when g is +0 or
 * 2^-100 <= |g| <= 2^26 (no flushed difference; s is a computed value, never denormal) */
AI int gb_ok(float g) {
    const float a = fabsf(g);
    return a <= 67108864.0f && (a >= 7.88860905e-31f || vu_f2u(g) == 0u);
}
AI uint32_t gb_okb(const float g) {   /* gb_ok on the bits, no branch (dc_vu1_native.c gb_okb) */
    const uint32_t u = vu_f2u(g), a = u & 0x7FFFFFFFu;
    return (a <= 0x4C800000u) & ((a >= 0x0D800000u) | (u == 0u));
}

/* the next constant of a block (SH-4: FMOV.S @Rn+) */
#ifdef DC_VU_SH4
AI float kl(const float **p) { float r; __asm__("fmov.s @%0+,%1" : "+r"(*p), "=f"(r) : "m"(**p)); return r; }
#else
AI float kl(const float **p) { return *(*p)++; }
#endif
/* one lane of a VU 4x4 chain, coefficients in order: ((k0 x + k1 y) + k2 z) + k3 (MADD by VF0.w), or + k3 w */
AI float l3t(const float **p, const float x, const float y, const float z) {
    float a = kl(p) * x; float b = kl(p) * y; a = a + b; b = kl(p) * z; a = a + b; return a + kl(p);
}
AI float l4t(const float **p, const float x, const float y, const float z, const float w) {
    float a = kl(p) * x; float b = kl(p) * y; a = a + b; b = kl(p) * z; a = a + b; b = kl(p) * w; return a + b;
}

/* Constant block, rebuilt when dc_vu1_kgen (translated runs, which include every init; UNPACK into 218-219 /
 * 730-731 / 1016-1019; EE access) or the kernel changes.  Every value is a register the init set (the batches leave
 * them unchanged), plus 61ab6261's viewport mem[730] / mem[731] (its per-vertex reload).
 *   K: 0-15 MVP lanes (VF1-4: lane i = coefficients i, 4 + i, 8 + i, 12 + i), 16-31 L lanes (VF5-8), 32-47 C lanes
 *   (VF9-12; k3: lanes 0-2 as ((C0 l0 + C1 l1) + C2 l2) + C3 at 32-43); 48-51 E (61ab6261: mem[1008-1011] lanes,
 *   copied per batch: no generation covers them) ... */
static struct {
    float K[64] __attribute__((aligned(32)));
    float KP[16] __attribute__((aligned(32)));   /* MVP lanes in pairs (dc_sd_nc_*: FMOV.D): KP[8 (i / 2) + 2 j + i % 2] = K[4 i + j] */
    float C[8];                                  /* dc_sd_nc_*: fa fb 255 16 FMIN MAXF 2^-12 w27 */
    float fa, fb, capc, capa, h0, h1, h3, s26[4], s27[4];
    uint32_t gen, key, w27, a3; int k3, ok; int32_t tcc, tca;
} nk = { .gen = ~0u };
static uint32_t nk_seq;                                           /* nk_build / nk_key count (caches of nk's values key on it) */
/* the kernel's part of nk (fog, 61ab6261's viewport); the rest is the same for every kernel at one dc_vu1_kgen */
static void nk_key(const dc_vu1_t *v, const int fl) {
    nk_seq++;
    if (fl & NC_EM) { nk.fa = v->vf[28][3]; nk.fb = v->vf[29][3]; vld(nk.s26, &v->mem[730]); vld(nk.s27, &v->mem[731]); }
    else { nk.fa = v->vf[15][3]; nk.fb = v->vf[24][3]; }
    nk.C[0] = nk.fa; nk.C[1] = nk.fb;
}
static void nk_build(const dc_vu1_t *v, const int fl) {
    /* no branch, no copy: the lanes and pairs as words (unrolled), the k3 test on the words in three terms (an asm
     * barrier each: no spills), gb_okb for ok (flycast: a block per branch) */
    typedef uint32_t __attribute__((may_alias)) u32a;
    const u32a *const M = (const u32a *)v->vf[1], *const L = (const u32a *)v->vf[5], *const C = (const u32a *)v->vf[9];
    u32a *const u = (u32a *)nk.K;
    const float *const K = nk.K;
#pragma GCC unroll 16
    for (int x = 0; x < 16; x++) { const int i = x >> 2, j = x & 3; u[x] = M[4 * j + i]; u[16 + x] = L[4 * j + i]; u[32 + x] = C[4 * j + i]; }
#define K_Z(i) ((u[i] & 0x7FFFFFFFu) == 0u)                          /* +-0 */
#define K_NZ(i) (K_Z(i) | ((u[i] & 0x7F800000u) != 0u))              /* +-0 or normal (exponent 255: documented) */
    uint32_t k3 = K_Z(28) & K_Z(29) & K_Z(30) & (u[31] == 0x3F800000u);
    __asm__("" : "+r"(k3));
    k3 &= K_NZ(35) & K_NZ(39) & K_NZ(43);
    __asm__("" : "+r"(k3));
    k3 &= K_Z(44) & K_Z(45) & K_Z(46) & K_NZ(47);
    nk.k3 = (int)k3;
#undef K_Z
#undef K_NZ
#ifdef DC_VU1N_NOK3                                                 /* test builds: the general colour path */
    nk.k3 = 0;
#endif
    nk.capc = v->vf[18][1]; nk.capa = v->vf[18][2];
    nk.tcc = ftrc_i(nk.capc); nk.tca = ftrc_i(nk.capa);
    nk.a3 = ftoi0c(K[47], nk.capa, nk.tca);                        /* vu_ftoi(vmax0(vmin(K[47], capa)), 1.0f) */
    nk_key(v, fl);
    nk.w27 = vu_f2u(v->vf[27][3]);
    {
        u32a *const kp = (u32a *)nk.KP;
#pragma GCC unroll 16
        for (int x = 0; x < 16; x++) { const int i = x >> 2, j = x & 3; kp[8 * (i >> 1) + 2 * j + (i & 1)] = u[x]; }
    }
    nk.C[2] = 255.0f; nk.C[3] = 16.0f; nk.C[4] = FMIN_N; nk.C[5] = vu_u2f(VU_MAXF_BITS);
    nk.C[6] = 0.000244140625f; nk.C[7] = vu_u2f(nk.w27);
    nk.h0 = v->vf[17][0]; nk.h1 = v->vf[17][1]; nk.h3 = v->vf[17][3];
    nk.ok = (int)(gb_okb(nk.h0) & gb_okb(nk.h1) & gb_okb(nk.h3));
}
AI void nk_get(const dc_vu1_t *v, const int fl) {
    if (__builtin_expect((nk.gen ^ dc_vu1_kgen) | (nk.key ^ (uint32_t)fl), 0)) {
        if (nk.gen != dc_vu1_kgen) nk_build(v, fl);
        else nk_key(v, fl);                                       /* another kernel at the same generation */
        nk.gen = dc_vu1_kgen; nk.key = (uint32_t)fl;
    }
}
/* colour of a lit vertex: FTOI0(max(min(C * max(L * (n, 1), 0), caps), 0)) into o (4 lanes), branch-free (nk.tcc /
 * nk.tca: the caps truncated) */
AI void lit(const float *K, const int k3, const uint32_t a3, const float capc, const float capa, const float nx,
            const float ny, const float nz, dc_vq_t *o) {
    const int32_t tcc = nk.tcc, tca = nk.tca;
    const float *k = K + 16;
    const float l0 = vmax0b(l3t(&k, nx, ny, nz)), l1 = vmax0b(l3t(&k, nx, ny, nz)), l2 = vmax0b(l3t(&k, nx, ny, nz));
    if (k3) {
        k = K + 32;
        const float r = l3t(&k, l0, l1, l2), g = l3t(&k, l0, l1, l2), b = l3t(&k, l0, l1, l2);
        o->u[0] = ftoi0c(r, capc, tcc); o->u[1] = ftoi0c(g, capc, tcc); o->u[2] = ftoi0c(b, capc, tcc); o->u[3] = a3;
    } else {
        const float l3 = vmax0b(l3t(&k, nx, ny, nz));
        const float r = l4t(&k, l0, l1, l2, l3), g = l4t(&k, l0, l1, l2, l3), b = l4t(&k, l0, l1, l2, l3), a = l4t(&k, l0, l1, l2, l3);
        o->u[0] = ftoi0c(r, capc, tcc); o->u[1] = ftoi0c(g, capc, tcc); o->u[2] = ftoi0c(b, capc, tcc);
        o->u[3] = ftoi0c(a, capa, tca);
    }
}
/* L * (n, 1) clamped (the program's VF13), C * l partial (its ACC after MULA / MADDA of l.x / l.y): end registers */
AI void lit_regs(dc_vu1_t *v, const float nx, const float ny, const float nz, const int acc) {
    const float *L = v->vf[5], *C = v->vf[9];
    float l[4];
    for (int j = 0; j < 4; j++) l[j] = vmax0(((L[j] * nx + L[4 + j] * ny) + L[8 + j] * nz) + L[12 + j]);
    for (int j = 0; j < 4; j++) v->vf[13][j] = l[j];
    if (acc) for (int j = 0; j < 4; j++) v->acc[j] = C[j] * l[0] + C[4 + j] * l[1];
}

/* The registers a batch leaves besides TPC (its last vertex, then the program's software pipeline reading past it:
 * vertex n, the position / normal of n + 1) are written lazily: nc_batch records what they need (nct) and sets
 * dc_vu1_tail (dc_vu1.h); dc_vu1.c's dc_vu1_sync runs it.  They are a function of nct, VF1-4 and VU memory ([TOP, TOP+112)
 * and the packet's last vertex), and every batch writes the same set (VF16 19 20 21 22 25-28 13 14, ACC, Q, I, VI1-5),
 * so only the last batch's matter, as long as the flush comes before anything else reads or writes VU1 registers or
 * VU memory: dc_vu1.c syncs in dc_vu1_run, UNPACK, EE access, reset and before every stream-direct handler but the
 * prelit no-clip ones (they read none of these registers and replace the pending record; dc_sd.c syncs before it
 * gathers their input into VU memory itself).  A no-clip batch after a
 * no-clip batch thus skips the previous tail (DR: ~27 batches per mesh).  Same values as the eager tail
 * (tests/vu1 sdtest / meshrun: registers compared after dc_vu1_sync).  Only batches from the VIF streams (sb, SH-4) are
 * lazy: a batch through dc_vu1_run is followed by codes taken one by one, which would sync at once. */
static struct { uint32_t t16, n, fl; float q, X, Y, Z, F, S, T; uint32_t fq; float fa, fb; } nct;   /* fq: F from fa + fb q (nc_tail_run) */
AI void nc_tail(dc_vu1_t *v, const uint32_t t16, const uint32_t n, const int fl, const float q, const float X, const float Y,
                const float Z, const float F, const float S, const float T) {
    dc_vq_t *const m = v->mem;
    const uint32_t top = t16 & 0x3FF;
    const dc_vq_t *const o = &m[top + 113 + 3 * n];
    /* registers: the last vertex, then the software pipeline's reads past it (vertex n, position / normal of n + 1) */
    const float *const M = v->vf[1];
    const dc_vq_t *const g = &m[top + 2 + 3 * n];                 /* vertex n (top + 113 + 3n <= 1024: no wrap) */
    const dc_vq_t *const g1 = &m[(top + 5 + 3 * n) & 0x3FF], *const g1n = &m[(top + 6 + 3 * n) & 0x3FF];
    const float gx = g[0].f[0], gy = g[0].f[1], gz = g[0].f[2];
    float a[4];
    for (int j = 0; j < 4; j++) { a[j] = (M[j] * gx + M[4 + j] * gy) + M[8 + j] * gz; v->vf[25][j] = a[j] + M[12 + j]; }
    for (int j = 0; j < 4; j++) v->vf[16][j] = o[-1].f[j];
    vld(v->vf[19], &m[top + 1]);
    vld(v->vf[20], g1);
    v->vf[27][0] = S; v->vf[27][1] = T; v->vf[27][2] = q;
    if (fl & NC_PRELIT) {                                         /* 6acba9e3 / c515657b: VF28 = the last vertex, Q = 1 / P(n).w */
        vld(v->vf[21], &g[1]);
        if (fl & NC_ITOF_UV) { v->vf[22][0] = itof12(g[2].f[0]); v->vf[22][1] = itof12(g[2].f[1]); }
        else { v->vf[22][0] = g[2].f[0]; v->vf[22][1] = g[2].f[1]; }
        v->vf[22][2] = 1.0f;
        v->vf[28][0] = X; v->vf[28][1] = Y; v->vf[28][2] = Z; v->vf[28][3] = F;
        v->q = rcpb(v->vf[25][3]);
        for (int j = 0; j < 4; j++) v->acc[j] = a[j];
    } else {                                                      /* VF26 = the last vertex, VF14 its colour, VF13 = vertex n's l */
        if (fl & NC_ITOF_N) lit_regs(v, itof12(g[1].f[0]), itof12(g[1].f[1]), itof12(g[1].f[2]), 1);
        else lit_regs(v, g[1].f[0], g[1].f[1], g[1].f[2], 1);
        for (int j = 0; j < 4; j++) v->vf[14][j] = o[-2].f[j];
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
    v->i = 255.0f;
    v->vi[1] = t16; v->vi[2] = 0; v->vi[3] = (t16 + 112) & 0xFFFF; v->vi[4] = (t16 + 113 + 3 * n) & 0xFFFF;
    v->vi[5] = (t16 + 5 + 3 * n) & 0xFFFF;
}
static void nc_tail_run(dc_vu1_t *v) {
    const float F = nct.fq ? vmin(vmax0(nct.fa + nct.fb * nct.q), 255.0f) : nct.F;      /* the fused batch leaves the clamp to here */
    nc_tail(v, nct.t16, nct.n, (int)nct.fl, nct.q, nct.X, nct.Y, nct.Z, F, nct.S, nct.T);
}

/* Screen-size cull (dc_sd.h SD_SMALL_PX): a prelit no-clip batch of a native mesh packet (dc_nnmesh.h: dc_sd_bound.t, its
 * sphere) that projects within SD_SMALL_PX GS pixels of its centre is not drawn.  VF1-4 = viewport * MVP, x = c0 / c3:
 * |x(P) - x(S)| = |(L0 - x(S) L3) . (P - S)| / c3(P) <= r |L0 - x(S) L3| / wmin, wmin = c3(S) - r |L3|_1 > 0 (every
 * vertex in front; the same for y).  The batch then leaves what the compact path leaves (header, tag and input in VU
 * memory, the tag at TOP+112 with the last vertex's GIF words), the registers by the same tail (nct), and the TA a
 * dropped packet (dc_vu1n_ta_drop: strip history and GS registers from the last two vertices); the two vertices by
 * the loop's operations (nc_small_calc).  DC_NC_SKIPCHK (tests/vu1/sd.mk sdviewchk): no cull; every compact or fused
 * batch's skip state is computed and compared with the kernel's (dc_nc_skipchk: batches, differing, words). */
extern void dc_vu1n_ta_drop(const uint32_t *tag, const uint32_t *r2, uint32_t n) __attribute__((weak));
static const dc_sd_bound_t nc_nobound;
AI const dc_nnmesh_pk_t *nc_bound(const float **grid) {     /* the batch's table entry (dc_vu1.c's dc_sd_bound if linked) */
    const dc_sd_bound_t *const bp = (const dc_sd_bound_t *)dc_weak_or((uintptr_t)&dc_sd_bound, (uintptr_t)&nc_nobound);
    *grid = bp->grid;
    return bp->t;
}
AI uint32_t nc_starts(void) {                                    /* the strip starts of the batch the handler has (0: one strip) */
    return ((const dc_sd_bound_t *)dc_weak_or((uintptr_t)&dc_sd_bound, (uintptr_t)&nc_nobound))->starts;
}
/* the batch's sphere outside the drawn area (dc_vu1.h dc_vu1n_sph_out; nk current): VF1-4 are the screen rows */
extern __typeof__(dc_vu1n_sph_out) dc_vu1n_sph_out __attribute__((weak));
AI void nc_sph(const float *grid) {
    if ((dc_vu1n_sph_key.gen ^ nk.gen) | (dc_vu1n_sph_key.kind ^ 1u) | (uint32_t)(dc_vu1n_sph_key.grid != grid)) {
        const float *const K = nk.K;
        const float L[3][4] = { { K[0], K[1], K[2], K[3] }, { K[4], K[5], K[6], K[7] }, { K[12], K[13], K[14], K[15] } };
        dc_vu1n_sph_set(L, grid);
        dc_vu1n_sph_key.gen = nk.gen; dc_vu1n_sph_key.kind = 1;
    }
}
AI int nc_out(const uint32_t *tag, const dc_nnmesh_pk_t *t, const float *grid) {
    if (!(SD_SMALL_PX > 0.0f)) return 0;
    nc_sph(grid);
    return dc_vu1n_sph_out(tag, t, 0.0f, 3.0e38f);
}
static __attribute__((noinline, unused)) int nc_small(const dc_nnmesh_pk_t *t, const float *grid, const uint32_t starts) {   /* nk current */
    float S[4];
    dc_nnmesh_sphere(S, t, grid);
    const float *const K = nk.K, r = S[3];
    const float c0 = ((K[0] * S[0] + K[1] * S[1]) + K[2] * S[2]) + K[3];
    const float c1 = ((K[4] * S[0] + K[5] * S[1]) + K[6] * S[2]) + K[7];
    const float c3 = ((K[12] * S[0] + K[13] * S[1]) + K[14] * S[2]) + K[15];
    const float wmin = c3 - r * (fabsf(K[12]) + fabsf(K[13]) + fabsf(K[14])) * 1.0001f - fabsf(c3) * 0x1p-16f;
    if (!(wmin > 0.0f)) return 0;                                 /* (r Inf: -Inf; NaN: no) */
    /* times c3 (> wmin > 0), no division: c3 (L0 - x(S) L3) = c3 L0 - c0 L3 */
    const float ax = K[0] * c3 - c0 * K[12], ay = K[1] * c3 - c0 * K[13], az = K[2] * c3 - c0 * K[14];
    const float bx = K[4] * c3 - c1 * K[12], by = K[5] * c3 - c1 * K[13], bz = K[6] * c3 - c1 * K[14];
    const float ex = (ax * ax + ay * ay) + az * az, ey = (bx * bx + by * by) + bz * bz, e = ex > ey ? ex : ey;
    const float lim = SD_SMALL_PX * wmin * c3;
    if (starts) {
        /* several strips: each one (radius rs about its own centre P0) within SD_SMALL_PX of P0's projection.
         * |L0 - x(P0) L3| <= |L0 - x(S) L3| + |x(P0) - x(S)| |L3| <= |L0 - x(S) L3| (1 + r |L3| / wmin) */
        const float rs = (float)t->rs * grid[3], g = wmin + r * (fabsf(K[12]) + fabsf(K[13]) + fabsf(K[14])), l2 = lim * wmin;
        return ((rs * rs) * e) * (g * g) * 1.0201f < l2 * l2;
    }
    return (r * r) * e * 1.0201f < lim * lim;
}
typedef struct { float q, X, Y, Z, F, S, T; uint32_t r2[16] __attribute__((aligned(8))); } nc_sk_t;
/* the last two vertices of a prelit batch whose input is at in (VU memory layout), as nc_batch's loop computes them */
static __attribute__((noinline)) void nc_small_calc(nc_sk_t *s, const dc_vq_t *in, const uint32_t n, const int fl) {
    const float fa = nk.fa, fb = nk.fb;
    for (uint32_t j = 0; j < 2; j++) {
        const dc_vq_t *const p = in + 3 * (n - 2 + j);
        const float x = p[0].f[0], y = p[0].f[1], z = p[0].f[2];
        const float *k = nk.K;
        const float c0 = l3t(&k, x, y, z), c1 = l3t(&k, x, y, z), c2 = l3t(&k, x, y, z), c3 = l3t(&k, x, y, z);
        const float q = rcpb(c3);
        const uint32_t fi = ftoi4f(fa + fb * q);
        const float X = c0 * q, Y = c1 * q, Z = c2 * q;
        float S, T;
        if (fl & NC_ITOF_UV) { S = itof12u(p[2].u[0]); T = itof12u(p[2].u[1]); }
        else { S = p[2].f[0]; T = p[2].f[1]; }
        S = S * q; T = T * q;
        uint32_t *const e = s->r2 + 8 * j;
        e[DC_IV_X] = vu_f2u(vu_ftoi(X, 16.0f)); e[DC_IV_Y] = vu_f2u(vu_ftoi(Y, 16.0f)); e[DC_IV_S] = vu_f2u(S);
        e[DC_IV_T] = vu_f2u(T); e[DC_IV_Q] = vu_f2u(q); e[DC_IV_Z] = vu_f2u(vu_ftoi(Z, 16.0f));
        e[DC_IV_C] = p[1].u[0] | p[1].u[1] << 8 | p[1].u[2] << 16 | p[1].u[3] << 24; e[DC_IV_F] = fi;
        s->q = q; s->X = X; s->Y = Y; s->Z = Z; s->S = S; s->T = T;
    }
    s->F = vmin(vmax0(fa + fb * s->q), 255.0f);
}
/* the input as the UNPACKs write it (dc_sd.c sd_gather_f, shape P: V3-32 position, V4-8 USN colour, uv V2-16 signed
 * (itof) or V2-32), from vertex `from`: a batch not drawn needs its last two only.  The others are read by nothing but a later
 * shorter batch's tail (vertex n, n + 1 past its input: VF20-22 25, ACC, Q, stale values in the game too, which every
 * program sets before it reads them) */
static __attribute__((noinline)) void nc_small_gather(dc_vq_t *d, const dc_sd_batch_t *b, const int fl, const uint32_t from) {
    typedef int16_t __attribute__((may_alias)) s16a;
    const uint32_t n = b->n, *const ps = b->pos, *const us = b->uv;
    const uint8_t *const cu = (const uint8_t *)b->col;
    const s16a *const uh = (const s16a *)b->uv;
    d += 3 * from;
    for (uint32_t i = from; i < n; i++, d += 3) {
        d[0].u[0] = ps[3 * i]; d[0].u[1] = ps[3 * i + 1]; d[0].u[2] = ps[3 * i + 2]; d[0].u[3] = 0;
        d[1].u[0] = cu[4 * i]; d[1].u[1] = cu[4 * i + 1]; d[1].u[2] = cu[4 * i + 2]; d[1].u[3] = cu[4 * i + 3];
        if (fl & NC_ITOF_UV) { d[2].u[0] = (uint32_t)(int32_t)uh[2 * i]; d[2].u[1] = (uint32_t)(int32_t)uh[2 * i + 1]; }
        else { d[2].u[0] = us[2 * i]; d[2].u[1] = us[2 * i + 1]; }
        d[2].u[2] = 0; d[2].u[3] = 0;
    }
}
/* the batch not drawn (the caller: TA path on, compact tag, no cached constant under the packet, its last two vertices
 * in VU memory) */
static __attribute__((noinline, unused)) void nc_small_skip(dc_vu1_t *v, const uint32_t t16, const uint32_t n, const int fl, const int lazy) {
    dc_vq_t *const m = v->mem;
    const uint32_t top = t16 & 0x3FF;
    nc_sk_t s;
    cpq(&m[top + 112], &m[top + 1]);
    nc_small_calc(&s, &m[top + 2], n, fl);
    dc_vu1_iv_gif(&m[top + 110 + 3 * n], s.r2 + 8, nk.w27);
    dc_vu1n_ta_drop(m[top + 112].u, s.r2, n);
    if (lazy) {
        nct.t16 = t16; nct.n = n; nct.fl = (uint32_t)fl; nct.q = s.q; nct.X = s.X; nct.Y = s.Y; nct.Z = s.Z; nct.F = s.F;
        nct.S = s.S; nct.T = s.T; nct.fq = 0;
        dc_vu1_tail = nc_tail_run;
    } else {
        dc_vu1_tail = 0;
        nc_tail(v, t16, n, fl, s.q, s.X, s.Y, s.Z, s.F, s.S, s.T);
    }
}
#if defined(DC_VU_SH4) && !defined(DC_NC_SKIPCHK)
/* dc_vu1n_sd_ncf's batch (its checks passed: entry, size, strip tag NLOOP n, no cached constant under the packet) */
static __attribute__((noinline)) int ncf_small(dc_vu1_t *v, const dc_sd_batch_t *sb, const dc_nnmesh_pk_t *bt, const float *grid) {
    const int fl = NC_PRELIT | NC_ITOF_UV;
    nk_get(v, fl);
    if (!((dc_vu1n_ta_drop != NULL) & (dc_vu1n_ta_iv_on != NULL)) || !dc_vu1n_ta_iv_on()) return 0;
    if (nc_out(sb->tag, bt, grid)) { DC_STAT(dc_sd_stats.b_out++; dc_sd_stats.b_out_verts += sb->n); }
    else if (nc_small(bt, grid, nc_starts())) { DC_STAT(dc_sd_stats.b_small++); }
    else return 0;
    const uint32_t t16 = v->tops & 0xFFFF, top = t16 & 0x3FF, n = sb->n;
    const uint32_t *const h = sb->hdr, *const t = sb->tag;
    uint32_t *const d = v->mem[top].u;
    d[0] = h[0]; d[1] = h[1]; d[2] = h[2]; d[3] = h[3]; d[4] = t[0]; d[5] = t[1]; d[6] = t[2]; d[7] = t[3];
    nc_small_gather(&v->mem[top + 2], sb, fl, n - 2);
    nc_small_skip(v, t16, n, fl, 1);
    v->tpc = 93;
    return 1;
}
#endif
#ifdef DC_NC_SKIPCHK
uint32_t dc_nc_skipchk[4];                                        /* batches compared, differing, words differing, - */
static nc_sk_t nck;
static dc_vq_t nck_in[3 * NC_MAX + 2] __attribute__((aligned(32)));
static void nck_word(uint32_t a, uint32_t b, uint32_t *bad) { if (a != b) { (*bad)++; dc_nc_skipchk[2]++; } }
/* before the kernel: the skip's input and state (sb: gathered from the streams, else VU memory) */
static void nck_pre(const dc_vu1_t *v, const dc_sd_batch_t *sb, const uint32_t top, const uint32_t n, const int fl) {
    if (sb) nc_small_gather(nck_in, sb, fl, 0);
    else memcpy(nck_in, &v->mem[top + 2], sizeof(dc_vq_t) * 3 * n);
    nc_small_calc(&nck, nck_in, n, fl);
}
/* after it: q X Y Z S T (F from q), the input in VU memory, the last vertex's GIF words, the records (iv: compact) */
static void nck_post(const dc_vu1_t *v, const uint32_t top, const uint32_t n, const float *r6, const uint32_t *iv) {
    uint32_t bad = 0;
    const uint32_t *const a = (const uint32_t *)r6, *const b = (const uint32_t *)&nck.q;
    nck_word(a[0], b[0], &bad);                                   /* q */
    for (int j = 1; j < 4; j++) nck_word(a[j], b[j], &bad);       /* X Y Z */
    nck_word(a[4], vu_f2u(nck.S), &bad); nck_word(a[5], vu_f2u(nck.T), &bad);
    const uint32_t *const mi = (const uint32_t *)&v->mem[top + 2], *const ni = (const uint32_t *)nck_in;
    for (uint32_t i = 0; i < 12 * n; i++) nck_word(mi[i], ni[i], &bad);
    dc_vq_t g[3];
    dc_vu1_iv_gif(g, nck.r2 + 8, nk.w27);
    const uint32_t *const mg = (const uint32_t *)&v->mem[top + 110 + 3 * n], *const gg = (const uint32_t *)g;
    for (int i = 0; i < 12; i++) nck_word(mg[i], gg[i], &bad);
    if (iv) for (int i = 0; i < 16; i++) nck_word(iv[8 * (n - 2) + i], nck.r2[i], &bad);
    dc_nc_skipchk[0]++; dc_nc_skipchk[1] += bad != 0;
}
#endif
#if defined(DC_VU_SH4)
/* dc_sd_sh4.c (tests/vu1/sd_sh4.s SD_NC): the prelit no-clip loop on the batch's VIF streams (sb: dc_sd.c shape P,
 * V4-8 USN colour; PI: V2-16 signed uv + ITOF12, P: V2-32), writing the input to VU memory as the UNPACKs do and the
 * packet, the C loop's operations in its order; r = the last vertex's Q X Y Z F S T */
typedef struct {
    const float *K; const uint32_t *pos, *uv; dc_vq_t *out; uint32_t n; const uint32_t *col; dc_vq_t *in; const float *c;
    float r[8];
} dc_sd_nc_t;
/* dc_sd_nc_*: KP, c and in must be 8-byte aligned (FMOV pairs); pos / uv / col / out may be 4-byte aligned */
void dc_sd_nc_PI(dc_sd_nc_t *a); void dc_sd_nc_P(dc_sd_nc_t *a); void dc_sd_nc_PIv(dc_sd_nc_t *a); void dc_sd_nc_Pv(dc_sd_nc_t *a);
#endif
/* sb (SH-4, prelit only): the batch from its VIF streams (dc_vu1n_sd_nc), else VU memory at TOP; ivb (prelit, USN
 * colour: dc_vu1n_sd_nc): the compact packet there when the direct TA path can take it (-2: taken, the GIF packet
 * not written: TOP+112 holds the tag and the last vertex only) */
AI int nc_batch(dc_vu1_t *v, const uint32_t pc, const uint32_t cont, const int fl, const dc_sd_batch_t *const sb,
                uint32_t *const ivb, const int k3c) {
    const uint32_t be = (pc != 47) & (pc != cont);          /* per batch: one branch for the entry and size checks */
    dc_vq_t *const m = v->mem;
    const uint32_t t16 = v->tops & 0xFFFF, top = t16 & 0x3FF;
    const uint32_t n = sb ? sb->n : m[top].u[0] & 0xFFFF;
    if (be | (n - 1 >= NC_MAX) | (top + 113 + 3 * n > 1024)) return (int)(be ^ 1u);
    if (sb) {                                                     /* V4-32 n 2 */
        const uint32_t *const h = sb->hdr, *const t = sb->tag;
        uint32_t *const d = m[top].u;
        d[0] = h[0]; d[1] = h[1]; d[2] = h[2]; d[3] = h[3]; d[4] = t[0]; d[5] = t[1]; d[6] = t[2]; d[7] = t[3];
    }
    nk_get(v, fl);
    const float *const K = nk.K;
    const float fa = nk.fa, fb = nk.fb, capc = nk.capc, capa = nk.capa;
    const uint32_t w27 = nk.w27, a3 = nk.a3;
    const int k3 = (fl & NC_PRELIT) ? 0 : k3c;           /* == nk.k3 (the callers' nk_get): no branch per vertex */
    const dc_vq_t *in = &m[top + 2];
    dc_vq_t *o = &m[top + 113];
    cpq(&m[top + 112], &m[top + 1]);                              /* GIF tag */
    const uint32_t *const tg = m[top + 112].u;                    /* compact: a strip tag with NLOOP n, no cached constant */
    const uint32_t ivc = (ivb != NULL) & (n >= 3) & ((tg[0] & 0x7FFF) == n) & (((tg[1] >> 15) & 7) != 5)
                         & !kc_hit(top + 112, top + 112 + 3 * n) & (dc_vu1n_ta_iv != NULL) & (dc_vu1n_ta_iv_on != NULL)
                         & (dc_vu1n_xgkick != NULL);    /* ORed: one branch before the query */
    uint32_t *const iv = ivc && dc_vu1n_ta_iv_on() ? ivb : NULL;
#ifndef DC_NC_SKIPCHK
    if (iv && (fl & NC_PRELIT)) {                                 /* outside the drawn area by its sphere, or the screen-size cull (above) */
        const float *grid;
        const dc_nnmesh_pk_t *const bt = nc_bound(&grid);
        int o = 0;
        if (bt && dc_vu1n_ta_drop) {
            if (dc_vu1n_sph_out && nc_out(tg, bt, grid)) { o = 1; DC_STAT(dc_sd_stats.b_out++; dc_sd_stats.b_out_verts += n); }
            else if (nc_small(bt, grid, nc_starts())) { o = 1; DC_STAT(dc_sd_stats.b_small++); }
        }
        if (o) {
            if (sb) nc_small_gather(&m[top + 2], sb, fl, n - 2);
            nc_small_skip(v, t16, n, fl, sb != NULL);
            v->tpc = cont;
            return -1;
        }
    }
#else
    if (iv && (fl & NC_PRELIT)) nck_pre(v, sb, top, n, fl);
#endif
    float q = 0.0f, X = 0.0f, Y = 0.0f, Z = 0.0f, F = 0.0f, S = 0.0f, T = 0.0f;
#if defined(DC_VU_SH4)
    if (sb) {
        dc_sd_nc_t a __attribute__((aligned(8))) = { nk.KP, sb->pos, sb->uv, iv ? (dc_vq_t *)iv : o, n, sb->col, &m[top + 2], nk.C, { 0 } };
        if (iv) { if (fl & NC_ITOF_UV) dc_sd_nc_PIv(&a); else dc_sd_nc_Pv(&a); }
        else if (fl & NC_ITOF_UV) dc_sd_nc_PI(&a); else dc_sd_nc_P(&a);
        q = a.r[0]; X = a.r[1]; Y = a.r[2]; Z = a.r[3]; F = a.r[4]; S = a.r[5]; T = a.r[6];
        in += 3 * n; o += 3 * n;
    } else
#endif
    {
    for (uint32_t i = 0; i < n; i++, in += 3, o += 3) {   /* branch-free (vmax0b, rcpb, ftoi0c, ftoi4f) */
        const float x = in[0].f[0], y = in[0].f[1], z = in[0].f[2];
        const float *k = K;
        const float c0 = l3t(&k, x, y, z), c1 = l3t(&k, x, y, z), c2 = l3t(&k, x, y, z), c3 = l3t(&k, x, y, z);
        q = rcpb(c3);
        if (fl & NC_PRELIT) { if (!iv) cpq(&o[1], &in[1]); }
        else if (fl & NC_ITOF_N) lit(K, k3, a3, capc, capa, itof12u(in[1].u[0]), itof12u(in[1].u[1]), itof12u(in[1].u[2]), &o[1]);
        else lit(K, k3, a3, capc, capa, in[1].f[0], in[1].f[1], in[1].f[2], &o[1]);
        const uint32_t fi = ftoi4f(fa + fb * q);                 /* FTOI4(F), F = min(max(fa + fb Q, 0), 255) */
        X = c0 * q; Y = c1 * q; Z = c2 * q;
        if (fl & NC_ITOF_UV) { S = itof12u(in[2].u[0]); T = itof12u(in[2].u[1]); }
        else { S = in[2].f[0]; T = in[2].f[1]; }
        S = S * q; T = T * q;
        if (iv) {                                                 /* prelit, USN: the colour words are bytes */
            uint32_t *const e = iv + 8 * i;
            e[DC_IV_X] = vu_f2u(vu_ftoi(X, 16.0f)); e[DC_IV_Y] = vu_f2u(vu_ftoi(Y, 16.0f)); e[DC_IV_S] = vu_f2u(S);
            e[DC_IV_T] = vu_f2u(T); e[DC_IV_Q] = vu_f2u(q); e[DC_IV_Z] = vu_f2u(vu_ftoi(Z, 16.0f));
            e[DC_IV_C] = in[1].u[0] | in[1].u[1] << 8 | in[1].u[2] << 16 | in[1].u[3] << 24; e[DC_IV_F] = fi;
            continue;
        }
        o[0].f[0] = S; o[0].f[1] = T; o[0].f[2] = q; o[0].u[3] = w27;
        o[2].f[0] = vu_ftoi(X, 16.0f); o[2].f[1] = vu_ftoi(Y, 16.0f); o[2].f[2] = vu_ftoi(Z, 16.0f); o[2].u[3] = fi;
    }
    F = vmin(vmax0(fa + fb * q), 255.0f);                         /* the last vertex's (end registers) */
    }
    for (uint32_t st = (fl & NC_PRELIT) ? nc_starts() : 0; st; st &= st - 1) {   /* a strip starts at vertex i: ADC on i, i + 1 */
        const uint32_t i = (uint32_t)__builtin_ctz(st);
        if (iv) { iv[8 * i + DC_IV_F] |= 0x8000; iv[8 * i + 8 + DC_IV_F] |= 0x8000; }
        else { m[top + 115 + 3 * i].u[3] |= 0x8000; m[top + 118 + 3 * i].u[3] |= 0x8000; }
    }
    /* the kick (XGKICK at TOP+112: the tag's NLOOP decides its size); compact: the last vertex's GIF words (gs_pvr's
     * GS registers, the tail's VF16), the TA, else the whole GIF packet and XGKICK as kick after a refused attempt */
    int out = 0;
    if (iv) {
        dc_vu1_iv_gif(&m[top + 110 + 3 * n], iv + 8 * (n - 1), w27);
        if (dc_vu1n_ta_iv(v, top + 112, iv, n)) out = 1;
        else {
            for (uint32_t i = 0; i + 1 < n; i++) dc_vu1_iv_gif(&m[top + 113 + 3 * i], iv + 8 * i, w27);
            dc_vu1n_xgkick(v, top + 112);
        }
    } else if (dc_vu1n_kick && (m[top + 112].u[0] & 0x7FFF) == n) dc_vu1n_kick(v, top + 112, n);
    else dc_vu1_xgkick(v, top + 112);
#ifdef DC_NC_SKIPCHK
    if (iv && (fl & NC_PRELIT)) { const float r6[6] = { q, X, Y, Z, S, T }; nck_post(v, top, n, r6, iv); }
#endif
    dc_vu1_kgen += (uint32_t)kc_hit(top + 112, top + 112 + 3 * n);
    /* registers: lazily (nc_tail_run), nothing here reads them; TPC now (the next MSCNT's entry) */
    if (sb) {
        nct.t16 = t16; nct.n = n; nct.fl = (uint32_t)fl; nct.q = q; nct.X = X; nct.Y = Y; nct.Z = Z; nct.F = F; nct.S = S; nct.T = T;
        nct.fq = 0;
        dc_vu1_tail = nc_tail_run;
    } else {                      /* through dc_vu1_run / a gathered input: the codes after it are taken one by one */
        dc_vu1_tail = 0;          /* (a pending record of an earlier batch: this tail writes the same registers) */
        nc_tail(v, t16, n, fl, q, X, Y, Z, F, S, T);
    }
    v->tpc = cont;
    return out ? -2 : -1;
}

/* MSCAL 0 of the four no-clip programs (one init chunk: build-vu1/gen, L0 to the E-bit), every operation in its order:
 * VF1-4 = (V * MVP) columns, V = VF20-23 from mem[730] / mem[731] (scale on the diagonal, translation), VF9-12 scaled,
 * the PRMODE packet at 504 kicked; TPC = 47.  dc_vu1_native.c init_k's counterpart */
static __attribute__((noinline)) int nc_init(dc_vu1_t *v) {
    dc_vq_t *const m = v->mem;
    uint32_t *const vi = v->vi;
    float (*const f)[4] = v->vf;
    const uint32_t z = vi[0];
#define IA(k) ((z + (k)) & 0xFFFF)
#define LQ(r, a) vld(f[r], &m[(a) & 0x3FF])
    vi[2] = IA(496); vi[3] = IA(508); vi[4] = IA(1016); vi[5] = IA(730); vi[8] = IA(218);
    LQ(16, vi[2]); LQ(17, vi[2] + 1); LQ(18, vi[2] + 3);
    LQ(1, vi[3]); LQ(2, vi[3] + 1); LQ(3, vi[3] + 2); LQ(4, vi[3] + 3);
    LQ(9, vi[4] + 4); LQ(10, vi[4] + 5); LQ(11, vi[4] + 6); LQ(12, vi[4] + 7);
    {
        float *c = f[9]; const float a0 = f[16][0], a1 = f[16][1], a2 = f[16][2], a3 = f[16][3], *const w = f[17];
        for (int i = 0; i < 3; i++, c += 4) { c[0] = c[0] * a0; c[1] = c[1] * a1; c[2] = c[2] * a2; c[3] = c[3] * a3; }
        c[0] = c[0] * w[0]; c[1] = c[1] * w[1]; c[2] = c[2] * w[2]; c[3] = c[3] * w[3];
    }
    LQ(5, vi[4]); LQ(6, vi[4] + 1); LQ(7, vi[4] + 2); LQ(8, vi[4] + 3);
    LQ(26, vi[5]); LQ(27, vi[5] + 1);
    vi[1] = IA(504);
    dc_vu1_xgkick(v, vi[1] & 0x3FF);
    const float sx = 0.0f + f[26][0], sy = 0.0f + f[26][1], sz = f[26][2], tx = f[27][0], ty = f[27][1], tz = f[27][2], o = 0.0f;
    f[20][0] = sx; f[20][1] = o; f[20][2] = o; f[20][3] = o; f[21][0] = o; f[21][1] = sy; f[21][2] = o; f[21][3] = o;
    f[22][0] = o; f[22][1] = o; f[22][2] = sz; f[22][3] = o; f[23][0] = tx; f[23][1] = ty; f[23][2] = tz; f[23][3] = 1.0f;
    float *c = f[1];
    for (int i = 0; ; i++, c += 4) {
        const float b0 = c[0], b1 = c[1], b2 = c[2], b3 = c[3], z0 = o * b0, z1 = o * b1, z2 = o * b2;
        const float x = (sx * b0 + z1) + z2, y = (z0 + sy * b1) + z2, zz = (z0 + z1) + sz * b2, w = (z0 + z1) + z2;
        c[0] = x + tx * b3; c[1] = y + ty * b3; c[2] = zz + tz * b3; c[3] = w + b3;
        if (i == 3) { v->acc[0] = x; v->acc[1] = y; v->acc[2] = zz; v->acc[3] = w; break; }
    }
    LQ(15, vi[8]); LQ(24, vi[8] + 1);
#undef IA
#undef LQ
    v->tpc = 47;
    dc_vu1_kgen++;
    return -1;
}
int dc_vu1n_6acba9e3(dc_vu1_t *v, uint32_t pc) { return pc ? nc_batch(v, pc, 93, NC_PRELIT | NC_ITOF_UV, NULL, NULL, 0) : nc_init(v); }
int dc_vu1n_c515657b(dc_vu1_t *v, uint32_t pc) { return pc ? nc_batch(v, pc, 93, NC_PRELIT, NULL, NULL, 0) : nc_init(v); }
/* lit kernels: nk.k3 a constant of the loop (one copy per value) */
int dc_vu1n_db955cfa(dc_vu1_t *v, uint32_t pc) {
    if (!pc) return nc_init(v);
    nk_get(v, 0);
    return nk.k3 ? nc_batch(v, pc, 96, 0, NULL, NULL, 1) : nc_batch(v, pc, 96, 0, NULL, NULL, 0);
}
int dc_vu1n_fa46111f(dc_vu1_t *v, uint32_t pc) {
    if (!pc) return nc_init(v);
    nk_get(v, NC_ITOF_UV | NC_ITOF_N);
    return nk.k3 ? nc_batch(v, pc, 98, NC_ITOF_UV | NC_ITOF_N, NULL, NULL, 1) : nc_batch(v, pc, 98, NC_ITOF_UV | NC_ITOF_N, NULL, NULL, 0);
}
/* dc_vu1.h: dc_sd.c's 6acba9e3 (itof 1) / c515657b (0) batch (the caller checked the formats: V4-8 USN colour, V2-16
 * signed / V2-32 uv, header n = the UNPACK count); vif 1 (SH-4): from its VIF streams in one pass, else VU memory */
static uint32_t nc_iv[8 * NC_MAX] __attribute__((aligned(32)));
#if defined(DC_VU_SH4)
/* Fused batch (SH-4; docs/VU1.md "Fused no-clip kernel"): the batch joins the open TA strip batch with its entries
 * written by the vertex loop itself (dc_sd_sh4.c dc_sd_ncf_*: nc_batch's VU operations, then the TA conversion of
 * vu1n_ta_iv_s, per vertex; the scan in registers): no compact record, no second pass.  dc_sd.c's sd_6acba9e3 calls it first.  Only nc_batch's compact case
 * (strip tag with NLOOP n >= 3, no cached constant under the packet) under dc_vu1n_fuse_begin's (gs_pvr_vu_fuse's)
 * conditions; 0 = not taken: nc_batch runs the batch whole (what was written here it writes again: the input, and the
 * uncommitted entries are dropped).  Taken: VU memory, TPC, the lazy tail and the counters as nc_batch's compact path. */
typedef struct {
    const float *KP; const uint32_t *pos, *uv; uint32_t *d; uint32_t n; const uint32_t *col; dc_vq_t *in; float maxf;
    float i12, fmin, fa, fb, zmin, ub, ua, vb, va, ofx, kx, ofy, ky, f16;
    uint32_t c4080, cmd, m80, mff, cm, co, fogmask, zlo, zhi;
    float q, X, Y, Z, S, T;
    uint32_t amin, npos; float qlo, qhi;                           /* npos qlo qhi: not written (k's instead) */
    uint32_t *g; uint32_t w27; dc_vu1_ta_t *k; uint32_t *kalt;    /* NCFEND's: the last vertex's GIF words, k's scan */
} dc_sd_ncf_t;
typedef char ncf_check[(offsetof(dc_sd_ncf_t, maxf) == 28 && offsetof(dc_sd_ncf_t, f16) == 84 && offsetof(dc_sd_ncf_t, c4080) == 88
                        && offsetof(dc_sd_ncf_t, zlo) == 116 && offsetof(dc_sd_ncf_t, q) == 124 && offsetof(dc_sd_ncf_t, amin) == 148
                        && offsetof(dc_sd_ncf_t, qhi) == 160 && offsetof(dc_sd_ncf_t, kalt) == 176 && offsetof(dc_vu1_ta_t, kx) == 8
                        && offsetof(dc_vu1_ta_t, qlo) == 80 && offsetof(dc_vu1_ta_t, zhi) == 92 && offsetof(dc_vu1_ta_t, npos) == 96
                        && offsetof(dc_vu1_ta_t, amin) == 120) ? 1 : -1];
/* dc_sd_ncf_PI: a, KP and in must be 8-byte aligned (FMOV pairs); pos / uv / col may be 4-byte aligned.  Both write
 * the last vertex's GIF words at a->g and the packet's scan into a->k (a->kalt for the extremes when npos = 0) */
void dc_sd_ncf_PI(dc_sd_ncf_t *a);
void dc_sd_ncf_PI0(dc_sd_ncf_t *a);   /* fogmask 0: no F word per vertex but the last */
void dc_sd_ncr_PI(dc_sd_ncf_t *a); void dc_sd_ncr_PI0(dc_sd_ncf_t *a);   /* the same without a->in and a->g (dc_vu1n_nc_run) */
extern __typeof__(dc_vu1n_fuse_begin) dc_vu1n_fuse_begin __attribute__((weak));
extern __typeof__(dc_vu1n_fuse_finish) dc_vu1n_fuse_finish __attribute__((weak));
extern __typeof__(dc_vu1n_fuse_begin_slow) dc_vu1n_fuse_begin_slow __attribute__((weak));
/* dc_sd.c (its only caller, sd_6acba9e3, tail-calls this): a declined batch is dc_sd_ncf_decline's (sd_nc's) answer;
 * tests' dc_sd_iv_hook on a taken one, as sd_6acba9e3 did (DC_SD_TEST builds only: the game has no such symbol, and a
 * weak object that is not linked is never read -- address 0 faults with the MMU on) */
extern int dc_sd_ncf_decline(dc_vu1_t *v, const dc_sd_batch_t *b) __attribute__((weak));
#ifdef DC_SD_TEST
extern void (*dc_sd_iv_hook)(uint32_t lo, uint32_t hi) __attribute__((weak));
#endif
#define NCF_DECLINE() return dc_sd_ncf_decline(v, sb)
extern dc_vu1_ta_t *const dc_vu1n_fuse_kp __attribute__((weak));
extern uint32_t dc_vu1n_fb_gen __attribute__((weak));
extern __typeof__(dc_vu1n_fzc) dc_vu1n_fzc __attribute__((weak));
extern __typeof__(dc_vu1n_fb_k) dc_vu1n_fb_k __attribute__((weak));
extern uint32_t dc_vu1n_fb_fgen __attribute__((weak)), dc_vu1n_fb_fok __attribute__((weak));
extern uint32_t gs_pvr_vu_fgen __attribute__((weak));
static const uint32_t ncf_fgen0;                   /* gs_pvr_vu_fgen when no TA backend is linked: 0, never cached */
extern volatile uint32_t dc_vu1_ta_sopen __attribute__((weak));
extern __typeof__(gs_pvr_vu_fuse_done) gs_pvr_vu_fuse_done __attribute__((weak));
extern __typeof__(dc_vu1n_bfp) dc_vu1n_bfp __attribute__((weak));
extern __typeof__(dc_vu1n_bf_flush) dc_vu1n_bf_flush __attribute__((weak));
extern uint32_t dc_vu1n_fb_last[12] __attribute__((weak));
extern const uint32_t *dc_vu1n_fb_g __attribute__((weak));
extern uint32_t dc_vu1n_fb_n __attribute__((weak));
/* the frame is kept: its constants are rewritten only when nk (dc_vu1_kgen) or the open batch (dc_vu1n_fb_gen) changed */
static dc_sd_ncf_t ncf __attribute__((aligned(32)));
static uint32_t ncf_ng = ~0u, ncf_fg = ~0u;
static void (*ncf_fn)(dc_sd_ncf_t *) = dc_sd_ncf_PI, (*ncf_rfn)(dc_sd_ncf_t *) = dc_sd_ncr_PI;   /* by the frame's fogmask (ncf_consts) */
static uint32_t ncf_kq[4];                                        /* the kernel's depth range when npos = 0 (not kept) */
static __attribute__((noinline)) void ncf_consts(const dc_vu1_ta_t *k) {
    dc_sd_ncf_t *const a = &ncf;
    a->KP = nk.KP;
    a->maxf = vu_u2f(VU_MAXF_BITS); a->i12 = 0.000244140625f; a->fmin = FMIN_N; a->fa = nk.fa; a->fb = nk.fb;
    a->zmin = 1e-8f; a->ub = k->ub; a->ua = k->ua; a->vb = k->vb; a->va = k->va;
    a->ofx = k->ofx; a->kx = k->kx; a->ofy = k->ofy; a->ky = k->ky; a->f16 = 16.0f;
    a->c4080 = 4080; a->cmd = 0xE0000000u; a->m80 = 0x80808080u; a->mff = 0x00FF00FFu;
    if (k->alut == k->c8) { a->cm = ~0u; a->co = k->rgbor; }     /* as vu1n_ta_iv_s */
    else { a->cm = 0x00FFFFFFu; a->co = k->rgbor | (uint32_t)k->alut[0] << 24; }
    a->fogmask = k->fogmask;
    a->w27 = nk.w27; a->k = (dc_vu1_ta_t *)k; a->kalt = ncf_kq;
    ncf_fn = k->fogmask ? dc_sd_ncf_PI : dc_sd_ncf_PI0; ncf_rfn = k->fogmask ? dc_sd_ncr_PI : dc_sd_ncr_PI0;
    ncf_ng = nk.gen; ncf_fg = dc_vu1n_fb_gen;
}
/* nk or the frame's constants out of date (one test per batch on the common path) */
static __attribute__((noinline)) void ncf_refresh(const dc_vu1_t *v, const dc_vu1_ta_t *k, const int fl) {
    nk_get(v, fl);
    if ((ncf_ng != nk.gen) | (ncf_fg != dc_vu1n_fb_gen)) ncf_consts(k);
}
int dc_vu1n_sd_ncf(dc_vu1_t *v, const dc_sd_batch_t *sb) {
    const int fl = NC_PRELIT | NC_ITOF_UV;
    const uint32_t pc = sb->pc, n = sb->n, t16 = v->tops & 0xFFFF, top = t16 & 0x3FF;
    const uint32_t *const tg = sb->tag;
    /* one branch for the entry, size, tag and cached-constant checks (flycast: a block per branch, its first 3
     * memory operations 5 cycles each) */
    uint32_t bad = ((pc != 47) & (pc != 93)) | (n - 3 >= NC_MAX - 2) | (top + 113 + 3 * n > 1024) | ((tg[0] & 0x7FFF) != n)
                 | (((tg[1] >> 15) & 7) == 5) | !dc_vu1n_fuse_begin | !&dc_vu1n_fuse_kp | !&dc_vu1n_fb_gen;
    __asm__("" : "+r"(bad));
    bad |= (uint32_t)kc_hit(top + 112, top + 112 + 3 * n);
    __asm__("" : "+r"(bad));
#ifndef DC_NC_SKIPCHK
    {   /* outside the drawn area, or the screen-size cull (above): a batch with a sphere passing the checks */
        const float *grid;
        const dc_nnmesh_pk_t *const bt = nc_bound(&grid);
        if (bt && !bad && ncf_small(v, sb, bt, grid)) return -1;
    }
#endif
    /* the same branch covers nk and the frame's constants (k's conversion constants are a function of dc_vu1n_fb_gen,
     * joined or not: every open of a batch counts it) and dc_vu1n_fuse_begin's usual answer (dc_vu1.h dc_vu1n_fzc_miss;
     * the native.c objects are in every link with this file; gs_pvr_vu_fgen is read through dc_weak_or) */
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    const uint32_t st = (nk.gen ^ dc_vu1_kgen) | (nk.key ^ (uint32_t)fl) | (ncf_ng ^ nk.gen) | (ncf_fg ^ dc_vu1n_fb_gen);
    uint32_t q = (uint32_t)(dc_vu1_ta_on == 0) | (uint32_t)(dc_vu1_ta_sopen == 0) | (uint32_t)(k->fan != 0)
               | (uint32_t)!dc_vu1_fp_same() | (dc_vu1n_fb_fgen ^ dc_vu1n_fb_gen) | (dc_vu1n_fb_fok ^ 1u);
    __asm__("" : "+r"(q));
    q |= dc_vu1n_fzc_miss(tg, k, n, *(const uint32_t *)dc_weak_or((uintptr_t)&gs_pvr_vu_fgen, (uintptr_t)&ncf_fgen0));
    uint32_t *d = k->d;
    if (__builtin_expect(bad | st | q, 0)) {
        if (bad) NCF_DECLINE();
        if (st) ncf_refresh(v, dc_vu1n_fuse_kp, fl);
        d = dc_vu1n_fuse_begin_slow(tg);                 /* (the quick test just failed: not asked again) */
        if (!d) NCF_DECLINE();
    }
    dc_vq_t *const m = v->mem;
    {   /* V4-32 n 2: header, tag; the tag at TOP+112 too (the kernel writes [TOP+2, TOP+2+3n) only, fuse_finish reads it) */
        const uint32_t *const h = sb->hdr;
        uint32_t *const o = m[top].u, *const g = m[top + 112].u;
        const uint32_t t0 = tg[0], t1 = tg[1], t2 = tg[2], t3 = tg[3];
        o[0] = h[0]; o[1] = h[1]; o[2] = h[2]; o[3] = h[3]; o[4] = t0; o[5] = t1; o[6] = t2; o[7] = t3;
        g[0] = t0; g[1] = t1; g[2] = t2; g[3] = t3;
    }
    uint32_t ss = nc_starts(), nx = 0;
#ifdef DC_NC_SKIPCHK
    nck_pre(v, sb, top, n, fl);
#endif
    dc_sd_ncf_t *const ap = &ncf;
    ap->pos = sb->pos; ap->uv = sb->uv; ap->d = d; ap->n = n; ap->col = sb->col; ap->in = &m[top + 2];
    ap->g = m[top + 110 + 3 * n].u;
#define a (*ap)
    /* the kernel also writes the last vertex's GIF words (S T Q w27 | RGBA | FTOI4 X Y Z, F) at TOP+110+3n, before the
     * join is decided (with the tag above: one call; not joined, nc_batch writes them again with the batch), and the
     * scan into k: npos, amin, the depth range (k's kept when npos = 0) */
    ncf_fn(&a);
    for (; ss; ss &= ss - 1, nx += 2) d[8 * (uint32_t)__builtin_ctz(ss) - 8] = 0xF0000000u;   /* a strip starts at vertex i: EOL on i - 1 */
    k->ndraw = n - 2 - nx;
    typedef uint32_t __attribute__((may_alias)) u32a;
    if (__builtin_expect(!dc_vu1n_fuse_end(k, d, m[top + 112].u, n), 0)) NCF_DECLINE();   /* (d from fuse_begin: native.c and gs_pvr are linked) */
    k->ntri -= nx;
    nct.t16 = t16; nct.n = n; nct.fl = (uint32_t)fl;
    {
        const u32a *const r = (const u32a *)&a.q;                  /* q X Y Z S T */
        *(u32a *)&nct.q = r[0]; *(u32a *)&nct.X = r[1]; *(u32a *)&nct.Y = r[2]; *(u32a *)&nct.Z = r[3];
        *(u32a *)&nct.S = r[4]; *(u32a *)&nct.T = r[5];
        *(u32a *)&nct.fa = *(const u32a *)&nk.fa; *(u32a *)&nct.fb = *(const u32a *)&nk.fb;
    }
    nct.fq = 1;
    dc_vu1_tail = nc_tail_run;
    v->tpc = 93;
#ifdef DC_NC_SKIPCHK
    nck_post(v, top, n, &a.q, NULL);
#endif
    DC_STAT(dc_sd_stats.v_taken++); DC_STAT(dc_sd_stats.v_verts += n); DC_STAT(dc_sd_stats.iv++); DC_STAT(dc_sd_stats.iv_verts += n);   /* as sd_nc's compact */
#ifdef DC_SD_TEST
    if (&dc_sd_iv_hook && dc_sd_iv_hook) dc_sd_iv_hook(top + 113, top + 110 + 3 * n);   /* tests' hook */
#endif
    return -1;
#undef a
#undef NCF_DECLINE
}
#ifndef DC_NC_SKIPCHK
/* dc_vu1.h: a run of batches of one native mesh packet that join the open TA strip batch (or open one), as dc_vu1n_sd_ncf batch by batch: what
 * holds for all of them (constants, tag, room, TOP's range) is asked once, what only the last batch leaves behind (VU
 * memory, the lazy tail, the batch's last vertex) is written once.  A batch: its sphere against the drawn area and the
 * screen-size cull in five plane tests, the kernel (dc_sd_sh4.c dc_sd_ncr_*: entries and scan, no VU memory), the join.
 * gs_pvr_vu_fuse_done is only asked when the scan could change its answer or the depth fit (an alpha minimum below
 * the ones accepted, a Q outside the batch's extremes).  A batch across a pool chunk's end is converted aside and copied
 * around gs_pvr_vu_grow, as ta_iv_seq splits it.  Ends before a batch it does not take (the caller's old path does). */
extern __typeof__(dc_vu1n_run_room) dc_vu1n_run_room __attribute__((weak));
extern __typeof__(gs_pvr_vu_grow) gs_pvr_vu_grow __attribute__((weak));
extern __typeof__(gs_pvr_vu_state) gs_pvr_vu_state __attribute__((weak));
extern __typeof__(gs_pvr_vu_cancel) gs_pvr_vu_cancel __attribute__((weak));
/* plane 4: a batch certainly not under SD_SMALL_PX (nc_small).  small needs R |Lk - x L3| 1.01 < PX c3(S) for k = 0, 1
 * (R: the largest strip's radius; its other terms only make it harder), and |Lk - x L3| >= Pk, Lk's part across L3: so
 * R max(P0, P1) - PX c3(S) > 0 rules it out.  Rounding: nc_small's 1.01, P rounded down, c3's float slack as sph_planes */
static float nc_pl[5][5] = { { 0, 0, 0, 0, -1.0f }, { 0, 0, 0, 0, -1.0f }, { 0, 0, 0, 0, -1.0f }, { 0, 0, 0, 0, -1.0f } };
static __attribute__((noinline)) void nc_small_plane(const float *const g) {
    const float *const K = nk.K, s = g[3], a = K[12], b = K[13], c = K[14], d = K[15];
    const float w2 = (a * a + b * b) + c * c, iw = w2 > 0.0f ? 1.0f / w2 : 0.0f;
    float P = 0.0f;
    for (int k = 0; k < 8; k += 4) {
        const float dt = ((K[k] * a + K[k + 1] * b) + K[k + 2] * c) * iw;
        const float x = K[k] - dt * a, y = K[k + 1] - dt * b, z = K[k + 2] - dt * c, l = (x * x + y * y) + z * z;
        if (l > P) P = l;
    }
    const float e = 65536.0f * s, mag = ((fabsf(a) * (fabsf(g[0]) + e) + fabsf(b) * (fabsf(g[1]) + e)) + fabsf(c) * (fabsf(g[2]) + e)) + fabsf(d);
    float *const p = nc_pl[4];
    p[0] = -SD_SMALL_PX * (a * s); p[1] = -SD_SMALL_PX * (b * s); p[2] = -SD_SMALL_PX * (c * s);
    p[3] = __builtin_sqrtf(P) * 0.999f * s;
    p[4] = -SD_SMALL_PX * ((((a * g[0] + b * g[1]) + c * g[2]) + d) + mag * 0x1p-17f);
}
/* bits 4-1: the sphere beyond plane 0-3 of p; bit 0: not small (plane 4, strip radius) */
AI uint32_t nc_planes(const float *p, const dc_nnmesh_pk_t *const t) {
    register float x __asm__("fr0") = (float)t->q[0], y __asm__("fr1") = (float)t->q[1], z __asm__("fr2") = (float)t->q[2],
                   R __asm__("fr3") = (float)t->r;
    const float rs = (float)t->rs;
    uint32_t o = 0;
#define NC_P "fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\tfmov.s @%[p]+,fr7\n\tfmov.s @%[p]+,fr8\n\t" \
             "fipr fv0,fv4\n\tfadd fr7,fr8\n\tfcmp/gt fr9,fr8\n\trotcl %[o]\n\t"
    __asm__("fldi0 fr9\n\t" NC_P NC_P NC_P NC_P "fmov %[rs],fr3\n\t" NC_P : [p] "+r"(p), [o] "+r"(o), "+f"(R) : "f"(x), "f"(y), "f"(z),
            [rs] "f"(rs), "m"(*(const float (*)[25])p) : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "t");
#undef NC_P
    return o;
}
/* the four edges' planes and the fifth, for `uses` batches (nk and the rows current) */
static __attribute__((noinline)) const float *nc_run_planes(const uint32_t *tag, const float *grid, const uint32_t uses) {
    static uint32_t pg = ~0u; static const float *pgr;            /* nc_pl[4]'s constants and grid */
    nc_sph(grid);
    if ((pg != nk.gen) | (pgr != grid)) { nc_small_plane(grid); pg = nk.gen; pgr = grid; }
    float *const p = dc_vu1n_sph_run(tag, uses);
    if (!p) return nc_pl[0];
    for (int i = 0; i < 5; i++) p[20 + i] = nc_pl[4][i];
    return p;
}
uint32_t dc_vu1n_nc_run(dc_vu1_t *v, const dc_nnmesh_pk_t *t, const uint32_t nt, const float *grid, const uint32_t **const pp, const uint32_t top[2]) {
    static const uint32_t rt[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 };   /* the packet's tags (dc_vu1.c nm_ht) */
    const int fl = NC_PRELIT | NC_ITOF_UV;
    const uint32_t rmax = dc_vu1_ta_fuse_room_n(DC_NM1_VMAX), pc = v->tpc & 0x7FF;
    uint32_t bad = (uint32_t)((pc != 47) & (pc != 93)) | (uint32_t)(dc_vu1n_ta_drop == NULL) | (uint32_t)(dc_vu1n_run_room == NULL);
    for (int i = 0; i < 2; i++)
        bad |= (uint32_t)(top[i] + 113 + 3 * DC_NM1_VMAX > 1024) | (uint32_t)kc_hit(top[i], top[i] + 1 + 3 * DC_NM1_VMAX)
               | (uint32_t)kc_hit(top[i] + 112, top[i] + 112 + 3 * DC_NM1_VMAX);
    if (bad) return 0;
    int st = 0;                                                   /* != 0: no strip batch open yet */
    if (dc_vu1_ta_sopen) { if (dc_vu1n_run_room(rt) < rmax) return 0; }
    else if (!dc_vu1_ta_on || !gs_pvr_vu_state || !(st = gs_pvr_vu_state(rt))) return 0;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (st) nk_get(v, fl); else ncf_refresh(v, k, fl);
    const float *pl = nc_run_planes(rt, grid, nt);
    dc_sd_ncf_t *const ap = &ncf;
    const dc_nnmesh_pk_t *const t0 = t, *const te = t + nt, *drop = NULL;
    const uint32_t *p = *pp, *lp = NULL, *dp = NULL;              /* the streams of the last batch drawn / dropped */
    uint32_t *d = k->d, *dend = k->dend, *last = !st && k->pre == 3 ? k->last : NULL;
    uint32_t nd = 0, nv = 0, nx = 0, ln = 0, am = 256, have = 0, redo = 0;   /* am, qlo, qhi: what fuse_done has accepted */
    float qlo = 0.0f, qhi = 0.0f;
    static uint32_t scr;                                          /* the EOL's place when no strip is open */
    for (; t < te; t++) {
        const uint32_t ns = t->ns, n = ns >> 26, *const pos = p, *const col = p + 3 * n;
        uint32_t ss = ns & 0x3FFFFFFu;
        if (__builtin_expect(n < 3, 0)) break;
        const uint32_t o = nc_planes(pl, t);
        if (__builtin_expect(o != 1, 0)) {
            int c = 0;
            if (o >> 1) {
                c = dc_vu1n_sph_sure(rt, t);
                pl = nc_run_planes(rt, grid, 0);
                if (c) { DC_STAT(dc_sd_stats.b_out++; dc_sd_stats.b_out_verts += n); }
            }
            if (!c && !(o & 1) && nc_small(t, grid, ss)) { c = 1; DC_STAT(dc_sd_stats.b_small++); }
            if (c) { p += 5 * n; drop = t; dp = pos; continue; }
        }
        if (__builtin_expect(st, 0)) {
            if (!dc_vu1n_run_open(rt, st)) break;
            ncf_refresh(v, k, fl);
            d = k->d; dend = k->dend;
        }
        uint32_t *const w = __builtin_expect(d + 8 * n > dend, 0) ? nc_iv : d;
        ap->pos = pos; ap->uv = col + n; ap->d = w; ap->n = n; ap->col = col;
        ncf_rfn(ap);
        for (; ss; ss &= ss - 1, nx += 2) w[8 * (uint32_t)__builtin_ctz(ss) - 8] = 0xF0000000u;   /* a strip starts at vertex i: EOL on i - 1 */
        const uint32_t np = k->npos != 0;
        uint32_t ask = (uint32_t)(k->amin < am) | (np & ((have ^ 1u) | (uint32_t)(k->qlo < qlo) | (uint32_t)(k->qhi > qhi)));
        __asm__("" : "+r"(ask));
        if (__builtin_expect(ask, 0)) {
            if (last) { k->pre = 3; k->last = last; }             /* (else no strip open: as the batch before left it) */
            if (!gs_pvr_vu_fuse_done(k, n)) {                     /* refused: this batch the old way */
                if (st) gs_pvr_vu_cancel();
                for (ss = ns & 0x3FFFFFFu; ss; ss &= ss - 1) nx -= 2;
                redo = nd;
                break;
            }
            if (k->amin < am) am = k->amin;
            if (np) { qlo = k->qlo; qhi = k->qhi; have = 1; }
        } else {
            uint32_t *e = last;                                   /* the tag's prim_reset: the strip before */
            e = (uint32_t *)dc_weak_or((uintptr_t)e, (uintptr_t)&scr);
            e[0] = 0xF0000000u;
        }
        nd++; nv += n; ln = n; lp = pos; drop = NULL;
        p += 5 * n;
        if (__builtin_expect(w != d, 0)) {                        /* across the chunk's end */
            const uint32_t m = (uint32_t)(dend - d);
            memcpy(d, w, 4 * m);
            k->d = d + m;
            d = gs_pvr_vu_grow(k);
            memcpy(d, w + m, 32 * n - 4 * m);
            d += 8 * n - m; dend = k->dend;
        } else d += 8 * n;
        last = d - 8;
        if (__builtin_expect((uint32_t)(w == nc_iv) | (uint32_t)st, 0)) {   /* the pool's room, the batch's first packet */
            k->d = d; dc_vu1_ta_sopen = 1; st = 0;
            if (dc_vu1n_run_room(rt) < rmax) { t++; break; }
        }
    }
    const uint32_t cnt = (uint32_t)(t - t0);
    if (!cnt) return 0;
    *pp = p;
    typedef uint32_t __attribute__((may_alias)) u32a;
    dc_vq_t *const m = v->mem;
    const uint32_t tp = top[(cnt - 1) & 1], n = drop ? drop->ns >> 26 : ln;
    v->tops = tp;
    {
        uint32_t *const o = m[tp].u, *const g = m[tp + 112].u, t1 = 0x8000u | n;
        o[0] = n; o[1] = 0; o[2] = 0; o[3] = n * 208u;            /* header, tag (dc_vu1.c NM_HT), the tag at TOP+112 */
        o[4] = t1; o[5] = rt[1]; o[6] = rt[2]; o[7] = 0; g[0] = t1; g[1] = rt[1]; g[2] = rt[2]; g[3] = 0;
    }
    if (nd) {
        k->d = d; k->last = last; k->pre = 3; k->nput += nv; k->ntri += nv - 2 * nd - nx;
#ifndef DC_NOSTATS
        if (dc_vu1n_bfp.prog != dc_vu1_cur_prog) dc_vu1n_bf_flush();
        dc_vu1n_bfp.np += nd; dc_vu1n_bfp.tri += nv - 2 * nd;
#endif
        DC_STAT(dc_sd_stats.v_taken += nd; dc_sd_stats.v_verts += nv; dc_sd_stats.iv += nd; dc_sd_stats.iv_verts += nv);
#if defined(DC_VU1_PROF) && defined(DC_VU_SH4)
        dc_vu1_prof_direct(nv);
#endif
    }
    v->tpc = 93;
    if (drop) {                                                   /* its last two vertices, the strip history */
        const dc_sd_batch_t b = { .pos = dp, .col = dp + 3 * n, .uv = dp + 4 * n, .n = n };
        nc_small_gather(&m[tp + 2], &b, fl, n - 2);
        nc_small_skip(v, tp, n, fl, 1);
        return cnt;
    }
    if (redo) { ap->pos = lp; ap->uv = lp + 4 * n; ap->d = nc_iv; ap->n = n; ap->col = lp + 3 * n; ncf_rfn(ap); }   /* the frame is the refused batch's */
    /* the last vertex: its GIF words in VU memory and for the strip batch's end (dc_vu1n_fuse_end), the lazy tail */
    const float *const r = &ap->q;                                /* q X Y Z S T */
    const uint32_t c = lp[4 * n - 1];
    uint32_t *const f = dc_vu1n_fb_last;
    f[0] = ((const u32a *)r)[4]; f[1] = ((const u32a *)r)[5]; f[2] = ((const u32a *)r)[0]; f[3] = nk.w27;
    f[4] = c & 255; f[5] = (c >> 8) & 255; f[6] = (c >> 16) & 255; f[7] = c >> 24;
    f[8] = (uint32_t)ftrc_i(r[1] * 16.0f); f[9] = (uint32_t)ftrc_i(r[2] * 16.0f); f[10] = (uint32_t)ftrc_i(r[3] * 16.0f);
    f[11] = (uint32_t)(uintptr_t)ap->pos;                         /* (a + 4: the last F word) */
    cpq(&m[tp + 110 + 3 * n], (const dc_vq_t *)f); cpq(&m[tp + 111 + 3 * n], (const dc_vq_t *)(f + 4)); cpq(&m[tp + 112 + 3 * n], (const dc_vq_t *)(f + 8));
    dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
    nct.t16 = tp; nct.n = n; nct.fl = (uint32_t)fl; nct.q = r[0]; nct.X = r[1]; nct.Y = r[2]; nct.Z = r[3]; nct.S = r[4]; nct.T = r[5];
    nct.fa = nk.fa; nct.fb = nk.fb; nct.fq = 1;
    dc_vu1_tail = nc_tail_run;
    return cnt;
}
#endif
#endif
int dc_vu1n_sd_nc(dc_vu1_t *v, const dc_sd_batch_t *b, int itof, int vif) {
#if defined(DC_VU_SH4)
    const dc_sd_batch_t *const sb = vif ? b : NULL;
#else
    const dc_sd_batch_t *const sb = NULL;
    (void)vif;
#endif
    return itof ? nc_batch(v, b->pc, 93, NC_PRELIT | NC_ITOF_UV, sb, nc_iv, 0) : nc_batch(v, b->pc, 93, NC_PRELIT, sb, nc_iv, 0);
}

/* 61ab6261: k 0x80000810 (render state 0x10: environment-mapped rigid lit meshes; 5914e443 with ST from the normal).
 * Init (translated): VF1-4 = MVP (mem[508], no viewport), VF5-8 L, VF9-12 C, VF16 / VF17 guard band (mem[506] /
 * mem[507]), VF18 caps, VF26 / VF27 viewport, VF28.w / VF29.w fog (mem[218] / mem[219]; their xyz lanes are the cull
 * history), mem[221].x = 1 (the library clips).  Batch (entry 34, then 120: VF16 reloaded from mem[506]), per vertex
 * (pos; normal ITOF12; the uv qword is dead):
 *   c = MVP * (pos, 1), Q = 1 / c.w, cq = c * VF26 (the clip array value), screen s = cq.xyz * Q + VF27.xyz
 *   STQ = E * Q (xyz; w = E.w), E = mem[1008..1011] * (n, 1)
 *   RGBA = FTOI0(max(min(C * max(L * (n, 1), 0), caps), 0)); XYZF2 = FTOI4(s, clamp(VF28.w + VF29.w * Q, 0, 255))
 *   guard band: VI6 += (S(VF16 - s) & S(s - VF17)) on x, y, w (w: cq.w); backface: cullsign VF16.z negated, ADC when
 *   (cross(a - b, s - b).z * cullsign) has neither MAC S nor Z (a, b: the previous two screens, VF28 / VF29 xyz).
 * VI6 == mem[TOP].w: XGKICK; else the program JALRs to the library (micro 1024).  A vertex with w outside the guard
 * band: this kernel hands the batch back (1) after the loop (it changed only the packet area, which the program
 * rewrites before reading).  Every w inside but x / y beyond: the relaxed path (dc_vu1n_kick_relaxed, the approved
 * visual cut of the family kernels: the packet unclipped to the TA, registers as the all-inside exit), handed back
 * when the TA does not take it.  The clip array (TOP+192) is not written: only the library
 * reads it.  Also handed back: guard band limits outside gb_ok, or VF26 / VF27 (vertex 0) != mem[730] / mem[731]
 * (the program reloads them per vertex; here one viewport per batch). */
#define EM_MAX 26                 /* the packet below the clip array at TOP+192 */
#if defined(DC_VU_SH4)
/* The vertex loop of the k3 batches in assembly (dc_vu1_native_sh4.c dc_em_k3_I / _F, tests/vu1/native_sh4.s: the
 * layout and the order of k[]; tests/vu1/kdiff_em.c: == the C loop below).  It reads VF1-12 and mem[1008-1011] in
 * place per vertex: only for packets clear of mem[1008]. */
typedef struct {
    float cs; const dc_vq_t *in; dc_vq_t *out; uint32_t n; const float *vf, *e; float *hist; int32_t tcc; uint32_t a3;
    uint32_t scratch[5]; float q; uint32_t pad; float k[20];
} dc_em_t;
typedef char em_check[(offsetof(dc_em_t, q) == 56 && offsetof(dc_em_t, k) == 64) ? 1 : -1];
/* dc_em_k3_*: a, hist, in / out (VU memory), VF1 and mem[1008] must be 8-byte aligned (FMOV pairs) */
uint32_t dc_em_k3_I(dc_em_t *a); uint32_t dc_em_k3_F(dc_em_t *a);    /* ITOF12 / float normals */
/* the kernel's argument block and history, static: per batch only cs, in, out, n, VF1, E and g0 / g1 / g3 are
 * written; the rest is nk's (filled again after every nk_build) */
static dc_em_t em_a __attribute__((aligned(8)));
static float em_hist[4 * (EM_MAX + 2)] __attribute__((aligned(8)));   /* screens (x y z -), downwards: a, b at the top */
static uint32_t em_ng = ~0u;
static __attribute__((noinline)) void em_fill(void) {
    dc_em_t *const a = &em_a;
    a->hist = em_hist + 4 * EM_MAX; a->tcc = nk.tcc; a->a3 = nk.a3; a->pad = 0;
    float *const k = a->k;
    k[0] = nk.s26[0]; k[1] = nk.s26[1]; k[2] = nk.s26[2]; k[3] = nk.s26[3]; k[5] = nk.h3;
    k[6] = nk.s27[0]; k[7] = nk.s27[1]; k[8] = nk.s27[2]; k[10] = nk.h0; k[12] = nk.h1;
    k[13] = 0.000244140625f; k[14] = FMIN_N; k[15] = 16.0f; k[16] = nk.fb; k[17] = nk.fa; k[18] = nk.capc; k[19] = 0.0f;
    em_ng = nk_seq;
}
#endif
AI uint32_t sgn(float x) { return vu_f2u(x) >> 31; }
AI uint32_t vne(const float *a, const dc_vq_t *b) {             /* !veq as words, no branch */
    const uint32_t *const x = (const uint32_t *)a;
    return (x[0] ^ b->u[0]) | (x[1] ^ b->u[1]) | (x[2] ^ b->u[2]) | (x[3] ^ b->u[3]);
}
/* the callers ran nk_get(v, NC_EM) */
AI int em_batch(dc_vu1_t *v, const uint32_t pc, const int itofn, const int k3c) {
    dc_vq_t *const m = v->mem;
    const uint32_t t16 = v->tops & 0xFFFF, top = t16 & 0x3FF;
    /* every check as one branch (an asm barrier per term; the reads stay inside VU memory and v whatever they find):
     * not the program's entry -> 0, anything else -> 1 */
#define EM_ACC(x) do { bad |= (uint32_t)(x); __asm__("" : "+r"(bad)); } while (0)
    uint32_t pe = (uint32_t)(pc != 34) & (uint32_t)(pc != 120);
    __asm__("" : "+r"(pe));
    const uint32_t n = m[top].u[0] & 0xFFFF, hw = m[top].u[3] & 0xFFFF;
    uint32_t bad = pe;
    EM_ACC(n - 1 >= EM_MAX);
    EM_ACC(top + 113 + 3 * n > 1024);
    const float *f16;                                             /* pc 120: LQ VF16 from VI6's qword */
    {
        const uintptr_t pa = (uintptr_t)m[v->vi[6] & 0x3FF].f, pb = (uintptr_t)v->vf[16];
        uintptr_t k = -(uintptr_t)(pc == 120);
        __asm__("" : "+r"(k));
        f16 = (const float *)(pb ^ ((pa ^ pb) & k));
    }
    const float g0 = f16[0], g1 = f16[1], g3 = f16[3];
    EM_ACC(!nk.ok);
    EM_ACC(!gb_okb(g0));
    EM_ACC(!gb_okb(g1));
    EM_ACC(!gb_okb(g3));
    EM_ACC(vne(v->vf[26], &m[730]) | vne(v->vf[27], &m[731]));
#undef EM_ACC
    if (bad) return pe ? 0 : 1;
    float *const K = nk.K;
#if defined(DC_VU_SH4)
    const int easm = k3c && top + 113 + 3 * n <= 1008;           /* the assembly loop: it reads mem[1008-1011] in place */
#else
    const int easm = 0;
#endif
    if (!easm) for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) K[48 + 4 * i + j] = m[1008 + j].f[i];   /* E lanes */
    const float h0 = nk.h0, h1 = nk.h1, h3 = nk.h3, fa = nk.fa, fb = nk.fb, capc = nk.capc, capa = nk.capa;
    const float s0 = nk.s26[0], s1 = nk.s26[1], s2 = nk.s26[2], s3 = nk.s26[3], o0 = nk.s27[0], o1 = nk.s27[1], o2 = nk.s27[2];
    const uint32_t a3 = nk.a3;
    const int k3 = k3c;                                           /* == nk.k3 (the callers' nk_get) */
    float a0 = v->vf[28][0], a1 = v->vf[28][1], a2 = v->vf[28][2], b0 = v->vf[29][0], b1 = v->vf[29][1], b2 = v->vf[29][2];
    float cs = f16[2], q = 0.0f, d0 = 0.0f, d1 = 0.0f, d2 = 0.0f, e0 = 0.0f, e1 = 0.0f, e2 = 0.0f, tz = 0.0f;
    uint32_t rx = 0, wo = 0;
    const dc_vq_t *in = &m[top + 2];
    dc_vq_t *o = &m[top + 113];
    cpq(&m[top + 112], &m[top + 1]);                              /* GIF tag */
#if defined(DC_VU_SH4)
    if (easm) {
        float *const hb = em_hist + 4 * EM_MAX;
        hb[0] = a0; hb[1] = a1; hb[2] = a2; hb[4] = b0; hb[5] = b1; hb[6] = b2;
        dc_em_t *const ea = &em_a;
        if (__builtin_expect(em_ng != nk_seq, 0)) em_fill();
        ea->cs = cs; ea->in = in; ea->out = o; ea->n = n; ea->vf = v->vf[1]; ea->e = m[1008].f;
        ea->k[4] = g3; ea->k[9] = g0; ea->k[11] = g1;
        const uint32_t r = itofn ? dc_em_k3_I(ea) : dc_em_k3_F(ea);
        wo = r & 1u; rx = r >> 1; q = ea->q; cs = ea->cs; o += 3 * n;
        const float *const ha = hb - 4 * n, *const ho = ha + 8;   /* the last vertex, the b of its backface test */
        a0 = ha[0]; a1 = ha[1]; a2 = ha[2]; b0 = ha[4]; b1 = ha[5]; b2 = ha[6];
        d0 = b0 - ho[0]; d1 = b1 - ho[1]; d2 = b2 - ho[2]; e0 = a0 - ho[0]; e1 = a1 - ho[1]; e2 = a2 - ho[2];
        tz = d0 * e1; tz = tz - e0 * d1;
    } else
#endif
    for (uint32_t i = 0; i < n; i++, in += 3, o += 3) {   /* branch-free (vmax0b, rcpb, ftoi0c, ftoi4f, fge) */
        const float x = in[0].f[0], y = in[0].f[1], z = in[0].f[2];
        const float *k = K;
        const float c0 = l3t(&k, x, y, z), c1 = l3t(&k, x, y, z), c2 = l3t(&k, x, y, z), c3 = l3t(&k, x, y, z);
        q = rcpb(c3);
        const float t0 = c0 * s0, t1 = c1 * s1, t2 = c2 * s2, t3 = c3 * s3;
        const float sx = t0 * q + o0, sy = t1 * q + o1, sz = t2 * q + o2;
        wo |= ((g3 < t3) & (t3 < h3)) ^ 1u;                      /* w outside: the library path, after the loop */
        rx |= ((g0 < sx) & (sx < h0) & (g1 < sy) & (sy < h1)) ^ 1u;  /* x / y beyond: relaxed (FTOI4 saturates) */
        const float nx = itofn ? itof12u(in[1].u[0]) : in[1].f[0], ny = itofn ? itof12u(in[1].u[1]) : in[1].f[1];
        const float nz = itofn ? itof12u(in[1].u[2]) : in[1].f[2];
        lit(K, k3, a3, capc, capa, nx, ny, nz, &o[1]);
        k = K + 48;
        const float u0 = l3t(&k, nx, ny, nz), u1 = l3t(&k, nx, ny, nz), u2 = l3t(&k, nx, ny, nz), u3 = l3t(&k, nx, ny, nz);
        o[0].f[0] = u0 * q; o[0].f[1] = u1 * q; o[0].f[2] = u2 * q; o[0].f[3] = u3;
        cs = -cs;
        d0 = a0 - b0; d1 = a1 - b1; d2 = a2 - b2; e0 = sx - b0; e1 = sy - b1; e2 = sz - b2;
        tz = d0 * e1; tz = tz - e0 * d1;
        o[2].f[0] = vu_ftoi(sx, 16.0f); o[2].f[1] = vu_ftoi(sy, 16.0f); o[2].f[2] = vu_ftoi(sz, 16.0f);
        o[2].u[3] = ftoi4f(fa + fb * q) | fge(tz * cs, FMIN_N) << 15;   /* FTOI4(clamped F), ADC */
        b0 = a0; b1 = a1; b2 = a2; a0 = sx; a1 = sy; a2 = sz;
    }
    if (wo) return 1;             /* a w outside (VF16.w, VF17.w): only the packet area written, the program rewrites it */
    if (rx) {                     /* the library would clip x / y: the TA unclipped when it takes it, else the library */
        if (!(dc_vu1n_kick_relaxed && (m[top + 112].u[0] & 0x7FFF) == n && dc_vu1n_kick_relaxed(v, top + 112, n))) return 1;
    } else {
        if ((((uint32_t)n * 0xD0u) & 0xFFFF) != hw) return 1;     /* VI6 (n * 0xD0, all inside) != mem[TOP].w: the library */
        if (dc_vu1n_kick && (m[top + 112].u[0] & 0x7FFF) == n) dc_vu1n_kick(v, top + 112, n);
        else dc_vu1_xgkick(v, top + 112);
    }
    dc_vu1_kgen += (uint32_t)kc_hit(top + 112, top + 112 + 3 * n);
    /* registers as the program leaves them: the last vertex, then its pipeline's reads of vertex n */
    const float *const M = v->vf[1];
    const dc_vq_t *const g = &m[top + 2 + 3 * n];
    const float gx = g[0].f[0], gy = g[0].f[1], gz = g[0].f[2];
#pragma GCC unroll 4
    for (int j = 0; j < 4; j++) v->vf[15][j] = ((M[j] * gx + M[4 + j] * gy) + M[8 + j] * gz) + M[12 + j];
    const float nx = itofn ? itof12(g[1].f[0]) : g[1].f[0], ny = itofn ? itof12(g[1].f[1]) : g[1].f[1];
    const float nz = itofn ? itof12(g[1].f[2]) : g[1].f[2];
    {
        const float *L = v->vf[5];
#pragma GCC unroll 4
        for (int j = 0; j < 4; j++) v->acc[j] = (L[j] * nx + L[4 + j] * ny) + L[8 + j] * nz;
    }
    vld(v->vf[20], &g[0]);
    v->vf[21][0] = nx; v->vf[21][1] = ny; v->vf[21][2] = nz; v->vf[21][3] = g[1].f[3];
    vld(v->vf[22], &g[2]);
    {   /* (as words: no float address arithmetic) */
        const uint32_t *const s1 = o[-1].u, *const s2 = o[-2].u;
        uint32_t *const d13 = (uint32_t *)v->vf[13], *const d14 = (uint32_t *)v->vf[14];
        d13[0] = s1[0]; d13[1] = s1[1]; d13[2] = s1[2]; d14[0] = s2[0]; d14[1] = s2[1]; d14[2] = s2[2]; d14[3] = s2[3];
    }
    v->vf[13][3] = vu_u2f(o[-1].u[3] & 0x7FFFu);                 /* FTOI4 before the ADC store */
    v->vf[16][0] = g0; v->vf[16][1] = g1; v->vf[16][2] = cs; v->vf[16][3] = g3;
    vld(v->vf[19], &m[top + 1]);
    vld(v->vf[24], &m[1008]); vld(v->vf[25], &m[1009]); vld(v->vf[26], &m[730]); vld(v->vf[27], &m[731]);
    v->vf[28][0] = a0; v->vf[28][1] = a1; v->vf[28][2] = a2;
    v->vf[29][0] = b0; v->vf[29][1] = b1; v->vf[29][2] = b2;
    v->vf[30][0] = d1 * e2 - e1 * d2; v->vf[30][1] = d2 * e0 - e2 * d0; v->vf[30][2] = tz;   /* the last cull test's */
    v->vf[31][0] = e0; v->vf[31][1] = e1; v->vf[31][2] = e2;                                   /* OPMULA / OPMSUB */
    v->q = q; v->i = 255.0f;
    const float tc = tz * cs;
    const uint32_t vi13 = o[-1].u[3] & 0x7FFF, adc = o[-1].u[3] & 0x8000;
    v->vi[1] = (sgn(tc) << 5) | ((vu_f2u(tc) & 0x7F800000u) == 0) << 1;
    v->vi[2] = 0; v->vi[3] = (t16 + 112) & 0xFFFF; v->vi[4] = (t16 + 113 + 3 * n) & 0xFFFF; v->vi[5] = (t16 + 5 + 3 * n) & 0xFFFF;
    v->vi[6] = 506; v->vi[7] = t16; v->vi[8] = (t16 + 192 + n) & 0xFFFF; v->vi[9] = hw;
    v->vi[13] = vi13; v->vi[14] = adc ? (vi13 | 0x8000) : 0x8000;
    v->tpc = 120;
    return -1;
}
int dc_vu1n_61ab6261(dc_vu1_t *v, uint32_t pc) { nk_get(v, NC_EM); return nk.k3 ? em_batch(v, pc, 1, 1) : em_batch(v, pc, 1, 0); }   /* (nk_get: em_batch's) */
int dc_vu1n_7b747471(dc_vu1_t *v, uint32_t pc) { nk_get(v, NC_EM); return nk.k3 ? em_batch(v, pc, 0, 1) : em_batch(v, pc, 0, 0); }
#endif
