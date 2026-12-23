/* Native strips: dc_strip.h.  The vertex loop: dc_strip_sh4.c. */
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "dc_strip.h"
#include "dc_nnmesh.h"
#include "dc_sd.h"
#include "dc_vu1_ta.h"
#if defined(DC_VU_SH4)
#include <dc/pvr.h>
#endif
#ifdef DC_NOSTATS
#define ST(x) ((void)0)
#else
#define ST(x) do { x; } while (0)
#endif
dc_strip_stats_t dc_strip_stats;
dc_skin_stats_t dc_skin_stats;
#if defined(DC_VU_SH4)
#define AI static inline __attribute__((always_inline))
#define NI static __attribute__((noinline))
#define EOL 0xF0000000u
typedef uint32_t __attribute__((may_alias)) u32a;
typedef float __attribute__((may_alias)) f32a;
typedef struct {                        /* dc_strip_sh4.c: this order */
    float fa, fb, ua, ub, va, vb;
    uint32_t cm, co, fogmask, x80;
} dc_strip_k_t;
void dc_strip_f(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, uint32_t eol);
void dc_strip_n(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, uint32_t eol);
void dc_lit_f(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, uint32_t eol);   /* DC_NM1_LIT records, no colour */
void dc_lit_n(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, uint32_t eol);
void dc_strip_xm(const float *m);
void dc_lit_l(const uint32_t *nrm, float *l, uint32_t n);                                /* dc_skin_sh4.c */
void dc_lit_e(const uint32_t *nrm, float *l, uint32_t n, uint32_t *d, const float *vrow);
void dc_skin_c(const float *C, const float *l, uint32_t *d, uint32_t n, uint32_t or_);

/* what a run needs, rebuilt when the VU constants (dc_vu1_kgen), the program (fam: with the records' format), the grid or the open TA batch's state change */
static struct {
    float M[16] __attribute__((aligned(32)));   /* columns: TA x, TA y, GS z, w of position x y z 1 */
    float p[7][5];                      /* sphere tests in grid units, > 0: beyond the edge x0 x1 y0 y1 of the drawn area; its
                                         * nearest / farthest w outside the known depth range; its largest strip over a pixel */
    dc_strip_k_t k;
    float R[4][4];                      /* rows: GS x, y, z numerators, w */
    float E[2][4];                      /* environment map: s, t of a record's normal */
    float uv[4], fog[2];                /* s = uv[0] raw + uv[1], t; fog = [0] + [1] / w */
    float W[4], n, e, lo, hi;           /* w in grid units, its length, the float slack; batches with lo < w < hi are drawn whole */
    float win[4], qlo, qhi;
    float g[4], gn[2], gk;              /* the clipper's window in TA pixels x0 x1 y0 y1; its planes' lengths; w0 > gk r: a sphere on the screen is inside it */
    uint32_t gen, fam, gz, gw, tgen, cull; const float *grid; int wk; const uint8_t *at;   /* cull: PVR_CULLING_*; at: the punch-through list's alpha table or NULL */
    uint32_t ef;                                 /* the environment matrix came from VF28-31, not from memory */
    uint32_t orth, od, oq; float zs, zm, za;    /* w = 1 on every vertex: orth; od: the depth is the GS Z, mapped as gs_pvr.c does (zdep) */
    void (*fn)(const dc_strip_k_t *, const uint32_t *, uint32_t *, uint32_t);
} S = { .gen = ~0u, .tgen = ~0u };
#define SLACK 0x1p-17f
/* a cut batch: at most 24 triangles, a cut one (near plane and four window edges) at most a fan of 6 */
#define NEAR_MAX (12 * (DC_NM1_VMAX - 2))
/* The clipper's window (mem[731]: 2048 +- 2040 GS pixels; the GS has 0..4095).  No vertex beyond it may reach the TA: the CLX2 loses far
 * ones to its float range (dc_vu1_native.c g_gs_out). */
#define GSC 2048.0f
#define GSW 2040.0f
#define aside dc_vu1n_ivb                 /* the kernels' record buffer: idle here */
_Static_assert(8 * DC_VU1N_IVMAX >= 8 * (NEAR_MAX + DC_NM1_VMAX), "entries of one cut batch");

AI uint32_t fu(const float f) { union { float f; uint32_t u; } c; c.f = f; return c.u; }
AI float root(const float x) { return __builtin_sqrtf(x); }

/* the lit programs' light matrix (columns, lane 3: 0 0 0 1) and colour matrix, as dc_skin_n / dc_skin_c want them; 0 = other ones.
 * N, V: a rigid mesh's (dc_lit_l, dc_lit_e): L for the records' normals, the environment map's u in lane 3 and v */
static struct { float L[16], C[16], N[16], V[4]; uint32_t a; } SL __attribute__((aligned(32)));
NI int lights(const dc_vu1_t *v) {
    const float *const L = v->mem[1016].f, *const C = v->vf[9], cap = v->vf[18][1], capa = v->vf[18][2];
    uint32_t bad = (uint32_t)!(cap >= 128.0f) | (fu(L[15]) ^ 0x3F800000u);   /* (a byte over 127 is 255 on the PVR) */
    for (int j = 0; j < 4; j++) {
        if (j < 3) bad |= (fu(L[4 * j + 3]) | fu(C[4 * j + 3])) << 1;
        for (int i = 0; i < 4; i++) {
            SL.L[4 * j + i] = L[4 * j + i];
            SL.C[4 * j + i] = C[4 * j + i] * (j < 3 ? 0x1p23f : 0x1p24f);   /* (dc_skin_n doubles the lights) */
            bad |= fu(C[4 * j + i]) > 0x80000000u;                /* (negative: FTRC would not end at 0) */
        }
    }
    float a = C[15];
    if (!(capa > a)) a = capa;
    SL.a = a > 0.0f ? (uint32_t)(int32_t)a : 0;
    return !bad && SL.a < 256;
}
/* rows' result is for another program or for constants that changed since: the generation (dc_vu1.c: UNPACKs to 218-220, 730-731, 1008-1023, an init with new
 * inputs), and the guard band qword, which the programs' later batches read from memory with no init */
#define STALE(v, k) (((S.gen ^ dc_vu1_kgen) | (S.fam ^ (k)) | (S.gz ^ (v)->mem[506].u[2]) | (S.gw ^ (v)->mem[506].u[3])) != 0)
/* the VU constants of the program: rows, uv, fog, near limit; 0 = not a state this path draws */
NI int rows(const dc_vu1_t *v, const uint32_t key, const uint32_t pc) {
    const uint32_t fam = key & 0xFF, lit = fam & DC_STRIP_LIT, env = fam & DC_STRIP_ENV;
    const float us = lit && (key >> 8 & DC_NM1_UV11) ? 1.0f / 2048.0f : 1.0f / 4096.0f;
    const dc_vq_t *const m = v->mem;
    const float *const f1 = v->vf[1];
    S.gen = dc_vu1_kgen; S.gz = m[506].u[2]; S.gw = m[506].u[3]; S.fam = 0; S.ef = 0; S.tgen = ~0u; S.grid = NULL; S.cull = PVR_CULLING_SMALL;
    if ((fam & 7) == DC_STRIP_NC) {
        for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) S.R[i][j] = f1[4 * j + i];
        S.uv[0] = S.uv[2] = us; S.uv[1] = S.uv[3] = 0.0f;
        S.fog[0] = v->vf[15][3]; S.fog[1] = v->vf[24][3];
        S.lo = 1.0e-6f; S.hi = 3.0e38f;
    } else {
        const int skin = (fam & 7) != DC_STRIP_CLIP, mem = skin | (env != 0);   /* (the skinned and environment programs read them from memory) */
        const uint32_t first = skin ? 33 : lit ? 34 : 24;
        const float *const f24 = mem ? m[218].f : v->vf[24], *const f25 = mem ? m[219].f : v->vf[25];
        const float *const f26 = mem ? m[730].f : v->vf[26], *const f27 = mem ? m[731].f : v->vf[27];
        const uint32_t *const g = m[506].u;
        /* the guard band and back-face sign of the next batch (VF16) and of the later ones the same, the relaxed clip on */
        const uint32_t *const f16 = pc == first ? (const u32a *)v->vf[16] : g;
        if (g[2] << 1) {                /* the program drops a strip's first triangle when its cross product times -VF16.z is positive */
            if (g[2] != f16[2]) { ST(dc_strip_stats.r_cull++); return 0; }
            S.cull = g[2] >> 31 ? PVR_CULLING_CW : PVR_CULLING_CCW;
        } else if (f16[2] << 1) { ST(dc_strip_stats.r_cull++); return 0; }
        if ((f16[3] ^ g[3]) | (fu(f26[3]) ^ 0x3F800000u) | (uint32_t)(!skin & ((m[220].u[0] & m[221].u[0] & 0xFFFF) == 0))) return 0;
        for (int j = 0; j < 4; j++) {
            const float w = f1[4 * j + 3];
            S.R[0][j] = f1[4 * j] * f26[0] + f27[0] * w; S.R[1][j] = f1[4 * j + 1] * f26[1] + f27[1] * w;
            S.R[2][j] = f1[4 * j + 2] * f26[2] + f27[2] * w; S.R[3][j] = w;
        }
        S.uv[0] = f25[0] * us; S.uv[1] = f24[0]; S.uv[2] = f25[1] * us; S.uv[3] = f24[1];
        S.fog[0] = f24[3]; S.fog[1] = f25[3];
        S.lo = m[506].f[3]; S.hi = v->vf[17][3];
        if (!((S.lo > 1.0e-6f) & (S.hi > S.lo))) return 0;
        if (skin && !lights(v)) return 0;
    }
    if (lit) {
        if (!lights(v)) return 0;
        const float ns = fam & DC_STRIP_ITOF ? 1.0f / 4096.0f : 1.0f / 32767.0f;
        for (int i = 0; i < 16; i++) SL.N[i] = i < 12 ? SL.L[i] * ns : SL.L[i];
        if (env) {                      /* s = E0 (n, 1), t = E1 (n, 1); q = 1 for every normal or it is no plain uv */
            /* read by each batch; the no-clip programs load it at their first batch only (VF28-31) */
            S.ef = (fam & 7) == DC_STRIP_NC && pc != 47;
            const u32a *const E = S.ef ? (const u32a *)v->vf[28] : m[1008].u; const f32a *const e = (const f32a *)E;
            if (((E[2] | E[6] | E[10]) << 1) | (E[14] ^ 0x3F800000u)) { ST(dc_strip_stats.r_env++); return 0; }
            for (int j = 0; j < 4; j++) { const float x = j < 3 ? ns : 1.0f; S.E[0][j] = e[4 * j] * x; S.E[1][j] = e[4 * j + 1] * x; }
        }
    }
    S.orth = !((fu(S.R[3][0]) | fu(S.R[3][1]) | fu(S.R[3][2])) << 1);        /* w constant: the depth is in Z, not in 1 / w (gs_pvr.c VU_ORTHO) */
    if (S.orth) {
        if ((S.R[3][3] != 1.0f) | !(S.hi > 1.0f) | !(S.lo < 1.0f) | ((fam & 7) == DC_STRIP_SKIN1) | ((fam & 7) == DC_STRIP_SKIN2)) return 0;
        S.lo = 0.5f; S.hi = 2.0f;       /* (the program's limits are a hair off the 1) */
    }
    S.fam = key;
    return 1;
}
AI void range(void) {                   /* planes 4, 5: from the depth range known so far */
    const float a = S.qhi > 0.0f ? 1.0f / S.qhi : 3.0e38f, b = S.qlo < 1.0e38f ? 1.0f / S.qlo : 0.0f;
    const float lo = a > S.lo ? a : S.lo, hi = b < S.hi ? b : S.hi;
    S.p[4][4] = lo - S.W[3] + S.e; S.p[5][4] = S.W[3] - hi + S.e;
}
/* the open batch's conversion constants (dc_vu1n_fb_gen's) on the rows */
NI void consts(const dc_vu1_ta_t *const k) {
    float *const M = S.M;
    const float kx = 16.0f * k->kx, ox = -(k->ofx + 0.5f) * k->kx, ky = 16.0f * k->ky, oy = -(k->ofy + 0.5f) * k->ky;   /* (0.5: the GS value's cut to 1/16) */
    for (int j = 0; j < 4; j++) {
        const float w = S.R[3][j];
        M[4 * j] = S.R[0][j] * kx + ox * w; M[4 * j + 1] = S.R[1][j] * ky + oy * w; M[4 * j + 2] = S.R[2][j]; M[4 * j + 3] = w;
    }
    dc_strip_k_t *const c = &S.k;
    S.g[0] = (GSC - GSW) * kx + ox; S.g[1] = (GSC + GSW) * kx + ox; S.g[2] = (GSC - GSW) * ky + oy; S.g[3] = (GSC + GSW) * ky + oy;
    c->ua = S.uv[0] * k->ua; c->ub = S.uv[1] * k->ua + k->ub; c->va = S.uv[2] * k->va; c->vb = S.uv[3] * k->va + k->vb;
    c->fa = (128.0f - S.fog[0]) * 16777216.0f - 4096.0f; c->fb = S.fog[1] * -16777216.0f;
    S.at = NULL;
    S.oq = (k->mode != 0) & (k->flat == 0); S.od = S.orth & ((S.oq ^ 1) | (uint32_t)(k->zadd == 0.0f)); S.zs = k->zsub; S.zm = k->zmul; S.za = k->zadd;   /* (zadd: no depth fit, 1 / w then) */
    if (S.fam & DC_STRIP_LIT) {         /* one alpha for the mesh; the colour words are dc_skin_c's */
        c->cm = 0x00FFFFFFu; c->co = k->rgbor | (uint32_t)k->alut[SL.a] << 24;
        if (S.fam & DC_STRIP_ENV) for (int j = 0; j < 4; j++) {
            SL.N[4 * j + 3] = S.E[0][j] * k->ua + (j == 3 ? k->ub : 0.0f); SL.V[j] = S.E[1][j] * k->va + (j == 3 ? k->vb : 0.0f);
        }
    } else if (k->alut == k->c8) { c->cm = ~0u; c->co = k->rgbor; }
    else if (k->alut[0] != k->alut[255]) { c->cm = ~0u; c->co = k->rgbor; S.at = k->alut; }   /* gs_pvr.c alut_p */
    else { c->cm = 0x00FFFFFFu; c->co = k->rgbor | (uint32_t)k->alut[0] << 24; }
    c->fogmask = k->fogmask; c->x80 = 0x80000000u;
    S.fn = S.fam & DC_STRIP_LIT ? (k->fogmask ? dc_lit_f : dc_lit_n) : k->fogmask ? dc_strip_f : dc_strip_n;
    S.tgen = dc_vu1n_fb_gen;
}
/* n DC_NM1_LIT records' colours (and the environment map's u v) into the entries at d */
AI void light(const uint32_t *const rec, uint32_t *const d, const uint32_t n) {
    static float l[3 * DC_NM1_VMAX] __attribute__((aligned(32)));
    dc_strip_xm(SL.N);
    if (S.fam & DC_STRIP_ENV) dc_lit_e(rec + 4, l, n, d, SL.V); else dc_lit_l(rec + 4, l, n);
    dc_skin_c(SL.C, l, d, n, S.k.co);
}
/* ta_less of a batch: n entries, bit v of ss: a strip starts at vertex v (v > 0; bit n: the end).  Strip of k: (k + 3) / 6 units of <= 6
 * triangles, 12 bytes each, the vertices, two again per further unit */
AI uint32_t less(uint32_t ss, const uint32_t n, const uint32_t vs) {
    uint32_t u = 0, x = n, p = 0;
    ss &= ~1u;
    do {
        const uint32_t b = ss & -ss, v = (fu((float)(int32_t)b) >> 23) - 127;
        ss ^= b;
        u += (v - p + 3) * 43 >> 8; x -= 2; p = v;
    } while (ss);
    return 40 * n - (vs * (x + 2 * u) + 12 * u);                  /* (40: gs_pvr.c TA_ENTRY_VRAM) */
}
/* the punch-through list: its alpha (the GS alpha + 128 - the test's reference) in n written entries; the records hold min(255, 2 alpha) */
NI void ptab(uint32_t *d, uint32_t n) {
    uint8_t *a = (uint8_t *)d + 27;
    const uint8_t *const t = S.at;
    do { *a = t[(*a + 1u) >> 1]; a += 32; } while (--n);
}
/* orthographic: 1 / w is 1 on every vertex, the depth of n written entries from the GS Z as gs_pvr.c converts it (PF_BODY "2D"; oq: 1 stays 1) */
NI void zdep(const uint32_t *rec, uint32_t *d, uint32_t n, const uint32_t sw) {
    const float *const Z = S.R[2];
    do {
        const f32a *const p = (const f32a *)rec;
        const float z = ((Z[0] * p[1] + Z[1] * p[2]) + Z[2] * p[3]) + Z[3];
        float q = ((float)(((int32_t)z & 0xFFFFFF) >> 1) * 2.0f - S.zs) * S.zm + S.za;
        if (S.oq && q > 0.99f && q < 1.01f) q = 1.0f;
        ((f32a *)d)[3] = q > 1.0e-8f ? q : 1.0e-8f;
        rec += sw; d += 8;
    } while (--n);
}
/* the spheres' tests: the grid's and the drawn area's (win: x0 x1 y0 y1 in GS pixels, NULL = not known: no edge test) */
NI void planes(const float *const grid, const float *const win) {
    const float s = grid[3], g0 = grid[0], g1 = grid[1], g2 = grid[2], z = 65536.0f * s;
    const float m0 = fabsf(g0) + z, m1 = fabsf(g1) + z, m2 = fabsf(g2) + z;
    float G[3][4], mag[3];              /* a row's x y z times the step, its value at the grid's origin; its magnitude over the grid */
    for (int i = 0; i < 3; i++) {
        const float *const r = S.R[i == 2 ? 3 : i], a = r[0], b = r[1], d = r[2];
        G[i][0] = a * s; G[i][1] = b * s; G[i][2] = d * s; G[i][3] = ((a * g0 + b * g1) + d * g2) + r[3];
        mag[i] = ((fabsf(a) * m0 + fabsf(b) * m1) + fabsf(d) * m2) + fabsf(r[3]);
    }
    const float *const W = G[2];
    S.gk = win ? 0.0f : 1.0e30f;
    for (int i = 0; i < 4; i++) {
        float *const p = S.p[i];
        S.win[i] = win ? win[i] : 0.0f;
        if (!win) { p[0] = p[1] = p[2] = p[3] = 0.0f; p[4] = -1.0f; continue; }
        const float *const A = G[i >> 1], sg = (i & 1) ? 1.0f : -1.0f, e = -sg * win[i];
        const float a = sg * A[0] + e * W[0], b = sg * A[1] + e * W[1], d = sg * A[2] + e * W[2];
        p[0] = a; p[1] = b; p[2] = d; p[3] = root((a * a + b * b) + d * d) * -1.0001f;
        p[4] = (sg * A[3] + e * W[3]) - (mag[i >> 1] + fabsf(e) * mag[2]) * SLACK;
        {   /* not beyond this edge: at least -2 r |p| inside it everywhere; the window's edge is (its distance) w further out */
            const float far = GSW + sg * (GSC - win[i]) , f = p[3] * -2.01f / far;
            if (!(far > 1.0f)) S.gk = 1.0e30f; else if (f > S.gk) S.gk = f;
        }
    }
    const float ww = (W[0] * W[0] + W[1] * W[1]) + W[2] * W[2];
    S.n = root(ww) * 1.0001f; S.e = mag[2] * SLACK;
    for (int i = 0; i < 4; i++) S.W[i] = W[i];
    for (int i = 0; i < 3; i++) { S.p[4][i] = -W[i]; S.p[5][i] = W[i]; }
    S.p[4][3] = S.n + S.gk; S.p[5][3] = S.n;
    for (int i = 0; i < 2; i++) {
        const float a = S.R[i][0] - GSC * S.R[3][0], b = S.R[i][1] - GSC * S.R[3][1], c = S.R[i][2] - GSC * S.R[3][2];
        S.gn[i] = (root((a * a + b * b) + c * c) + GSW * root((S.R[3][0] * S.R[3][0] + S.R[3][1] * S.R[3][1]) + S.R[3][2] * S.R[3][2])) * 1.001f;
    }
    float *const p = S.p[6];
    if ((S.fam & 7) == DC_STRIP_NC) {   /* rs P - SD_SMALL_PX w(centre) > 0: certainly not small; P: the longer of the x / y rows' parts across w's */
        float P = 0.0f;
        const float iw = ww > 0.0f ? 1.0f / ww : 0.0f;
        for (int i = 0; i < 2; i++) {
            const float *const A = G[i], dt = ((A[0] * W[0] + A[1] * W[1]) + A[2] * W[2]) * iw;
            const float x = A[0] - dt * W[0], y = A[1] - dt * W[1], q = A[2] - dt * W[2], l = (x * x + y * y) + q * q;
            if (l > P) P = l;
        }
        p[0] = -SD_SMALL_PX * W[0]; p[1] = -SD_SMALL_PX * W[1]; p[2] = -SD_SMALL_PX * W[2]; p[3] = root(P) * 0.999f;
        p[4] = -SD_SMALL_PX * (W[3] + S.e);
    } else { p[0] = p[1] = p[2] = p[3] = 0.0f; p[4] = 1.0f; }
    S.grid = grid; S.wk = win != NULL;
}
/* every strip of the batch within SD_SMALL_PX of its centre's projection (dc_vu1_native2.c nc_small: the same test) */
NI int small(const dc_nnmesh_pk_t *const t, const float *const grid) {
    float C[4];
    dc_nnmesh_sphere(C, t, grid);
    const float *const X = S.R[0], *const Y = S.R[1], *const W = S.R[3], r = C[3], rs = (float)t->rs * grid[3];
    const float c0 = ((X[0] * C[0] + X[1] * C[1]) + X[2] * C[2]) + X[3], c1 = ((Y[0] * C[0] + Y[1] * C[1]) + Y[2] * C[2]) + Y[3];
    const float c3 = ((W[0] * C[0] + W[1] * C[1]) + W[2] * C[2]) + W[3], l1 = r * (fabsf(W[0]) + fabsf(W[1]) + fabsf(W[2]));
    const float wmin = c3 - l1 * 1.0001f - fabsf(c3) * 0x1p-16f;
    if (!(wmin > 0.0f)) return 0;
    const float ax = X[0] * c3 - c0 * W[0], ay = X[1] * c3 - c0 * W[1], az = X[2] * c3 - c0 * W[2];
    const float bx = Y[0] * c3 - c1 * W[0], by = Y[1] * c3 - c1 * W[1], bz = Y[2] * c3 - c1 * W[2];
    const float ex = (ax * ax + ay * ay) + az * az, ey = (bx * bx + by * by) + bz * bz, e = ex > ey ? ex : ey, g = wmin + l1;
    const float l = SD_SMALL_PX * wmin * c3 * wmin;
    return ((rs * rs) * e) * (g * g) * 1.0201f < l * l;
}
/* no vertex of the batch beyond the clipper's window */
NI int inwin(const dc_nnmesh_pk_t *const t, const float *const grid) {
    float C[4];
    dc_nnmesh_sphere(C, t, grid);
    const float *const W = S.R[3], w = ((W[0] * C[0] + W[1] * C[1]) + W[2] * C[2]) + W[3];
    for (int i = 0; i < 2; i++) {
        const float *const X = S.R[i], x = ((X[0] * C[0] + X[1] * C[1]) + X[2] * C[2]) + X[3];
        if (!(GSW * 0.999f * w - fabsf(x - GSC * w) > S.gn[i] * C[3])) return 0;
    }
    return 1;
}
/* the bits of S.p's tests, first plane highest */
AI uint32_t tests(const dc_nnmesh_pk_t *const t) {
    const float *p = S.p[0];
    register float x __asm__("fr0") = (float)t->q[0], y __asm__("fr1") = (float)t->q[1], z __asm__("fr2") = (float)t->q[2], R __asm__("fr3") = (float)t->r;
    const float rs = (float)t->rs;
    uint32_t o = 0;
#define P "fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\tfmov.s @%[p]+,fr7\n\tfmov.s @%[p]+,fr8\n\t" \
          "fipr fv0,fv4\n\tfadd fr7,fr8\n\tfcmp/gt fr9,fr8\n\trotcl %[o]\n\t"
    __asm__("fldi0 fr9\n\t" P P P P P P "fmov %[rs],fr3\n\t" P : [p] "+r"(p), [o] "+r"(o), "+f"(R) : "f"(x), "f"(y), "f"(z), [rs] "f"(rs), "m"(S.p)
            : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "t");
#undef P
    return o;
}
/* The entries of a batch across the near plane or the clipper's window: a strip triangle inside both goes on with its strip, any other is
 * cut as the program's clipper cuts it (dc_vu1_native.c c_near_isect, c_xy_isect) and drawn as a strip of its own: first at w = S.lo, uv and
 * colour linear in space; then at the window's edges with s/w, t/w, 1/w and the COLOUR linear on the screen.  The colour matters: the GS shades
 * linearly on the screen, the PVR in perspective, so a colour ramp towards a vertex at the near plane covers the screen with that vertex's
 * colour unless the window cuts it first (tutorial ground: the dirt layer over the grass).  Returns the entries at d.  XMTRX = S.M */
typedef struct { float x, y, w, u, v; uint32_t c, e[6], o; } cv_t;   /* e: the entry's words 1-3, 6, 7 of a vertex in front (word 0: unused); o: window edges it is beyond */
typedef struct { float x, y, q, s, t; uint32_t c; } pv_t;            /* on the screen: s = u q, t = v q */
AI uint32_t beyond(const float x, const float y) {
    return (uint32_t)(x < S.g[0]) | (uint32_t)(x > S.g[1]) << 1 | (uint32_t)(y < S.g[2]) << 2 | (uint32_t)(y > S.g[3]) << 3;
}
AI uint32_t fogc(const float q) {
    float g = S.fog[0] + S.fog[1] * q;
    g = g < 0.0f ? 0.0f : g > 255.0f ? 255.0f : g;
    return (255u - (uint32_t)(int32_t)g) << 24 & S.k.fogmask;
}
AI void entry(cv_t *const o) {
    f32a *const f = (f32a *)o->e;
    const float q = 1.0f / o->w;
    f[1] = o->x * q; f[2] = o->y * q; f[3] = q;
    o->e[4] = (o->c & S.k.cm) | S.k.co; o->e[5] = fogc(q);
    o->o = beyond(f[1], f[2]);
}
AI uint32_t *put(uint32_t *const d, const cv_t *const a) {
    const u32a *const t = (const u32a *)&a->u;
    const uint32_t x = a->e[1], y = a->e[2], q = a->e[3], c = a->e[4], g = a->e[5], u = t[0], v = t[1];
    d[0] = 0xE0000000u; d[1] = x; d[2] = y; d[3] = q; d[4] = u; d[5] = v; d[6] = c; d[7] = g;
    return d + 8;
}
AI uint32_t *putp(uint32_t *const d, const pv_t *const a) {
    f32a *const f = (f32a *)d;
    const float w = 1.0f / a->q;
    d[0] = 0xE0000000u; f[1] = a->x; f[2] = a->y; f[3] = a->q; f[4] = a->s * w; f[5] = a->t * w;
    d[6] = (a->c & S.k.cm) | S.k.co; d[7] = fogc(a->q);
    return d + 8;
}
AI uint32_t mixc(const uint32_t a, const uint32_t b, const float u) {
    const uint32_t i = (uint32_t)(int32_t)(u * 256.0f);
    return (((a >> 8 & 0xFF00FFu) * (256 - i) + (b >> 8 & 0xFF00FFu) * i) & 0xFF00FF00u)
         | (((a & 0xFF00FFu) * (256 - i) + (b & 0xFF00FFu) * i) >> 8 & 0xFF00FFu);
}
NI uint32_t *cut(uint32_t *d, const cv_t *const T, const uint32_t f, const uint32_t rev) {   /* the triangle T; rev: drawn the other way round; f: its vertices in front */
    pv_t P[2][20], *a = P[0], *b = P[1];   /* an edge leaves at most in + 2 min(in, out) points: 4, 6, 9, 13, 19 over the four (a convex one: 8; rounding makes 9 and 10) */
    uint32_t n = 0, any = 0, all = 15;
    for (int i = 0; i < 3; i++) {
        const int j = i == 2 ? 0 : i + 1;
        const cv_t *A = &T[i], *B = &T[j];
        if (f >> i & 1) {
            const f32a *const e = (const f32a *)A->e;
            pv_t *const o = &a[n++];
            o->x = e[1]; o->y = e[2]; o->q = e[3]; o->s = A->u * e[3]; o->t = A->v * e[3]; o->c = A->c;
            any |= A->o; all &= A->o;
        }
        if ((f >> i ^ f >> j) & 1) {
            if (!(f >> i & 1)) { const cv_t *const h = A; A = B; B = h; }   /* (A in front: the same point for both triangles of an edge) */
            const float u = (A->w - S.lo) / (A->w - B->w), q = 1.0f / S.lo;
            pv_t *const o = &a[n++];
            o->x = (A->x + (B->x - A->x) * u) * q; o->y = (A->y + (B->y - A->y) * u) * q; o->q = q;
            o->s = (A->u + (B->u - A->u) * u) * q; o->t = (A->v + (B->v - A->v) * u) * q; o->c = mixc(A->c, B->c, u);
            const uint32_t w = beyond(o->x, o->y);
            any |= w; all &= w;
        }
    }
    if (all) return d;                                            /* beyond one edge */
    for (int k = 0; k < 4 && n >= 3; k++) {
        if (!(any >> k & 1)) continue;
        const float g = S.g[k], sg = k & 1 ? -1.0f : 1.0f;
        uint32_t m = 0;
        for (uint32_t i = 0; i < n; i++) {
            const pv_t *A = &a[i], *B = &a[i + 1 == n ? 0 : i + 1];
            float da = ((k & 2 ? A->y : A->x) - g) * sg, db = ((k & 2 ? B->y : B->x) - g) * sg;
            const int ia = da >= 0.0f, ib = db >= 0.0f;
            if (ia) b[m++] = *A;
            if (ia == ib) continue;
            if (!ia) { const pv_t *const h = A; A = B; B = h; const float t = da; da = db; db = t; }
            const float u = da / (da - db);
            pv_t *const o = &b[m++];
            o->x = A->x + (B->x - A->x) * u; o->y = A->y + (B->y - A->y) * u; o->q = A->q + (B->q - A->q) * u;
            o->s = A->s + (B->s - A->s) * u; o->t = A->t + (B->t - A->t) * u; o->c = mixc(A->c, B->c, u);
            if (k & 2) o->y = g; else o->x = g;
        }
        pv_t *const h = a; a = b; b = h; n = m;
    }
    if (n < 3) return d;
    /* the program's fan from the first point (other diagonals shade otherwise on the PVR), two triangles a strip */
    for (uint32_t i = 1; i + 1 < n; i += 2) {
        d = putp(d, &a[i]);
        d = rev ? putp(putp(d, &a[0]), &a[i + 1]) : putp(putp(d, &a[i + 1]), &a[0]);
        if (i + 2 < n) d = putp(d, &a[i + 2]);
        d[-8] = EOL;
    }
    return d;
}
NI uint32_t near_batch(uint32_t *d, const uint32_t *r, const uint32_t n, const uint32_t starts) {
    static cv_t V[DC_NM1_VMAX] __attribute__((aligned(32)));
    static uint32_t le[8 * DC_NM1_VMAX] __attribute__((aligned(32)));
    const uint32_t lit = S.fam & DC_STRIP_LIT, env = S.fam & DC_STRIP_ENV, sw = lit ? 6 : 5;
    if (lit) { light(r, le, n); dc_strip_xm(S.M); }
    const uint32_t *const d0 = d;
    const float lo = S.lo;
    /* the drawn area (2 pixels more; not known: the clipper's window) in XMTRX's units: a triangle with all three vertices beyond one of its
     * edges shows nothing, also one across the near plane (the edge's plane goes through the eye: no division) */
    const float kx = (S.g[1] - S.g[0]) * (0.5f / GSW), ky = (S.g[3] - S.g[2]) * (0.5f / GSW), ox = S.g[0] - (GSC - GSW) * kx, oy = S.g[2] - (GSC - GSW) * ky;
    const float x0 = S.wk ? (S.win[0] - 2.0f) * kx + ox : S.g[0], x1 = S.wk ? (S.win[1] + 2.0f) * kx + ox : S.g[1];
    const float y0 = S.wk ? (S.win[2] - 2.0f) * ky + oy : S.g[2], y1 = S.wk ? (S.win[3] + 2.0f) * ky + oy : S.g[3];
    uint32_t ft = 0, l = 0, g = 0, t = 0, b = 0;                  /* bit i: vertex i in front of the near plane; beyond the left, right, top, bottom edge */
    const uint32_t *q = r + sw * n;
    for (uint32_t i = n; i--;) {
        cv_t *const o = &V[i];
        q -= sw;
        const f32a *const p = (const f32a *)q;
        register float x __asm__("fr0") = p[1], y __asm__("fr1") = p[2], z __asm__("fr2") = p[3], w __asm__("fr3") = 1.0f;
        __asm__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w));
        o->x = x; o->y = y; o->w = w;
        ft = ft + ft + (uint32_t)(w > lo);
        l = l + l + (uint32_t)(x0 * w > x); g = g + g + (uint32_t)(x > x1 * w);
        t = t + t + (uint32_t)(y0 * w > y); b = b + b + (uint32_t)(y > y1 * w);
    }
#define ALL3(m) ((m) & (m) >> 1 & (m) >> 2)
    uint32_t dr = ~(ALL3(l) | ALL3(g) | ALL3(t) | ALL3(b)) & (ft | ft >> 1 | ft >> 2) & ((1u << (n - 2)) - 1u);     /* the triangles to draw, by first vertex */
#undef ALL3
    dr &= ~(starts >> 1 | starts >> 2);                           /* (over a strip start: none) */
    if (!dr) return 0;
    uint32_t in = 0;                                              /* in front and inside the clipper's window */
    for (uint32_t m = dr | dr << 1 | dr << 2, i = 0; m; m >>= 1, i++, r += sw) {
        if (!(m & 1)) continue;
        cv_t *const o = &V[i];
        o->u = (float)(int16_t)r[0] * S.k.ua + S.k.ub; o->v = (float)((int32_t)r[0] >> 16) * S.k.va + S.k.vb; o->c = r[4];
        if (lit) o->c = le[8 * i + 6];
        if (env) { const f32a *const e = (const f32a *)&le[8 * i]; o->u = e[4]; o->v = e[5]; }
        if (ft >> i & 1) { entry(o); in |= (uint32_t)!o->o << i; }
    }
    dr |= dr << 1 & dr >> 1 & (in & in >> 1 & in >> 2);           /* one left out between two drawn ones: the strip goes on */
    const uint32_t odd = S.cull != PVR_CULLING_SMALL;             /* a strip's odd triangles are wound the other way: kept so */
    uint32_t open = 0, s0 = 0;                                    /* vertices i, i + 1 are the open strip's last two; s0: the strip's first */
    for (uint32_t i = 0; i + 2 < n; i++) {
        if (starts >> (i + 1) & 3) { if (open) d[-8] = EOL; open = 0; s0 = starts >> (i + 1) & 1 ? i + 1 : i + 2; continue; }
        const uint32_t f = ft >> i & 7, swp = odd & (i - s0);
        if (!(dr >> i & 1)) { if (open) d[-8] = EOL; open = 0; continue; }
        if ((in >> i & 7) == 7) {
            if (!open) { if (swp) d = put(d, &V[i]); d = put(put(d, &V[i]), &V[i + 1]); open = 1; }
            d = put(d, &V[i + 2]);
            continue;
        }
        if (open) d[-8] = EOL;
        open = 0;
        d = cut(d, &V[i], f, swp & 1);
    }
    if (open) d[-8] = EOL;
    return (uint32_t)(d - d0) >> 3;
}
/* gs_pvr's zf (dc_vu1_ta.h) at depth word q: the GS z is A + B q on every vertex (the z row is A times the w row but for its last) */
NI float zf(const float q) {
    const float *const Z = S.R[2], *const W = S.R[3], a0 = fabsf(W[0]), a1 = fabsf(W[1]), a2 = fabsf(W[2]);
    const int j = a0 > a1 ? (a0 > a2 ? 0 : 2) : (a1 > a2 ? 1 : 2);
    const float A = Z[j] / W[j];
    return (float)(((int32_t)(A + (Z[3] - A * W[3]) * q) & 0xFFFFFF) >> 1) * 2.0f;
}
static int again;                       /* a run ended because its batch takes no more (after at least one packet): asked again for the others */
AI uint32_t strip_run(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2]) {
    const float *const grid = h->grid;
    const uint32_t lit = fam & DC_STRIP_LIT, nc = (fam & 7) == DC_STRIP_NC, key = lit ? fam | (uint32_t)h->fmt << 8 : fam, sw = lit ? 6 : 5;
    /* the programs' entries for the first batch and the later ones */
    const uint32_t first = nc ? 47 : lit ? 34 : 24, cont = !lit ? nc ? 93 : 96 : fam & DC_STRIP_ENV ? nc ? fam & DC_STRIP_ITOF ? 110 : 107 : 120 : (nc ? 96 : 110) + (fam & DC_STRIP_ITOF ? 2 : 0);
    /* the packet's GIF tags (dc_vu1.c nm_ht); the opening one's NLOOP asks for ROOM entries */
    enum { ROOM = NEAR_MAX + 3 * DC_NM1_VMAX };
    static const uint32_t rt[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, 0x300E4000u, 0x412u, 0 };
    const uint32_t pc = v->tpc & 0x7FF;
    int st = 0;                                                   /* != 0: no strip batch open yet */
    if (__builtin_expect(((pc != first) & (pc != cont)) | (uint32_t)(dc_vu1_ta_on == 0), 0)) { ST(dc_strip_stats.r_state++); return 0; }
    if ((STALE(v, key) || (S.ef && pc == first)) && !rows(v, key, pc)) { ST(dc_strip_stats.r_rows++); return 0; }
    const uint32_t la = lit ? SL.a : 0;                           /* (an entry's z is 0 there) */
    const uint32_t cull = S.cull != PVR_CULLING_SMALL;            /* its own TA batch, under a header with the culling */
    if (cull & (uint32_t)(dc_vu1_ta_sopen != 0)) dc_vu1_ta_close();
    if (dc_vu1_ta_sopen && dc_vu1n_run_room(rt) < ROOM) dc_vu1_ta_close();   /* no room, the chunk just full, another tag's batch: a new one
                                                                   * below, never the kernels (layers share a path) */
    if (!dc_vu1_ta_sopen) {
        if (!(st = gs_pvr_vu_state(rt))) { ST(dc_strip_stats.r_state++); return 0; }
        if (gs_pvr_vu_room(ROOM)) ST(dc_strip_stats.room++);
    }
    if (cull) gs_pvr_vu_cull(S.cull);
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    {
        float r[6] __attribute__((aligned(8)));
        const int w = gs_pvr_vu_window(rt, r);
        if (__builtin_expect((uint32_t)(S.grid != grid) | (uint32_t)(S.wk != w)
            | (w && ((r[0] != S.win[0]) | (r[1] != S.win[1]) | (r[2] != S.win[2]) | (r[3] != S.win[3]))), 0)) planes(grid, w ? r : NULL);
        S.qlo = 3.0e38f; S.qhi = -3.0e38f;
        if (w) { S.qlo = r[4]; S.qhi = r[5]; }
        if (S.orth) { S.qlo = 1.0e-30f; S.qhi = 3.0e38f; }        /* (no samples for the depth fit) */
        range();
    }
    const dc_nnmesh_pk_t *const t0 = t, *const te = t + nt;
    const uint32_t *p = *pp;
    uint32_t *d = k->d, *dend = k->dend, *last = !st && k->pre == 3 ? k->last : NULL;
    uint32_t nd = 0, ne = 0, nv = 0, am = 256, xm = 0;            /* am: the smallest alpha accepted; xm: XMTRX is ours */
    const uint32_t *lc = NULL;                                    /* the last drawn vertex's colour */
    for (; t < te; t++) {
        const uint32_t ns = t->ns, n = ns >> 26, z = t->z | la, *const pos = p;
        uint32_t near = 0, behind = 0;                            /* near: to be cut (near plane, clipper's window) */
        float w0 = 0.0f, w1 = 0.0f;                               /* (a: the sphere's nearest and farthest w) */
        const uint32_t o = tests(t), a = o & 6;
        if (__builtin_expect(o != 1, 0)) {
            if (a) {
                const float w = ((S.W[0] * (float)t->q[0] + S.W[1] * (float)t->q[1]) + S.W[2] * (float)t->q[2]) + S.W[3], e = (float)t->r * S.n + S.e;
                w0 = w - e; w1 = w + e;
                if (!(w1 < S.hi)) { ST(dc_strip_stats.r_far++); break; }
                behind = !(w0 > S.lo);
                if (behind) {
                    if (nc) { ST(dc_strip_stats.r_near++); break; }
                    if (w1 < S.lo) { p += sw * n; ST(dc_strip_stats.behind++); continue; }
                }
                if (o >> 3) { p += sw * n; ST(dc_strip_stats.out++); continue; }
                near = behind | (uint32_t)(w0 < S.gk * (float)t->r && !inwin(t, grid));
            } else if (o >> 3) { p += sw * n; ST(dc_strip_stats.out++); continue; }
            if (__builtin_expect(near & S.orth, 0)) { ST(dc_strip_stats.r_near++); break; }   /* (cut has the depth from w only) */
            if (!(o & 1) && !near && small(t, grid)) { p += sw * n; ST(dc_strip_stats.small++); continue; }
        }
        if (__builtin_expect(st | (int)(S.tgen ^ dc_vu1n_fb_gen), 0)) {
            if (st) {
                if (!dc_vu1n_run_open(ro, st)) { if (gs_pvr_vu_low(ROOM)) ST(dc_strip_stats.r_room++); else ST(dc_strip_stats.r_state++); break; }
                d = k->d; dend = k->dend;
            }
            if (S.tgen != dc_vu1n_fb_gen) consts(k);
        }
        if (__builtin_expect(a | (uint32_t)(z < am), 0)) {     /* a new alpha minimum, a depth outside the known range: gs_pvr's answer */
            k->npos = 0; k->ndraw = n - 2; k->amin = z;
            if (a) {                                              /* the sphere's two ends: on the same line as the vertices' samples */
                const float lo = 1.0f / w1, hi = 1.0f / (behind ? S.lo : w0);
                if ((lo < S.qlo) | (hi > S.qhi)) { k->npos = n; k->qlo = lo; k->qhi = hi; k->zlo = zf(lo); k->zhi = zf(hi); }
            }
            const uint32_t np = k->npos;
            if (last) { k->pre = 3; k->last = last; }
            if (!gs_pvr_vu_fuse_done(k, n)) { if (st) gs_pvr_vu_cancel(); ST(dc_strip_stats.r_done++); break; }
            if (z < am) am = z;
            if (np) { S.qlo = k->qlo; S.qhi = k->qhi; range(); }
        }
        if (last) last[0] = EOL;                                  /* (the strip the old path left open) */
        last = NULL;
        p += sw * n;
        nd++; nv += n;
        if (!xm | (lit != 0)) { xm = 1; dc_strip_xm(S.M); }
        if (__builtin_expect(near, 0)) {
            const uint32_t *w = aside;
            uint32_t left = 8 * near_batch(aside, pos, n, ns & 0x3FFFFFFu);
            if (S.at && left) ptab(aside, left >> 3);
            ST(dc_strip_stats.near++);
            ne += left >> 3;
            while (left) {
                uint32_t m = (uint32_t)(dend - d);
                if (m > left) m = left;
                memcpy(d, w, 4 * m);
                d += m; w += m; left -= m;
                if (left) { k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend; }
            }
        } else {
            uint32_t ss = (ns & 0x3FFFFFFu) | 1u << n;
            ne += n; lc = lit ? NULL : p - 1;
            if (__builtin_expect(d + 8 * n > dend, 0)) {          /* across the chunk's end: m entries, the rest in the next one */
                const uint32_t m = (uint32_t)(dend - d) >> 3;
                if (m) {
                    S.fn(&S.k, pos, d, (ss & ((1u << m) - 1u)) | 1u << m);
                    if (lit) { light(pos, d, m); dc_strip_xm(S.M); } else if (S.at) ptab(d, m);
                    if (S.od) zdep(pos, d, m, sw);
                    d += 8 * m;
                    if (!(ss >> m & 1)) d[-8] = 0xE0000000u;      /* (the strip goes on) */
                }
                k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend;
                S.fn(&S.k, pos + sw * m, d, ss >> m);
                if (lit) light(pos + sw * m, d, n - m); else if (S.at) ptab(d, n - m);
                if (S.od) zdep(pos + sw * m, d, n - m, sw);
                d += 8 * (n - m); near = 1;
            } else {
                S.fn(&S.k, pos, d, ss);
                if (lit) light(pos, d, n); else if (__builtin_expect(S.at != NULL, 0)) ptab(d, n);
                if (__builtin_expect(S.od, 0)) zdep(pos, d, n, sw);
                d += 8 * n;
            }
            *k->less += less(ss, n, k->vs);
        }
        if (__builtin_expect(near | (uint32_t)st, 0)) {           /* the lists' room again, the batch's first packet */
            k->d = d; dc_vu1_ta_sopen = 1; st = 0;
            if (dc_vu1n_run_room(rt) < ROOM) { t++; again = 1; break; }
            d = k->d; dend = k->dend;
        }
    }
    const uint32_t c = (uint32_t)(t - t0);
    if (nd) k->d = d;
    if (ne) {
        const uint32_t *const e = d - 8;
        uint32_t *const f = dc_vu1n_fb_last;                      /* the GS vertex registers at the batch's end */
        k->last = d - 8; k->pre = 3; k->nput += ne; k->ntri += nv - 2 * nd;
        const uint32_t cl = lc ? *lc : e[6];
        f[0] = e[4]; f[1] = e[5]; f[2] = S.orth ? 0x3F800000u : e[3]; f[3] = 0; f[4] = cl >> 17 & 127; f[5] = cl >> 9 & 127; f[6] = cl >> 1 & 127; f[7] = lit ? la : cl >> 25;
        f[8] = f[9] = f[10] = f[11] = 0;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
#ifndef DC_NOSTATS
        if (dc_vu1n_bfp.prog != dc_vu1_cur_prog) dc_vu1n_bf_flush();
        dc_vu1n_bfp.np += nd; dc_vu1n_bfp.tri += nv - 2 * nd;
#endif
    }
    if (!c) return 0;
    *pp = p;
    v->tops = top[(c - 1) & 1];
    v->tpc = cont;
    if ((fam & DC_STRIP_ENV) && nc && pc == first) memcpy(v->vf[28], &v->mem[1008], 64);
    if (!nc) {
        const float *const g = v->mem[506].f;
        v->vf[16][0] = g[0]; v->vf[16][1] = g[1]; v->vf[16][2] = g[2]; v->vf[16][3] = g[3];
        v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF; v->i = 255.0f;
    }
    ST(dc_strip_stats.runs++; dc_strip_stats.batches += c; dc_strip_stats.verts += nv; dc_strip_stats.entries += ne;
       if (lit) { dc_strip_stats.lruns++; dc_strip_stats.lbatches += c; dc_strip_stats.lverts += nv; });
    return c;
}
uint32_t dc_strip_run(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2]) {
    uint32_t c = 0;
    do {
        const uint32_t tb[2] = { top[c & 1], top[~c & 1] };
        again = 0;
        c += strip_run(v, fam, h, t + c, nt - c, pp, tb);
        if (S.cull != PVR_CULLING_SMALL) { dc_vu1_ta_close(); gs_pvr_vu_cull(PVR_CULLING_SMALL); }
    } while (__builtin_expect((again != 0) & (uint32_t)(c < nt), 0));
    return c;
}

/* ---- skinned ---- */
typedef struct {                        /* dc_skin_sh4.c: this order */
    float fa, fb, ua, ub, va, vb, qm, qh;
    uint32_t fogmask, x80; const float *mb; float w1; const float *lb, *rb, *L;
} dc_skin_k_t;
uint32_t dc_skin_p(const dc_skin_k_t *k, const dc_nm1_sk_t *rec, uint32_t *d, uint32_t n, uint32_t eol);
void dc_skin_n(const dc_skin_k_t *k, const dc_nm1_sk_t *rec, float *l, uint32_t n);
#define XF(x, y, z, w) __asm__("ftrv xmtrx,fv0" : "+f"(x), "+f"(y), "+f"(z), "+f"(w))
/* bone matrices (VU columns, lane 3 free): out[b] = m bone[b]; unit = 1: its 3 x 3 part without its scale, the fourth column m's.  0 = a bone that scales unevenly */
NI uint32_t bones(const float *const m, const float *b, float *o, uint32_t set, const int unit) {
    uint32_t ok = 1;
    dc_strip_xm(m);
    for (; set; set >>= 1, b += 16, o += 16) {
        if (!(set & 1)) continue;
        float s = 1.0f;
        if (unit) {
            const float a = (b[0] * b[0] + b[1] * b[1]) + b[2] * b[2], c = (b[4] * b[4] + b[5] * b[5]) + b[6] * b[6], e = (b[8] * b[8] + b[9] * b[9]) + b[10] * b[10];
            const float f = (b[0] * b[4] + b[1] * b[5]) + b[2] * b[6], g = (b[0] * b[8] + b[1] * b[9]) + b[2] * b[10], h = (b[4] * b[8] + b[5] * b[9]) + b[6] * b[10];
            const float t = 4.0e-3f * a;
            ok &= (fabsf(a - c) < t) & (fabsf(a - e) < t) & (fabsf(f) < t) & (fabsf(g) < t) & (fabsf(h) < t);
            s = 1.0f / root(a);
        }
        for (int j = 0; j < 4; j++) {
            register float x __asm__("fr0") = b[4 * j], y __asm__("fr1") = b[4 * j + 1], z __asm__("fr2") = b[4 * j + 2], w __asm__("fr3") = j == 3 ? 1.0f : 0.0f;
            if (unit) { if (j == 3) x = y = z = 0.0f; else { x *= s; y *= s; z *= s; } }
            XF(x, y, z, w);
            o[4 * j] = x; o[4 * j + 1] = y; o[4 * j + 2] = z; o[4 * j + 3] = w;
        }
    }
    return ok;
}
/* the second layer: E (n, 1) of the unit normals n for dc_skin_n, which gives 2 max(x, 0): lifted above 0, B takes it off again.  0 = a bone that scales unevenly */
static struct { float E[16], L[16], b[16 * 28], su, sv, ou, ov; } SE __attribute__((aligned(32)));
NI uint32_t env_rows(const dc_vu1_t *v, const dc_vu1_ta_t *const k, const float *const rb, const uint32_t set) {
    const dc_vq_t *const E = &v->mem[1012];
    float up[2];
    for (int i = 0; i < 2; i++) {
        const float l = root((E[0].f[i] * E[0].f[i] + E[1].f[i] * E[1].f[i]) + E[2].f[i] * E[2].f[i]) * 1.01f - E[3].f[i];
        up[i] = l > 0.0f ? l : 0.0f;
    }
    for (int j = 0; j < 4; j++) {
        SE.L[4 * j] = E[j].f[0] + (j == 3 ? up[0] : 0.0f); SE.L[4 * j + 1] = E[j].f[1] + (j == 3 ? up[1] : 0.0f);
        SE.L[4 * j + 2] = 0.0f; SE.L[4 * j + 3] = j == 3 ? 1.0f : 0.0f;
        for (int i = 0; i < 4; i++) SE.E[4 * j + i] = SE.L[4 * j + i] * (j < 3 ? 1.0f / 32767.0f : 1.0f);
    }
    SE.su = 0.5f * k->ua; SE.ou = k->ub - up[0] * k->ua; SE.sv = 0.5f * k->va; SE.ov = k->vb - up[1] * k->va;
    return bones(SE.E, rb, SE.b, set, 1);
}
AI uint32_t skin_run(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_sk_t *r) {
    enum { ROOM = 3 * DC_NM1_VMAX };
    static const uint32_t rt[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, 0x300E4000u, 0x412u, 0 };
    static float mb[28 * 16] __attribute__((aligned(32))), lb[28 * 16] __attribute__((aligned(32))), l[3 * DC_NM1_VMAX] __attribute__((aligned(32)));
    const uint32_t pc = v->tpc & 0x7FF, two = fam & DC_STRIP_ENV, first = two ? 2 : 33, one = (fam & 7) == DC_STRIP_SKIN1, cont = two ? (one ? 271 : 297) : one ? 170 : 196;
    int st = 0;
    if (((pc != first) & (pc != cont)) | (dc_vu1_ta_on == 0)) { ST(dc_strip_stats.r_state++); return 0; }
    if ((two || STALE(v, fam)) && !rows(v, fam, pc)) { ST(dc_strip_stats.r_rows++); return 0; }   /* (two layers: skin_env's constants) */
    const uint32_t cull = S.cull != PVR_CULLING_SMALL;
    if (cull & (uint32_t)(dc_vu1_ta_sopen != 0)) dc_vu1_ta_close();
    if (dc_vu1_ta_sopen && dc_vu1n_run_room(rt) < ROOM) dc_vu1_ta_close();   /* no room, the chunk just full, another tag's batch: a new one
                                                                   * below, never the kernels (layers share a path) */
    if (!dc_vu1_ta_sopen) {
        if (!(st = gs_pvr_vu_state(rt))) { ST(dc_strip_stats.r_state++); return 0; }
        if (gs_pvr_vu_room(ROOM)) ST(dc_strip_stats.room++);
    }
    if (cull) gs_pvr_vu_cull(S.cull);
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    float ql = 3.0e38f, qh = -3.0e38f;
    {
        float w[6] __attribute__((aligned(8)));
        if (gs_pvr_vu_window(rt, w)) { ql = w[4]; qh = w[5]; }
    }
    if (st && !dc_vu1n_run_open(ro, st)) { if (gs_pvr_vu_low(ROOM)) ST(dc_strip_stats.r_room++); else ST(dc_strip_stats.r_state++); return 0; }
    if (S.tgen != dc_vu1n_fb_gen) consts(k);
    dc_skin_k_t K = { S.k.fa, S.k.fb, 2.0f * S.k.ua, S.k.ub, 2.0f * S.k.va, S.k.vb, 0.0f, 0.0f, S.k.fogmask, S.k.x80, mb, 1.0f / 65535.0f, lb, v->mem[384].f, SL.L };
    bones(S.M, K.rb, mb, set, 0);
    {
        float L[16] __attribute__((aligned(8)));
        for (int i = 0; i < 16; i++) L[i] = i < 12 ? SL.L[i] * (1.0f / 32767.0f) : SL.L[i];
        if (!bones(L, K.rb, lb, set, 1)) K.lb = NULL;
    }
    dc_skin_k_t KE = K;
    if (fam & DC_STRIP_LAYER2) {
        KE.lb = env_rows(v, k, K.rb, set) ? SE.b : NULL; KE.L = SE.L;
    }
    const float lo = 1.0f / S.hi, hi = 1.0f / S.lo;
    const uint32_t co = k->rgbor | (uint32_t)k->alut[SL.a] << 24;
    uint32_t *d = k->d, *dend = k->dend, *last = !st && k->pre == 3 ? k->last : NULL;
    uint32_t i = 0, ne = 0, ask = 1;
    for (; i < nb; i++) {
        const uint32_t n = ns[i] >> 26, cross = d + 8 * n > dend;
        uint32_t *const o = cross ? aside : d;
        {
            const float a = ql > lo ? ql : lo, b = qh < hi ? qh : hi;
            K.qm = (a + b) * 0.5f; K.qh = (b - a) * 0.5f;         /* (nothing known: negative, every vertex is outside) */
        }
        dc_strip_xm(mb);
        ask |= dc_skin_p(&K, r, o, n, (ns[i] & 0x3FFFFFFu) | 1u << n);
        if (__builtin_expect(ask != 0, 0)) {                      /* beyond the planes: the library; the first batch, a new depth: gs_pvr's answer */
            const f32a *const q = (const f32a *)o + 3;
            float a = q[0], b = q[0];
            for (uint32_t j = 1; j < n; j++) { const float x = q[8 * j]; a = x < a ? x : a; b = x > b ? x : b; }
            if (!((a > lo) & (b < hi))) { ST(dc_strip_stats.r_near++); break; }
            k->npos = n; k->ndraw = n - 2; k->amin = SL.a; k->qlo = a; k->qhi = b; k->zlo = zf(a); k->zhi = zf(b);
            if (last) { k->pre = 3; k->last = last; }
            if (!gs_pvr_vu_fuse_done(k, n)) { ST(dc_strip_stats.r_done++); break; }
            ql = k->qlo; qh = k->qhi; ask = 0;
        }
        {   /* a vertex beyond the GS range (2048 pixels from the screen's corner): the library cuts it (g_gs_out's reason) */
            const uint32_t *q = o + 1;
            uint32_t far = 0;
            for (uint32_t j = n; j; j--, q += 8) far |= (0x45000000u - (q[0] & 0x7FFFFFFFu)) | (0x45000000u - (q[1] & 0x7FFFFFFFu));
            if (__builtin_expect(far >> 31, 0)) { ST(dc_strip_stats.r_near++); break; }
        }
        if (last) last[0] = EOL;
        last = NULL;
        if (fam & DC_STRIP_LAYER2) {
            dc_skin_n(&KE, r, l, n);
            const float su = SE.su, sv = SE.sv, ou = SE.ou, ov = SE.ov, *e = l;
            f32a *q = (f32a *)o + 4;
            for (uint32_t j = n; j; j--, q += 8, e += 3) { q[0] = e[0] * su + ou; q[1] = e[1] * sv + ov; }
        }
        dc_skin_n(&K, r, l, n);
        dc_skin_c(SL.C, l, o, n, co);
        r += n; ne += n;
        if (__builtin_expect(cross, 0)) {
            const uint32_t m = (uint32_t)(dend - d);
            memcpy(d, aside, 4 * m);
            k->d = d + m; d = gs_pvr_vu_grow(k); dend = k->dend;
            memcpy(d, aside + m, 4 * (8 * n - m)); d += 8 * n - m;
        } else d += 8 * n;
        *k->less += less((ns[i] & 0x3FFFFFFu) | 1u << n, n, k->vs);
        if (__builtin_expect(cross | (uint32_t)st, 0)) {
            k->d = d; dc_vu1_ta_sopen = 1; st = 0;
            if (dc_vu1n_run_room(rt) < ROOM) { i++; again = 1; break; }
            d = k->d; dend = k->dend;
        }
    }
    if (!i) { if (st) gs_pvr_vu_cancel(); return 0; }
    k->d = d;
    {
        const uint32_t *const e = d - 8;
        uint32_t *const f = dc_vu1n_fb_last;
        k->last = d - 8; k->pre = 3; k->nput += ne; k->ntri += ne - 2 * i;
        f[0] = e[4]; f[1] = e[5]; f[2] = e[3]; f[3] = 0; f[4] = e[6] >> 17 & 127; f[5] = e[6] >> 9 & 127; f[6] = e[6] >> 1 & 127; f[7] = SL.a;
        f[8] = f[9] = f[10] = f[11] = 0;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
    }
    v->tpc = cont;
    ST(dc_skin_stats.skruns++; dc_skin_stats.skbatches += i; dc_skin_stats.skverts += ne);
    return i;
}
NI uint32_t skin_all(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_sk_t *rec) {
    uint32_t c = 0;
    do {
        const uint32_t n = (again = 0, skin_run(v, fam, ns + c, nb - c, set, rec));
        if (S.cull != PVR_CULLING_SMALL) { dc_vu1_ta_close(); gs_pvr_vu_cull(PVR_CULLING_SMALL); }
        for (uint32_t i = 0; i < n; i++) rec += ns[c + i] >> 26;
        c += n;
    } while (__builtin_expect((again != 0) & (uint32_t)(c < nb), 0));
    return c;
}
/* 404d6534 / 4428160b (skinned, two / one bone, render state 3) send each batch twice: as 51e3322a / 3c86d23c do, then with uv = E (n, 1), E = mem[1012..1015], and other colour
 * factors and caps (mem[500], [501], [503] for [496], [497], [499]), each packet after its PRMODE (mem[504..505]; the second one's value is the
 * upper half of the first's).  Here all batches of the first layer, then all of the second: the first layer's vertex alpha is 1 (else not taken), so this
 * differs only behind translucent texels of a nearer batch, which show the first layer of the batch behind them without its second.  A batch only the first layer took is drawn again by the program, over the same pixels.  It reads every constant from memory for each batch */
NI void layer_regs(dc_vu1_t *v, const int two) {
    dc_vq_t *const m = v->mem;
    const float *const a = m[two ? 500 : 496].f, *const b = m[two ? 501 : 497].f;
    memcpy(v->vf[1], &m[508], 64); memcpy(v->vf[16], &m[506], 32); memcpy(v->vf[18], &m[two ? 503 : 499], 16);
    for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) v->vf[9 + j][i] = m[1020 + j].f[i] * (j < 3 ? a : b)[i];
    dc_vu1_kgen++;                                                /* VF1-4, 9-12, 16-18 are no longer the init's: dc_vu1n_init_same */
}
NI void layer(dc_vu1_t *v, const int two) {
    dc_vq_t *const m = v->mem;
    layer_regs(v, two);
    if (two) { m[222] = m[504]; m[223] = m[505]; m[223].u[0] = m[505].u[1]; }
    else m[221].u[0] = 0;
    dc_vu1n_xgkick(v, two ? 222 : 504);
}
NI uint32_t skin_env(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_sk_t *rec) {
    const dc_vq_t *const m = v->mem;
    const uint32_t pc = v->tpc;
    if ((dc_vu1_ta_on == 0) | (gs_pvr_vu_depth() == 0) | ((m[504].u[0] & 0x7FFF) != 1) | (m[504].u[2] != 0xE) | (m[505].u[2] != 0x1B)
        | (m[505].u[0] >> 6 & (uint32_t)!((m[1023].f[3] * m[497].f[3] >= 128.0f) & (m[499].f[2] >= 128.0f)))) {   /* one A+D, PRMODE; ABE with an alpha under 1; no depth test or write: the last one drawn is seen, so the order is the program's */
        ST(dc_strip_stats.r_state++); return 0;
    }
    /* what can refuse the second layer alone (q of E not 1, its lights) is asked before the first one is drawn: the program draws both again.  The geometry,
     * the target and the depth range are the first one's */
    layer_regs(v, 1);
    if (((m[1012].u[2] | m[1013].u[2] | m[1014].u[2]) << 1) | (m[1015].u[2] ^ 0x3F800000u) | (uint32_t)!lights(v)) { ST(dc_strip_stats.r_env++); return 0; }
    layer(v, 0);
    const uint32_t c = skin_all(v, fam, ns, nb, set, rec);
    if (!c) return 0;
    v->tpc = pc;
    layer(v, 1);
    const uint32_t c2 = skin_all(v, fam | DC_STRIP_LAYER2, ns, c, set, rec);
    ST(dc_strip_stats.half += c - c2);
    if (!c2) v->tpc = pc;
    return c2;
}
uint32_t dc_skin_run(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_sk_t *rec, const uint32_t top[2]) {
    const uint32_t c = fam & DC_STRIP_ENV ? skin_env(v, fam, ns, nb, set, rec) : skin_all(v, fam, ns, nb, set, rec);
    if (c) {
        const float *const g = v->mem[506].f;
        v->tops = top[(c - 1) & 1];
        v->vf[16][0] = g[0]; v->vf[16][1] = g[1]; v->vf[16][2] = g[2]; v->vf[16][3] = g[3];
        v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF; v->i = 255.0f;
    }
    return c;
}
#endif
void dc_strip_report(void) {
    const dc_strip_stats_t *const s = &dc_strip_stats;
    printf("strips: runs %lu, batches %lu, vertices %lu, entries %lu; not drawn: outside %lu, small %lu, behind %lu; near plane %lu; room made %lu; ended by: no room %lu, state %lu, "
           "rows %lu (back faces %lu, environment %lu), depth fit / alpha %lu, near %lu, far %lu; first layers without a second %lu\n", (unsigned long)s->runs, (unsigned long)s->batches,
           (unsigned long)s->verts, (unsigned long)s->entries, (unsigned long)s->out, (unsigned long)s->small, (unsigned long)s->behind,
           (unsigned long)s->near, (unsigned long)s->room, (unsigned long)s->r_room, (unsigned long)s->r_state, (unsigned long)s->r_rows, (unsigned long)s->r_cull, (unsigned long)s->r_env, (unsigned long)s->r_done,
           (unsigned long)s->r_near, (unsigned long)s->r_far, (unsigned long)s->half);
    printf("lit strips: runs %lu, batches %lu, vertices %lu\n", (unsigned long)s->lruns, (unsigned long)s->lbatches, (unsigned long)s->lverts);
    printf("skinned: runs %lu, batches %lu, vertices %lu\n", (unsigned long)dc_skin_stats.skruns, (unsigned long)dc_skin_stats.skbatches, (unsigned long)dc_skin_stats.skverts);
}
