/* Native strips: dc_strip.h.  The vertex loop: dc_strip_sh4.c. */
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "dc_strip.h"
#include "dc_nnmesh.h"
#include "dc_gspacket.h"
#include "dc_face.h"
#include "dc_sd.h"
#include "dc_vu1_ta.h"
#include "dc_strip_s.h"
#include "dc_ringflat.h"
#include "dc_quad.h"
#if defined(DC_VU_SH4)
#include <dc/pvr.h>
#include <sh4zam/shz_mem.h>
#include "../pvr/pvr_ta.h"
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
void dc_strip_f(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void dc_strip_n(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void dc_lit_f(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);   /* DC_NM1_LIT records, no colour */
void dc_lit_n(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);
void dc_lit_m(const uint32_t *m, const uint32_t *rec, uint32_t *d, const uint32_t *ends);   /* dc_lit_n with LK.v's words in place of the uv and the colour's pass */
void dc_strip_h(const dc_strip_k_t *k, const uint32_t *rec, uint32_t *d, const uint32_t *ends);   /* dc_strip_n, 16-bit u v */
void dc_strip_xm(const float *m);
void dc_lit_c(const float *C, const uint32_t *nrm, uint32_t *d, uint32_t n, uint32_t or_); /* dc_skin_sh4.c */
void dc_lit_e(const uint32_t *nrm, float *l, uint32_t n, uint32_t *d, const float *vrow);
void dc_skin_c(const float *C, const float *l, uint32_t *d, uint32_t n, uint32_t or_);
void dc_skin_uv(uint32_t *d, uint32_t n);
uint32_t dc_skin_rng(const uint32_t *x, uint32_t n, float *r);

static dc_rows_t rk[DC_TP_MAX + 1];                               /* the rows: a kept mesh each at most, and the present ones */
static const dc_rows_t *rkept;                                    /* the last kept mesh's */
dc_strip_s_t dc_strip_s = { .r = rk, .k.x80 = 0x80000000u, .tgen = ~0u, .wgen = 1, .win = { 1.0e30f, 1.0e30f, 1.0e30f, 1.0e30f }, .fns = { dc_strip_n, dc_strip_f } };
#define S dc_strip_s
#define SLACK 0x1p-17f
#define FMT_KEY(h) ((h)->fmt & ~(uint32_t)(DC_NM1_DIR | DC_NM1_BOX))   /* what the rows of a lit mesh depend on: not what stands at the packet's end */
#define KSLACK 0x1p-15f                  /* keep's: above what plain_rare's tests of the same batches make of it */
/* a cut batch: at most 24 triangles, a cut one (near plane and four window edges) at most a fan of 6 */
#define NEAR_MAX (12 * (DC_NM1_VMAX - 2))
/* The clipper's window (mem[731]: 2048 +- 2040 GS pixels; the GS has 0..4095).  No vertex beyond it may reach the TA: the CLX2 loses far
 * ones to its float range (dc_vu1_native.c g_gs_out). */
#define GSC 2048.0f
#define GSW 2040.0f
#define aside dc_vu1n_ivb                 /* the kernels' record buffer: idle here */

AI uint32_t fu(const float f) { union { float f; uint32_t u; } c; c.f = f; return c.u; }
#ifdef __sh__                             /* (as __wrap_sqrtf; a call of it for each normal: 360 an update in 0x43 by day) */
AI float root(float x) { __asm__("fabs %0\n\tfsqrt %0" : "+f"(x)); return x; }
AI float iroot(float x) { __asm__("fsrra %0" : "+f"(x)); return x; }      /* 1 / root(x), x > 0 */
#else
AI float root(const float x) { return __builtin_sqrtf(x); }
AI float iroot(const float x) { return 1.0f / root(x); }
#endif

/* the lit programs' light matrix (columns, lane 3: 0 0 0 1) and colour matrix, as dc_skin_n / dc_skin_c want them; 0 = other ones.
 * N, V: a rigid mesh's (dc_lit_c, dc_lit_e): L for the records' normals, the environment map's u in lane 3 and v */
static struct { float L[16], C[16], N[16], V[4]; uint32_t a; } SL __attribute__((aligned(32)));
/* a kept lit mesh's C, N, a and environment rows, by the place of its rows; SLr: the rows whose lights SL and S.E hold now (NULL: none's) */
typedef struct { float C[16], N[16], E[8]; uint32_t a, r_[7]; } __attribute__((aligned(32))) dc_tpl_t;
static dc_tpl_t lk[DC_TP_MAX + 1];
static const dc_rows_t *SLr;
static uint16_t SLn;                                              /* the number of the lights rows_more made last, never 0 (65,535 others between two records of one queue: no) */
/* SL.L, SL.C, SL.N, SL.a and S.E are rows_more's for the program with these records (key; 0: nobody's), from the constants of this generation but for the matrix at 508 (DC_KGEN_LIT), in this picture
 * (so that the 16 bits cannot come round): the next ring, or a mesh's next part under a new matrix, takes them as they are */
static struct { uint32_t key, gen, pic; } LS;
extern uint32_t gs_pvr_frame_no(void) __attribute__((weak));
extern __typeof__(gs_pvr_mesh_regs) gs_pvr_mesh_regs __attribute__((weak));   /* gs_pvr.c */
NI int lights(const dc_vu1_t *v, const int two) {           /* two: the second layer's factors and caps */
    const dc_vq_t *const m = v->mem;
    const float *const L = m[1016].f, *const c0 = m[1020].f, *const fc = m[two ? 500 : 496].f, *const fa = m[two ? 501 : 497].f;
    const float cap = m[two ? 503 : 499].f[1], capa = m[two ? 503 : 499].f[2];
    const u32a *const Lu = (const u32a *)L;
    LS.key = 0;
    uint32_t bad = (uint32_t)!(cap >= 128.0f) | (Lu[15] ^ 0x3F800000u), neg = 0;   /* (a byte over 127 is 255 on the PVR) */
#ifdef __sh__
    { register uint32_t z __asm__("r0") = 0; __asm__("movca.l %2,@%3\n\tmovca.l %2,@%4\n\tmovca.l %2,@%5\n\tmovca.l %2,@%6" : "=m"(SL.L), "=m"(SL.C) : "z"(z), "r"(SL.L), "r"(SL.L + 8), "r"(SL.C), "r"(SL.C + 8)); }
#endif
    {
        u32a *const l = (u32a *)SL.L;
        const float k0 = fc[0] * 0x1p23f, k1 = fc[1] * 0x1p23f, k2 = fc[2] * 0x1p23f, k3 = fc[3] * 0x1p23f;   /* (dc_skin_n doubles the lights; a power of two: the same bits as behind the product) */
        for (int j = 0; j < 16; j += 4) {
            const uint32_t a0 = Lu[j], a1 = Lu[j + 1], a2 = Lu[j + 2], a3 = Lu[j + 3];
            l[j] = a0; l[j + 1] = a1; l[j + 2] = a2; l[j + 3] = a3;
            if (j < 12) {
                bad |= a3 << 1;
                SL.C[j] = c0[j] * k0; SL.C[j + 1] = c0[j + 1] * k1; SL.C[j + 2] = c0[j + 2] * k2; SL.C[j + 3] = c0[j + 3] * k3;
            }
        }
    }
    SLr = NULL;
    float a = c0[15] * fa[3];
    SL.C[12] = c0[12] * fa[0] * 0x1p24f; SL.C[13] = c0[13] * fa[1] * 0x1p24f; SL.C[14] = c0[14] * fa[2] * 0x1p24f; SL.C[15] = a * 0x1p24f;
    const u32a *const c = (const u32a *)SL.C;
    bad |= (c[3] | c[7] | c[11]) << 1;
    for (int j = 0; j < 16; j += 4) neg |= c[j] | c[j + 1] | c[j + 2] | c[j + 3];
    if (neg >> 31) for (int j = 0; j < 16; j++) bad |= c[j] > 0x80000000u;   /* (negative, not -0: FTRC would not end at 0) */
    if (!(capa > a)) a = capa;
    SL.a = a > 0.0f ? (uint32_t)(int32_t)a : 0;
    return !bad && SL.a < 256;
}
AI float dot3(const float a, const float b, const float c, const float x, const float y, const float z) {
    register float a_ __asm__("fr0") = a, b_ __asm__("fr1") = b, c_ __asm__("fr2") = c, d_ __asm__("fr3") = 0.0f;
    register float x_ __asm__("fr4") = x, y_ __asm__("fr5") = y, z_ __asm__("fr6") = z, w_ __asm__("fr7") = 0.0f;
    __asm__("fipr fv0,fv4" : "+f"(w_) : "f"(a_), "f"(b_), "f"(c_), "f"(d_), "f"(x_), "f"(y_), "f"(z_));
    return w_;
}
AI float len3(const float a, const float b, const float c) {     /* within 2^-20 (FSRRA); 1e-15 of 0 */
    register float x __asm__("fr0") = a, y __asm__("fr1") = b, z __asm__("fr2") = c, w __asm__("fr3") = 1.0e-15f;
    __asm__("fipr fv0,fv0" : "+f"(w) : "f"(x), "f"(y), "f"(z));
    float i = w;
    __asm__("fsrra %0" : "+f"(i));
    return w * i;
}
/* rows' result is for another program or for constants that changed since: the generation (dc_vu1.c: UNPACKs to 218-220, 730-731, 1008-1023, an init with new
 * inputs), and the guard band qword, which the programs' later batches read from memory with no init */
#define STALE(v, k) (((S.r->gen ^ dc_vu1_kgen) | (S.r->fam ^ (k)) | (S.r->gz ^ (v)->mem[506].u[2]) | (S.r->gw ^ (v)->mem[506].u[3])) != 0)
/* the rows' next place: the present one, or behind it if that is a kept mesh's.  Its lines are taken without a read: every word of them is written */
AI dc_rows_t *rows_at(void) {
    dc_rows_t *r = S.r;
    if (dc_tp_n != 0 && r == rkept) S.r = r = r == rk + DC_TP_MAX ? rk : r + 1;
#ifdef __sh__
    register uint32_t z __asm__("r0") = 0;
    __asm__("movca.l %1,@%2\n\tmovca.l %1,@%3\n\tmovca.l %1,@%4\n\tmovca.l %1,@%5\n\tmovca.l %1,@%6" : "=m"(*r) : "z"(z), "r"(r->R[0]), "r"(r->R[2]), "r"(r->uv), "r"(&r->gen), "r"(r->en));
#endif
    return r;
}
/* rows' rest for a program that is not plain: lights, normals, environment map, a second layer's uv, w = 1 */
NI int rows_more(const dc_vu1_t *const v, dc_rows_t *const r, const uint32_t key, const float us) {
    const uint32_t fam = key & 0xFF, env = fam & DC_STRIP_ENV, skin = (fam & 7) >= DC_STRIP_SKIN2, lit = skin ? 0 : fam & DC_STRIP_LIT;
    const dc_vq_t *const m = v->mem;
    if (skin && (fam & 7) < DC_STRIP_SKINC2 && !lights(v, fam & DC_STRIP_LAYER2)) return 0;
    if (skin && (fam & DC_STRIP_SKENV) && (((m[1008].u[2] | m[1009].u[2] | m[1010].u[2]) << 1) | (m[1011].u[2] ^ 0x3F800000u))) { ST(dc_strip_stats.r_env++); return 0; }   /* (as below: q = 1) */
    if ((fam & (DC_STRIP_LAYER2 | DC_STRIP_ENV)) == DC_STRIP_LAYER2) {           /* M (s, t, 1, 1) */
        const float *const e = m[1012].f;
        r->uv[0] = e[0] * us; r->uv[1] = e[8] + e[12]; r->uv[2] = e[5] * us; r->uv[3] = e[9] + e[13]; r->xu = e[4] * (skin ? 2.0f * us : us); r->xv = e[1] * (skin ? 2.0f * us : us);   /* (turn: the records' units) */
    }
    const uint32_t pic = lit && gs_pvr_frame_no ? gs_pvr_frame_no() : 0;
    if (lit && ((LS.key ^ key) | ((LS.gen ^ dc_vu1_kgen) & DC_KGEN_LIT) | (LS.pic ^ pic) | (uint32_t)(gs_pvr_frame_no == NULL))) {
        if (!lights(v, fam & DC_STRIP_LAYER2)) return 0;
        const float ns = fam & DC_STRIP_ITOF ? 1.0f / 4096.0f : 1.0f / 32767.0f;
        for (int i = 0; i < 16; i++) SL.N[i] = i < 12 ? SL.L[i] * ns : SL.L[i];
        if (env) {                      /* s = E0 (n, 1), t = E1 (n, 1); q = 1 for every normal or it is no plain uv */
            const dc_vq_t *const q = &m[fam & DC_STRIP_LAYER2 ? 1012 : 1008]; const uint32_t *const E = q->u; const float *const e = q->f;
            if (((E[2] | E[6] | E[10]) << 1) | (E[14] ^ 0x3F800000u)) { ST(dc_strip_stats.r_env++); return 0; }
            for (int j = 0; j < 4; j++) { const float x = j < 3 ? ns : 1.0f; S.E[0][j] = e[4 * j] * x; S.E[1][j] = e[4 * j + 1] * x; }
        }
        LS.key = key; LS.gen = dc_vu1_kgen; LS.pic = pic;
        if (!++SLn) SLn = 1;
    }
    if (lit) SLr = r;                                             /* (made now, or the last made: they are this program's) */
    if (r->orth) {
        if ((r->R[3][3] != 1.0f) | !(r->hi > 1.0f) | !(r->lo < 1.0f) | skin) return 0;
        r->lo = 0.5f; r->hi = 2.0f;     /* (the program's limits are a hair off the 1) */
    }
    return 1;
}
/* the matrix f (columns) by the GS scale k[0..2] and offset k[4..6] into rows */
AI void rows_mul(float (*const R)[4], const float *f, const float *k, const uint32_t nc) {
    const float sx = k[0], sy = k[1], sz = k[2], ox = k[4], oy = k[5], oz = k[6];
#ifdef __sh__
    if (!nc) {                                                    /* last column first */
        float *x = R[1], *y = R[2], *z = R[3], *w = R[3] + 4;
        uint32_t n = 4;
        f += 12;
        __asm__("1:\tfmov.s @%[f]+,fr0\n\tdt %[n]\n\tfmov.s @%[f]+,fr10\n\tfmov %[ox],fr1\n\tfmov.s @%[f]+,fr11\n\tfmov %[oy],fr2\n\tfmov.s @%[f]+,fr3\n\tfmul fr3,fr1\n\tadd #-32,%[f]\n\tfmul fr3,fr2\n\t"
                "fmac fr0,%[sx],fr1\n\tfmov fr10,fr0\n\tfmov.s fr3,@-%[w]\n\tfmul %[oz],fr3\n\tfmac fr0,%[sy],fr2\n\tfmov fr11,fr0\n\tfmov.s fr1,@-%[x]\n\tfmac fr0,%[sz],fr3\n\tfmov.s fr2,@-%[y]\n\tbf.s 1b\n\tfmov.s fr3,@-%[z]"
                : [f] "+r"(f), [n] "+r"(n), [x] "+r"(x), [y] "+r"(y), [z] "+r"(z), [w] "+r"(w), "=m"(*(float (*)[16])(void *)R) : [sx] "f"(sx), [sy] "f"(sy), [sz] "f"(sz), [ox] "f"(ox), [oy] "f"(oy), [oz] "f"(oz), "m"(*(const float (*)[16])(f - 12))
                : "fr0", "fr1", "fr2", "fr3", "fr10", "fr11", "t");
        return;
    }
#endif
    for (int j = 0; j < 4; j++, f += 4) {
        const float w = f[3];
        float a = f[0] * sx, b = f[1] * sy, c = f[2] * sz, d = ox * w, e = oy * w, g = oz * w;
        if (nc) __asm__("" : "+f"(a), "+f"(b), "+f"(c), "+f"(d), "+f"(e), "+f"(g));   /* that init multiplies and adds apart (no FMAC): its bits, so that vertices compare equal */
        R[0][j] = a + d; R[1][j] = b + e; R[2][j] = c + g; R[3][j] = w;
    }
}
/* the constants of the program, from VU memory (the registers its init makes of them may not be there: dc_vu1.h dc_vu1_noted): rows, uv, fog, near
 * limit; 0 = not a state this path draws */
NI int rows(const dc_vu1_t *v, const uint32_t key) {
    const uint32_t fam = key & 0xFF, skin = (fam & 7) >= DC_STRIP_SKIN2, lit = skin ? 0 : fam & DC_STRIP_LIT, nc = (fam & 7) == DC_STRIP_NC || (skin && (fam & DC_STRIP_SKNC));
    const float us = lit && (key >> 8 & DC_NM1_UV11) ? 1.0f / 2048.0f : 1.0f / 4096.0f;
    const dc_vq_t *const m = v->mem;
    __builtin_prefetch(&m[730]); __builtin_prefetch(&m[218]);
    dc_rows_t *const r = rows_at();
    S.tgen = ~0u; S.grid = NULL; S.mr = NULL;
    r->gen = dc_vu1_kgen; r->gz = m[506].u[2]; r->gw = m[506].u[3]; r->fam = 0; r->cull = PVR_CULLING_SMALL;
    r->xu = r->xv = 0.0f; r->wok = 0; r->lid = 0;
    if (dc_vu1_cnew && !(skin && (fam & (DC_STRIP_ENV | DC_STRIP_TWO)))) return 0;   /* (two layers: the program loads them for each batch) */
    rows_mul(r->R, m[508].f, m[730].f, nc);
    const float *const f24 = m[218].f, *const f25 = m[219].f;
    r->fa = (128.0f - f24[3]) * 16777216.0f - 4096.0f; r->fb = f25[3] * -16777216.0f;
    r->orth = !((fu(r->R[3][0]) | fu(r->R[3][1]) | fu(r->R[3][2])) << 1);       /* w constant: the depth is in Z, not in 1 / w (gs_pvr.c VU_ORTHO) */
    if (nc) {
        r->uv[0] = r->uv[2] = us; r->uv[1] = r->uv[3] = 0.0f;
        r->lo = 1.0e-6f; r->hi = 3.0e38f;
    } else {
        if (r->gz << 1) r->cull = r->gz >> 31 ? PVR_CULLING_CW : PVR_CULLING_CCW;   /* the program drops a strip's first triangle when its cross product times -VF16.z is positive */
        if ((m[730].u[3] ^ 0x3F800000u) | (uint32_t)(!skin & ((m[220].u[0] & m[221].u[0] & 0xFFFF) == 0))) return 0;
        r->uv[0] = f25[0] * us; r->uv[1] = f24[0]; r->uv[2] = f25[1] * us; r->uv[3] = f24[1];
        const float lo = m[506].f[3], hi = m[507].f[3];
        r->lo = lo; r->hi = hi;
        if (!((lo > 1.0e-6f) & (hi > lo))) return 0;
    }
    if (((key & ~7u) | (uint32_t)skin | r->orth) != 0 && !rows_more(v, r, key, us)) return 0;
    r->fam = key;
    return 1;
}
/* dc_near_m's constants, made with S.g when a batch needs them and the open batch's constants (tgen), the rows on them (consts) or the drawn area (ok) are others.  E: position x y z 1 to the way inside the drawn area's edges x0 x1 y0 y1, times w (2 pixels more; not
 * known: the clipper's window): a triangle with all three vertices beyond one of them shows nothing, also one across the near plane (the edge's plane goes through the
 * eye: no division).  c: the w row, S.ln.  m: the clipper's window's middle and half its size; r2: x x + y y below this lies inside it (0: the middle of the target does not); all: the drawn area is not inside it, or not known */
static struct { float E[16], c[5], m[4], r2, iln; uint32_t all, ok, tgen, o[3]; const uint32_t *r; } NQ __attribute__((aligned(32)));   /* o: dc_near_m's answer for the batch at r (near_look; NULL: none) */
NI void range(void) {                   /* planes 4, 5: from the depth range known so far */
    const float a = S.r->orth ? 0.0f : S.qhi > 1.0f / TA_FAR_W ? TA_FAR_W : S.qhi > 0.0f ? 1.0f / S.qhi : 3.0e38f, b = S.qlo < 1.0e38f ? 1.0f / S.qlo : 0.0f;
    const float lo = a > S.r->lo ? a : S.r->lo, hi = b < S.r->hi ? b : S.r->hi;
    S.p[4][4] = -(lo - S.G[2][3] + S.e); S.p[5][4] = -(S.G[2][3] - hi + S.e);
}
/* One mesh drawn many times with one rotation (the rings: a matrix each, that differs in the position only): what light() makes of its records, colour
 * and environment map u v, is the same each time.  key: all it is made of but the records: SL.N, SL.V, SL.C, the alpha word, the picture's number (a model may
 * be loaded over another between two).  on: this mesh has the constants of the lit mesh before it, so its results are kept, or there: ok, a bit a
 * vertex, by the record's place from base on (a mesh's records lie one behind the other; another mesh with these constants moves base). */
#define LK_N 128u
static struct { uint32_t key[38], on, ok[LK_N / 32]; const uint32_t *base; uint32_t v[LK_N][3]; } LK __attribute__((aligned(32)));
/* the bits i to i + n - 1 (n > 0, i + n <= LK_N) by words, not one by one: all set?; set them */
#define LK_LO(i) (~0u << ((i) & 31))
#define LK_HI(i, n) (~0u >> (31 - (((i) + (n) - 1) & 31)))
AI uint32_t lk_has(const uint32_t i, const uint32_t n) {
    uint32_t a = i >> 5, x = LK_LO(i); const uint32_t b = (i + n - 1) >> 5;
    for (; a != b; a++, x = ~0u) if (x & ~LK.ok[a]) return 0;
    return !(x & LK_HI(i, n) & ~LK.ok[b]);
}
AI void lk_set(const uint32_t i, const uint32_t n) {
    uint32_t a = i >> 5, x = LK_LO(i); const uint32_t b = (i + n - 1) >> 5;
    for (; a != b; a++, x = ~0u) LK.ok[a] |= x;
    LK.ok[b] |= x & LK_HI(i, n);
}
NI void lk_key(void) {
    uint32_t x = LK.key[36] ^ S.k.co, f = gs_pvr_frame_no ? gs_pvr_frame_no() : 0;
    x |= LK.key[37] ^ f;
    LK.key[36] = S.k.co; LK.key[37] = f;
    const uint32_t *const n = (const uint32_t *)(const void *)SL.N, *const c = (const uint32_t *)(const void *)SL.C;
    uint32_t *const k = LK.key;
    for (int i = 0; i < 20; i++) { x |= k[i] ^ n[i]; k[i] = n[i]; }       /* (N and V) */
    for (int i = 0; i < 16; i++) { x |= k[20 + i] ^ c[i]; k[20 + i] = c[i]; }
    LK.on = !x && gs_pvr_frame_no && !((fu(S.yu) | fu(S.yv)) << 1);
    if (x) LK.base = NULL;
}
/* a lit mesh's part of the constants: one alpha for the mesh (the colour words are dc_skin_c's), the environment map's rows, the second layer's turn, light()'s kept results, the loop.
 * All that is left to do where gs_pvr_vu_run_open has opened the batch */
NI void lit_k(const dc_vu1_ta_t *const k) {
    S.at = NULL;
    S.yu = S.r->xu * k->ua; S.yv = S.r->xv * k->va;
    S.k.cm = 0x00FFFFFFu; S.k.co = k->rgbor | (uint32_t)k->alut[SL.a] << 24;
    LK.on = 0;
    if (S.r->fam & DC_STRIP_ENV) {
        for (int j = 0; j < 4; j++) {
            SL.N[4 * j + 3] = S.E[0][j] * k->ua + (j == 3 ? k->ub : 0.0f); SL.V[j] = S.E[1][j] * k->va + (j == 3 ? k->vb : 0.0f);
        }
        if ((S.r->fam & 7) < DC_STRIP_SKIN2) lk_key();
    }
    S.fn = k->fogmask ? dc_lit_f : dc_lit_n;
}
/* the open batch's conversion constants (dc_vu1n_fb_gen's) on the rows */
NI void consts(const dc_vu1_ta_t *const k) {
    float *const M = S.M;
    __builtin_prefetch(&k->va);
#ifdef __sh__
    { register uint32_t z __asm__("r0") = 0; __asm__("movca.l %2,@%3\n\tmovca.l %2,@%4\n\tmovca.l %2,@%5" : "=m"(S.M), "=m"(*(float (*)[8])(void *)&S.k) : "z"(z), "r"(M), "r"(M + 8), "r"(M + 16)); }   /* M and k up to co: written whole below */
#endif
    __builtin_prefetch(&k->rgbor);
    const float zi = k->zf == 1.0f ? 1.0f : 1.0f / k->zf;
    const float kx = 16.0f * k->kx, ox = -(k->ofx + 0.5f) * k->kx, ky = 16.0f * k->ky, oy = -(k->ofy + 0.5f) * k->ky;   /* (0.5: the GS value's cut to 1/16) */
    for (int j = 0; j < 4; j++) {
        const float w = S.r->R[3][j];
        M[4 * j] = S.r->R[0][j] * kx + ox * w; M[4 * j + 1] = S.r->R[1][j] * ky + oy * w; M[4 * j + 2] = S.r->R[2][j]; M[4 * j + 3] = w;
    }
    if (__builtin_expect(zi != 1.0f, 0)) for (int j = 0; j < 16; j++) M[j] *= zi;
    S.zi = zi; S.zf = k->zf; S.ln = S.r->lo * zi;
    dc_strip_k_t *const c = &S.k;
    c->ua = S.r->uv[0] * k->ua; c->ub = S.r->uv[1] * k->ua + k->ub; c->va = S.r->uv[2] * k->va; c->vb = S.r->uv[3] * k->va + k->vb;
    c->fa = S.r->fa; c->fb = S.r->fb * zi;
    S.at = NULL; S.u16 = 0;
    S.oq = (k->mode != 0) & (k->flat == 0); S.od = S.r->orth & ((S.oq ^ 1) | (uint32_t)(k->zadd == 0.0f)); S.zs = k->zsub; S.zm = k->zmul; S.za = k->zadd;   /* (zadd: no depth fit, 1 / w then) */
    c->fogmask = k->fogmask;
    if (S.r->fam & DC_STRIP_LIT) lit_k(k);
    else {
        if (k->alut == k->c8) { c->cm = ~0u; c->co = k->rgbor; }
        else if (k->alut[0] != k->alut[255]) { c->cm = ~0u; c->co = k->rgbor; S.at = k->alut; }   /* gs_pvr.c alut_p */
        else { c->cm = 0x00FFFFFFu; c->co = k->rgbor | (uint32_t)k->alut[0] << 24; }
        LK.on = 0; S.yu = S.r->xu * k->ua; S.yv = S.r->xv * k->va;
        S.fn = k->fogmask ? dc_strip_f : dc_strip_n;
    }
    S.tgen = dc_vu1n_fb_gen; S.mr = NULL;
    NQ.ok = 0;
}
/* a second layer's uv matrix that is not only scale and offset: the rest of it for n records of sw words, the raw uv in the first */
NI void turn(const uint32_t *r, const uint32_t sw, uint32_t *const d, uint32_t n) {
    f32a *q = (f32a *)d + 4;
    const float a = S.yu, b = S.yv;
    for (; n; n--, r += sw, q += 8) { const int32_t w = (int32_t)*r; q[0] += a * (float)(w >> 16); q[1] += b * (float)(int16_t)w; }
}
/* A colour matrix without light columns (a model the scene does not light: Gaia 1): every normal has the colour of its constant column.  flat_word: that one, as dc_skin_lc and dc_lit_c make it */
AI uint32_t flat(const float *const C) {
    const u32a *const c = (const u32a *)C;
    return ((c[0] | c[1] | c[2] | c[4] | c[5] | c[6] | c[8] | c[9] | c[10]) << 1) == 0;
}
AI uint32_t flat_lane(const float x) { return x >= 0x1p31f ? 0x7FFFFFFFu : (uint32_t)(int32_t)x; }
AI uint32_t flat_word(const float *const C, const uint32_t co) {
    return (flat_lane(C[12]) >> 7 & 0xFF0000u) | (flat_lane(C[13]) >> 15 & 0xFF00u) | flat_lane(C[14]) >> 23 | co;
}
/* w into n entries of sw words */
AI void fill(uint32_t *d, uint32_t n, const uint32_t sw, const uint32_t w) { do { *d = w; d += sw; } while (--n); }
/* n DC_NM1_LIT records' colours (and the environment map's u v) into the entries at d; with the environment map LIGHT_MAX at most: their lights and the records stay in the cache together, LK_N holds them */
#define LIGHT_MAX 64u
NI void light(const uint32_t *const rec, uint32_t *const d, const uint32_t n) {
    static float l[3 * (LIGHT_MAX + 2)] __attribute__((aligned(32)));     /* (dc_skin_c reads 6 floats past the last) */
    uint32_t i = 0, *q = NULL;
    if (LK.on) {
        i = (uint32_t)((uintptr_t)rec - (uintptr_t)LK.base) / 24;
        if (!LK.base || i + n > LK_N || LK.base + 6 * i != rec) { LK.base = rec; i = 0; memset(LK.ok, 0, sizeof LK.ok); }
        q = LK.v[i];
        if (lk_has(i, n)) {
            uint32_t *e = d, m = n;
            do { const uint32_t a = q[0], b = q[1], c = q[2]; q += 3; e[4] = a; e[5] = b; e[6] = c; e += 8; } while (--m);
            return;
        }
    }
    if (!(S.r->fam & DC_STRIP_ENV) && flat(SL.C)) {
        ST(dc_strip_stats.lflat += n);
        fill(d + 6, n, 8, flat_word(SL.C, S.k.co));
        if (__builtin_expect((S.yu != 0.0f) | (S.yv != 0.0f), 0)) turn(rec, 6, d, n);
        return;                                                   /* (no q: LK is on with an environment map only) */
    }
    dc_strip_xm(SL.N);
    if (S.r->fam & DC_STRIP_ENV) { dc_lit_e(rec + 4, l, n, d, SL.V); dc_skin_c(SL.C, l, d, n, S.k.co); }
    else dc_lit_c(SL.C, rec + 4, d, n, S.k.co);
    if (__builtin_expect((S.yu != 0.0f) | (S.yv != 0.0f), 0)) turn(rec, 6, d, n);
    if (q) for (uint32_t v = i, *e = d; v != i + n; v++, q += 3, e += 8) { q[0] = e[4]; q[1] = e[5]; q[2] = e[6]; }
    if (q) lk_set(i, n);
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
/* one batch, or a part of one: ss = strip starts | 1 << entries */
AI void strip1(const uint32_t *const r, uint32_t *const d, const uint32_t ss) { const uint32_t e[2] = { ss >> 1, 0 }; S.fn(&S.k, r, d, e); }
/* the punch-through list: its alpha (the GS alpha + 128 - the test's reference) in n written entries; the records hold min(255, 2 alpha) */
NI void ptab(uint32_t *d, uint32_t n) {
    uint8_t *a = (uint8_t *)d + 27;
    const uint8_t *const t = S.at;
    do { *a = t[(*a + 1u) >> 1]; a += 32; } while (--n);
}
AI void uv_pack(uint32_t *d, uint32_t n) {
#if defined(__sh__)
    dc_skin_uv(d, n); return;
#endif
    do { const uint32_t u = d[4] + 0x8000u, w = d[5] + 0x8000u; d[4] = (u & 0xFFFF0000u) | w >> 16; d += 8; } while (--n);
}
/* what n entries still in the cache get behind the loops: the punch-through list's alpha, 16-bit u v */
#define POST __builtin_expect((uint32_t)(S.at != NULL) | S.u16, 0)
NI void post(uint32_t *const d, const uint32_t n) { if (S.at) ptab(d, n); if (S.u16) uv_pack(d, n); }
/* before a run on h is opened: what gs_pvr_vu_run_open asks of its u v (4095 is that or more, 0 an older converter's: not known) */
AI void uv_max(const dc_nm1_t *const h, const uint32_t fam) {
    S.um = 3.0e38f;
    if (__builtin_expect(gs_pvr_uv_next != 0, 0) && !(fam & DC_STRIP_ENV)) {
        const dc_nm1_all_t *const m = dc_nm1_all(h);
        const uint32_t a = m->umax, b = m->vmax, f = (fam & DC_STRIP_LIT) && (h->fmt & DC_NM1_UV11) ? 8 : 16;
        if ((a - 1 < 4094) & (b - 1 < 4094)) { S.um = (float)(int32_t)(a * f); S.vm = (float)(int32_t)(b * f); }
    }
}
/* orthographic: 1 / w is 1 on every vertex, the depth of n written entries from the GS Z as gs_pvr.c converts it (PF_BODY "2D"; oq: 1 stays 1) */
NI __attribute__((optimize("O2"))) void zdep(const uint32_t *rec, uint32_t *d, uint32_t n, const uint32_t sw) {
    const float *const Z = S.r->R[2];
    const float z0 = Z[0], z1 = Z[1], z2 = Z[2], z3 = Z[3], zs = S.zs, zm = S.zm, za = S.za, zf = S.zf, least = 1.0e-8f;   /* (not from memory again after each store) */
    const uint32_t oq = S.oq;
    do {
        const f32a *const p = (const f32a *)rec;
        const float z = ((z0 * p[1] + z1 * p[2]) + z2 * p[3]) + z3;
        float q = (float)(((int32_t)z & 0xFFFFFF) >> 1);
        rec += sw; d += 8;
        q = ((q + q) - zs) * zm + za;
        if (__builtin_expect(oq, 0) && q > 0.99f && q < 1.01f) q = 1.0f;
        if (__builtin_expect(!(q > least), 0)) q = least;
        ((f32a *)d)[-5] = q * zf;
    } while (--n);
}
/* the spheres' tests: the grid's and the drawn area's (win: x0 x1 y0 y1 in GS pixels, NULL = not known: no edge test).  dc_near_p
 * (dc_strip_near_sh4.c): S.G, S.mg and the four edges */
float dc_near_p(const float *grid, const float *R, const float *ek, float *G);
NI void edges(const float *const win) {                          /* another drawn area */
    static const float k[3] = { 65536.0f, 4096.0f, SLACK };
    for (int i = 0; i < 3; i++) S.ek[i] = k[i];
    NQ.ok = 0;
    for (int i = 0; i < 4; i++) {
        /* not beyond this edge: at least -2 r |p| inside it everywhere; the window's edge is (its distance) w further out */
        const float far = GSW + (i & 1 ? GSC - win[i] : win[i] - GSC);
        float *const f = &S.ek[3 + 4 * i];
        f[0] = S.win[i] = win[i]; f[1] = 1.0e-15f; f[2] = -1.0001f; f[3] = far > 1.0f ? -2.01f / far : -1.0e30f;
    }
}
NI void planes(const float *const grid, const float *const win) {
    static const float none[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    const float *const w = win ? win : none;
    if (__builtin_expect((w[0] != S.win[0]) | (w[1] != S.win[1]) | (w[2] != S.win[2]) | (w[3] != S.win[3]), 0)) edges(w);
    float gk = dc_near_p(grid, S.r->R[0], S.ek, S.G[0]), *p = S.p[4];
    if (__builtin_expect(!win, 0)) {
        gk = 1.0e30f;
        for (int i = 0; i < 4; i++) { float *const q = S.p[i]; q[0] = q[1] = q[2] = q[3] = 0.0f; q[4] = 1.0f; }
    }
    const float W0 = S.G[2][0], W1 = S.G[2][1], W2 = S.G[2][2], wl = len3(W0, W1, W2) * 1.0001f;
    S.gk = gk; S.n = wl; S.e = S.mg[2] * SLACK; S.gnok = 0; S.grid = grid; S.wk = win != NULL;
    p[0] = -W0; p[1] = -W1; p[2] = -W2; p[3] = wl + gk; p += 5;   /* (their [4]: range) */
    p[0] = W0; p[1] = W1; p[2] = W2; p[3] = wl; p += 5;
    if ((S.r->fam & 7) == DC_STRIP_NC) {   /* rs P - SD_SMALL_PX w(centre) > 0: certainly not small; P: the longer of the x / y rows' parts across w's */
        const float ww = dot3(W0, W1, W2, W0, W1, W2), iw = ww > 0.0f ? 1.0f / ww : 0.0f;
        float P = 0.0f;
        for (const float *A = S.G[0]; A != S.G[2]; A += 4) {
            const float a = A[0], b = A[1], c = A[2], dt = dot3(a, b, c, W0, W1, W2) * iw, x = a - dt * W0, y = b - dt * W1, z = c - dt * W2, l = dot3(x, y, z, x, y, z);
            if (l > P) P = l;
        }
        p[0] = -SD_SMALL_PX * W0; p[1] = -SD_SMALL_PX * W1; p[2] = -SD_SMALL_PX * W2; p[3] = root(P) * 0.999f;
        p[4] = SD_SMALL_PX * (S.G[2][3] + S.e);
    } else { p[0] = p[1] = p[2] = p[3] = 0.0f; p[4] = -1.0f; }
}
/* planes and range for a mesh known to be W_DEEP: only the drawn area's edges its sphere crosses can say anything (cut: whole()'s bits, x0 x1 y0 y1).  Those planes alone, as
 * dc_near_p makes them (-1.0001 |p|, the same slack), one behind the other from S.p[0]; returns their end, for over() */
NI const float *edge_planes(const float *const g, uint32_t cut) {
    const float *const W = S.r->R[3], *A = S.r->R[0], *e = S.nw, s = g[3], x = fabsf(g[0]) + 65536.0f * s, y = fabsf(g[1]) + 65536.0f * s, z = fabsf(g[2]) + 65536.0f * s;
    const float mw = 4096.0f * (dot3(fabsf(W[0]), fabsf(W[1]), fabsf(W[2]), x, y, z) + fabsf(W[3]));
    float *p = S.p[0], k = -1.0f;                                 /* beyond x0, y0: e w - a > 0 */
    for (; cut; cut >>= 1, e++, k = -k) {
        if (cut & 1) {
            const float a = A[0] - *e * W[0], b = A[1] - *e * W[1], c = A[2] - *e * W[2], ks = k * s;
            p[0] = a * ks; p[1] = b * ks; p[2] = c * ks; p[3] = len3(a, b, c) * s * -1.0001f;
            p[4] = (dot3(fabsf(A[0]), fabsf(A[1]), fabsf(A[2]), x, y, z) + fabsf(A[3]) + mw) * SLACK - k * (dot3(a, b, c, g[0], g[1], g[2]) + (A[3] - *e * W[3]));
            p += 5;
        }
        if (k > 0.0f) A += 4;
    }
    S.wk = 2;                                                     /* (not planes()', which are for 0 or 1) */
    return p;
}
/* tests() of a W_DEEP mesh's batch, from edge_planes' planes up to pe (one at least): 1, or 9 beyond an edge */
AI uint32_t over(const dc_nnmesh_pk_t *const t, const float *const pe) {
    const float *p = S.p[0];
    register float x __asm__("fr0") = (float)t->q[0], y __asm__("fr1") = (float)t->q[1], z __asm__("fr2") = (float)t->q[2], R_ __asm__("fr3") = (float)t->r;
    uint32_t o = 0;
    do {
        uint32_t b;
        __asm__("fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\tfmov.s @%[p]+,fr7\n\tfipr fv0,fv4\n\tfmov.s @%[p]+,fr8\n\tfcmp/gt fr8,fr7\n\tmovt %[b]"
                : [p] "+r"(p), [b] "=r"(b) : "f"(x), "f"(y), "f"(z), "f"(R_), "m"(S.p) : "fr4", "fr5", "fr6", "fr7", "fr8", "t");
        o |= b;
    } while (p != pe);
    return 1 | o << 3;
}
/* every strip of the batch within SD_SMALL_PX of its centre's projection (dc_vu1_native2.c nc_small: the same test) */
NI int small(const dc_nnmesh_pk_t *const t, const float *const grid) {
    float C[4];
    dc_nnmesh_sphere(C, t, grid);
    const float *const X = S.r->R[0], *const Y = S.r->R[1], *const W = S.r->R[3], r = C[3], rs = (float)t->rs * grid[3];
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
    if (!(S.gnok & 1)) {                /* the window's planes' lengths */
        const float *const V = S.r->R[3], l = GSW * len3(V[0], V[1], V[2]);
        S.gnok |= 1;
        for (int i = 0; i < 2; i++) { const float *const X = S.r->R[i]; S.gn[i] = (len3(X[0] - GSC * V[0], X[1] - GSC * V[1], X[2] - GSC * V[2]) + l) * 1.001f; }
    }
    const float *const W = S.r->R[3], w = ((W[0] * C[0] + W[1] * C[1]) + W[2] * C[2]) + W[3];
    for (int i = 0; i < 2; i++) {
        const float *const X = S.r->R[i], x = ((X[0] * C[0] + X[1] * C[1]) + X[2] * C[2]) + X[3];
        if (!(GSW * 0.999f * w - fabsf(x - GSC * w) > S.gn[i] * C[3])) return 0;
    }
    return 1;
}
/* the bits of S.p's tests, first plane highest */
AI uint32_t tests(const dc_nnmesh_pk_t *const t) {
    const float *p = S.p[0];
    register float x __asm__("fr0") = (float)t->q[0], y __asm__("fr1") = (float)t->q[1], z __asm__("fr2") = (float)t->q[2], R_ __asm__("fr3") = (float)t->r;
    register float rs __asm__("fr13") = (float)t->rs;            /* (named: the asm leaves three, and values kept across it may hold them all) */
    uint32_t o = 0;
    /* a test's plane is loaded while the FIPR before it runs: 5 cycles a test instead of 15; T of a test goes into o under the next one's loads */
#define P(x, w, a, b, c, d, r) "fipr fv0,fv" x "\n\tfmov.s @%[p]+,fr" a "\n\t" r "fmov.s @%[p]+,fr" b "\n\tfmov.s @%[p]+,fr" c "\n\tfmov.s @%[p]+,fr" d "\n\t" \
                               "fcmp/gt fr12,fr" w "\n\tfmov.s @%[p]+,fr12\n\t"
#define R "rotcl %[o]\n\t"
    __asm__("fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\tfmov.s @%[p]+,fr7\n\tfmov.s @%[p]+,fr12\n\t"
            P("4", "7", "8", "9", "10", "11", "") P("8", "11", "4", "5", "6", "7", R) P("4", "7", "8", "9", "10", "11", R) P("8", "11", "4", "5", "6", "7", R)
            P("4", "7", "8", "9", "10", "11", R) P("8", "11", "4", "5", "6", "7", R "fmov %[rs],fr3\n\t")
            "fipr fv0,fv4\n\t" R "fcmp/gt fr12,fr7\n\t" R : [p] "+r"(p), [o] "+r"(o), "+f"(R_) : "f"(x), "f"(y), "f"(z), [rs] "f"(rs), "m"(S.p)
            : "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "fr12", "t");
#undef R
#undef P
    return o;
}
/* tests() of all n batches from t on at once, n up to DC_FACE_MAX (else NULL); xmtrx is lost.  The range may grow while they are drawn (range()): an answer from before then sends a batch to the full look, no more */
void dc_ball_m(const float *p, const uint16_t *q, uint32_t n, uint8_t *o, const float *k);        /* dc_strip_sh4.c */
NI const uint8_t *balls(const dc_nnmesh_pk_t *const t, const uint32_t n) {
    static uint8_t o[DC_FACE_MAX] __attribute__((aligned(32)));
    if (n > DC_FACE_MAX) return NULL;
    const float *const a = S.p[4], *const f = S.p[5], *const s = S.p[6];
    const float k[7] = { a[3], f[3], a[4], f[4], s[3], s[3] != 0.0f ? -SD_SMALL_PX : 0.0f, s[4] };
    dc_ball_m(S.p[0], t->q, n, o, k);
    return o;
}
/* The rows' lengths by a unit of the model, once for the rows and the drawn area (S.wgen): across the area's edges (x0 x1 y0 y1), of w, planes' P; gb: planes' gk or more: the
 * edges' lengths at most, over the way from there to the clipper's window's edge at least */
NI void lengths(void) {
    dc_rows_t *const r = S.r;
    const float *const W = r->R[3], wl = len3(W[0], W[1], W[2]) * 1.001f;
    float o = 0.0f, m = 0.0f, P = 0.0f;
    for (int i = 0; i < 4; i++) {
        const float *const A = r->R[i >> 1], e = S.nw[i], a = fabsf(e - GSC);
        r->en[i] = len3(A[0] - e * W[0], A[1] - e * W[1], A[2] - e * W[2]) * 1.001f;
        if (a > o) o = a;
    }
    for (int i = 0; i < 2; i++) { const float *const X = r->R[i], a = len3(X[0] - GSC * W[0], X[1] - GSC * W[1], X[2] - GSC * W[2]); if (a > m) m = a; }
    const uint32_t in = o < GSW - 1.0f;
    r->gb = in ? 2.05f * (m + o * wl) / (GSW - o) : 3.0e38f;
    r->wl = in ? wl : 1.0e30f;                                    /* a drawn area not inside the clipper's window: never whole */
    r->wok = S.wgen; r->wa = (fabsf(W[0]) + fabsf(W[1]) + fabsf(W[2])) * (65536.0f * KSLACK);
    if ((r->fam & 7) == DC_STRIP_NC) {
        const float ww = dot3(W[0], W[1], W[2], W[0], W[1], W[2]), iw = ww > 0.0f ? 1.0f / ww : 0.0f;
        for (const float *A = r->R[0]; A != r->R[2]; A += 4) {
            const float dt = dot3(A[0], A[1], A[2], W[0], W[1], W[2]) * iw, x = A[0] - dt * W[0], y = A[1] - dt * W[1], z = A[2] - dt * W[2], l = dot3(x, y, z, x, y, z);
            if (l > P) P = l;
        }
        P = root(P) * 0.999f;
    }
    r->P = P;
}
/* The whole mesh's sphere (dc_nm1_all) against the state's limits, without planes and range, on the rows S.r, the drawn area S.nw and the depth range known S.qlo, S.qhi.
 * W_OUT: behind the near plane or beyond an edge, no batch shows anything.  W_NEAR: no batch is cut, beyond the far limit or outside the depth range (0.1 % before its ends).  W_IN, with it:
 * tests() would be 1 for every batch, W_DEEP: but for the area's edges (from bit 4: those the sphere crosses, x0 x1 y0 y1): inside the drawn area (so inside the clipper's window), none small.  Holds for the rows' wok.  (The edges' rounding decides only whether a
 * batch just outside is drawn) */
enum { W_OUT = 1, W_NEAR = 2, W_DEEP = 4, W_IN = 8 };
#pragma GCC push_options
#pragma GCC optimize("Os")
NI uint32_t whole(const dc_nm1_t *const h, const uint32_t nc) {
    dc_rows_t *const K = S.r;
    if (K->wok != S.wgen) lengths();
    const float *const W = K->R[3], *const g = h->grid, s = g[3];
    const dc_nm1_all_t *const m = dc_nm1_all(h);
    const float r = 2.0f * (float)m->r2 * s, x = g[0] + (float)m->q[0] * s, y = g[1] + (float)m->q[1] * s, z = g[2] + (float)m->q[2] * s;
    const float w = dot3(W[0], W[1], W[2], x, y, z) + W[3];
    const float d = (r * K->wl + ((fabsf(W[0] * x) + fabsf(W[1] * y)) + (fabsf(W[2] * z) + fabsf(W[3]))) * KSLACK) + K->wa * s, b = w - d, f = w + d;
    if (!nc && f < K->lo) return W_OUT;
    if (!((uint32_t)(f < K->hi) & (uint32_t)(b > K->lo) & (uint32_t)(b > K->gb * s * (float)m->rmax) & (uint32_t)(f * S.qlo < 0.999f) & (uint32_t)(b * S.qhi > 1.001f))) return 0;
    const uint32_t deep = (uint32_t)(b > TA_FAR_W) & ((nc ^ 1) | (uint32_t)((float)m->rsmin * s * K->P > SD_SMALL_PX * f));
    uint32_t c = 0;
    const float *A = K->R[0], *e = S.nw, *n = K->en;
    for (int i = 0; i < 4; i += 2, A += 4, e += 2, n += 2) {              /* inside both edges; beyond one: so is every batch */
        const float v = dot3(A[0], A[1], A[2], x, y, z) + A[3], p = v - e[0] * w, q = e[1] * w - v, lp = r * n[0], lq = r * n[1];
        if ((uint32_t)(p < -lp) | (uint32_t)(q < -lq)) return W_OUT;
        c |= ((uint32_t)!(p > lp) | (uint32_t)!(q > lq) << 1) << i;
    }
    return W_NEAR | deep << 2 | (deep & (uint32_t)(c == 0)) << 3 | c << 4;
}
#pragma GCC pop_options
/* The entries of a batch across the near plane or the clipper's window: a strip triangle inside both goes on with its strip, any other is
 * cut as the program's clipper cuts it (dc_vu1_native.c c_near_isect, c_xy_isect) and drawn as a strip of its own: first at w = S.r->lo, uv and
 * colour linear in space; then at the window's edges with s/w, t/w, 1/w and the COLOUR linear on the screen.  The colour matters: the GS shades
 * linearly on the screen, the PVR in perspective, so a colour ramp towards a vertex at the near plane covers the screen with that vertex's
 * colour unless the window cuts it first (tutorial ground: the dirt layer over the grass).  XMTRX = S.M.
 * dc_near_m (dc_strip_near_sh4.c) finds the triangles that show anything (XMTRX = NQ.E), the batch's own loop makes the entries of their vertices (NE; what it
 * writes for a vertex at or behind the eye is not used), here they are put in order.  The entries go straight into the list's chunk; only a
 * triangle's that do not fit any more go through `aside`.  MOVCA.L: whole entries of 32 bytes, all eight words stored right behind it */
typedef struct { float x, y, q, s, t; uint32_t c; const uint32_t *e; } pv_t;   /* on the screen: s = u q, t = v q; e: the entry of a vertex of the batch, else NULL */
void dc_near_m(const float *c, const uint32_t *pos, uint32_t *o, uint32_t n, uint32_t gap);
static uint32_t NE[8 * DC_NM1_VMAX] __attribute__((aligned(32)));
AI uint32_t beyond(const float x, const float y) {
    return (uint32_t)(x < S.g[0]) | (uint32_t)(x > S.g[1]) << 1 | (uint32_t)(y < S.g[2]) << 2 | (uint32_t)(y > S.g[3]) << 3;
}
AI uint32_t *put(uint32_t *const d, const uint32_t *const e) { shz_memcpy32_1(d, e); return d + 8; }
/* n >= 1 entries in a row */
AI uint32_t *putn(uint32_t *d, const uint32_t *e, uint32_t n) {
#ifdef __sh__
    __asm__ volatile("fschg\n"
                     "1:\tfmov.d @%[e]+, dr4\n\tfmov.d @%[e]+, dr6\n\tfmov.d @%[e]+, dr8\n\tfmov.d @%[e]+, dr10\n\t"
                     "movca.l r0, @%[d]\n\tadd #32, %[d]\n\tdt %[n]\n\t"
                     "fmov.d dr10, @-%[d]\n\tfmov.d dr8, @-%[d]\n\tfmov.d dr6, @-%[d]\n\tfmov.d dr4, @-%[d]\n\t"
                     "bf.s 1b\n\tadd #32, %[d]\n\t"
                     "fschg"
                     : [d] "+r" (d), [e] "+r" (e), [n] "+r" (n) :
                     : "r0", "t", "memory", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
    return d;
#else
    memcpy(d, e, 32 * n);
    return d + 8 * n;
#endif
}
/* m entries of `aside` behind *d; grow: the next chunk when they pass its end (w words are left).  Every length here is whole entries */
#define PUT_OVER(D, E, W, M, GROW) do { const uint32_t w_ = (W) >> 3, m_ = (M); const uint32_t *const e_ = (E); \
        if (m_ > w_) { if (w_) D = putn(D, e_, w_); GROW; D = putn(D, e_ + 8 * w_, m_ - w_); } else if (m_) D = putn(D, e_, m_); } while (0)
NI uint32_t *putp(uint32_t *const d, const pv_t *const a) {
    if (a->e) { put(d, a->e); d[0] = 0xE0000000u; return d + 8; }       /* a vertex of the batch: its entry's bits, as its neighbours drawn whole (the entry may end a strip) */
    f32a *const f = (f32a *)d;
    const float q = a->q, w = 1.0f / q;
    const uint32_t g = ((uint32_t)(int32_t)(S.k.fa + S.k.fb * q) ^ S.k.x80) & S.k.fogmask;   /* (as the vertex loops: FTRC ends at both ends) */
    shz_dcache_alloc_line(d);
    d[0] = 0xE0000000u; f[1] = a->x; f[2] = a->y; f[3] = q; f[4] = a->s * w; f[5] = a->t * w;
    d[6] = (a->c & S.k.cm) | S.k.co; d[7] = g;
    ((pv_t *)a)->e = d;                                           /* (the fan asks for most points twice: the next time a copy) */
    return d + 8;
}
AI uint32_t mixc(const uint32_t a, const uint32_t b, const float u) {
    if (a == b) return a;                                         /* (what the sums give, for any i) */
    const uint32_t i = (uint32_t)(int32_t)(u * 256.0f), m = 0xFF00FFu, ah = a >> 8 & m, al = a & m;
    return ((ah * 256 + ((b >> 8 & m) - ah) * i) & ~m) | ((al * 256 + ((b & m) - al) * i) >> 8 & m);   /* (ah (256 - i) + bh i, modulo 2^32 the same) */
}
/* o = A + (B - A) u, the first five words (x y q s t); the colour is the caller's */
AI void lerp5(pv_t *const o, const pv_t *A, const pv_t *B, const float u) {
#ifdef __sh__
    float *d = &o->x;
    register float k __asm__("fr0") = u;
    __asm__("fmov.s @%[a]+,fr4\n fmov.s @%[b]+,fr9\n fmov.s @%[a]+,fr5\n fsub fr4,fr9\n fmov.s @%[b]+,fr10\n fmov.s @%[a]+,fr6\n fsub fr5,fr10\n fmov.s @%[b]+,fr11\n"
            " fmac fr0,fr9,fr4\n fmov.s @%[a]+,fr7\n fsub fr6,fr11\n fmov.s @%[b]+,fr1\n fmac fr0,fr10,fr5\n fmov.s @%[a],fr8\n fsub fr7,fr1\n fmov.s @%[b],fr2\n"
            " fmac fr0,fr11,fr6\n add #20,%[d]\n fsub fr8,fr2\n fmac fr0,fr1,fr7\n fmac fr0,fr2,fr8\n"
            " fmov.s fr8,@-%[d]\n fmov.s fr7,@-%[d]\n fmov.s fr6,@-%[d]\n fmov.s fr5,@-%[d]\n fmov.s fr4,@-%[d]"
            : [a] "+r"(A), [b] "+r"(B), [d] "+r"(d), "=m"(*(float (*)[5])&o->x) : "f"(k), "m"(*(const float (*)[5])&A->x), "m"(*(const float (*)[5])&B->x)
            : "fr1", "fr2", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11");
#else
    o->x = A->x + (B->x - A->x) * u; o->y = A->y + (B->y - A->y) * u; o->q = A->q + (B->q - A->q) * u; o->s = A->s + (B->s - A->s) * u; o->t = A->t + (B->t - A->t) * u;
#endif
}
/* o = the point at w = ln (il = 1 / ln) between the vertex at ra, u v at ea, in front of the near plane and the one at rb, eb behind it, but its colour; XMTRX = S.M.  Returns how far it is from the first */
AI float near_pt(pv_t *const o, const f32a *ra, const f32a *rb, const f32a *ea, const f32a *eb, const float ln, const float il) {
#ifdef __sh__
    float *d = &o->x;
    float u;
    __asm__ volatile("fmov.s @%[ra]+,fr0\n fldi1 fr3\n fmov.s @%[ra]+,fr1\n fldi1 fr7\n fmov.s @%[ra],fr2\n fmov.s @%[rb]+,fr4\n ftrv xmtrx,fv0\n fmov.s @%[rb]+,fr5\n fmov.s @%[rb],fr6\n"
            " fmov.s @%[ea]+,fr8\n ftrv xmtrx,fv4\n fmov.s @%[eb]+,fr10\n fmov.s @%[ea],fr9\n fmov.s @%[eb],fr11\n fsub fr8,fr10\n fmov fr3,fr2\n fsub %[ln],fr2\n fsub fr9,fr11\n"
            " fsub fr7,fr3\n fsub fr0,fr4\n fsub fr1,fr5\n fdiv fr3,fr2\n fmov fr0,fr3\n add #20,%[d]\n fmov fr2,fr0\n fmac fr0,fr4,fr3\n fmac fr0,fr5,fr1\n fmac fr0,fr10,fr8\n fmac fr0,fr11,fr9\n"
            " fmul %[il],fr3\n fmul %[il],fr1\n fmul %[il],fr8\n fmul %[il],fr9\n fmov.s fr9,@-%[d]\n fmov.s fr8,@-%[d]\n fmov.s %[il],@-%[d]\n fmov.s fr1,@-%[d]\n fmov.s fr3,@-%[d]\n fmov fr0,%[u]"
            : [ra] "+r"(ra), [rb] "+r"(rb), [ea] "+r"(ea), [eb] "+r"(eb), [d] "+r"(d), [u] "=f"(u) : [ln] "f"(ln), [il] "f"(il)
            : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "memory");
    return u;
#else
    const float *const M = S.M;
    const float ax = M[0] * ra[0] + M[4] * ra[1] + M[8] * ra[2] + M[12], ay = M[1] * ra[0] + M[5] * ra[1] + M[9] * ra[2] + M[13], aw = M[3] * ra[0] + M[7] * ra[1] + M[11] * ra[2] + M[15];
    const float bx = M[0] * rb[0] + M[4] * rb[1] + M[8] * rb[2] + M[12], by = M[1] * rb[0] + M[5] * rb[1] + M[9] * rb[2] + M[13], bw = M[3] * rb[0] + M[7] * rb[1] + M[11] * rb[2] + M[15];
    const float u = (aw - ln) / (aw - bw);
    o->x = (ax + (bx - ax) * u) * il; o->y = (ay + (by - ay) * u) * il; o->q = il; o->s = (ea[0] + (eb[0] - ea[0]) * u) * il; o->t = (ea[1] + (eb[1] - ea[1]) * u) * il;
    return u;
#endif
}
/* The near plane's point on the edge between vertices 1 and 2 of the triangle cut last: a strip's next triangle, its first entry e, has it between 0 and 1.  Two places by turns.  near_batch clears e */
static struct { pv_t p[2]; const uint32_t *e; uint32_t i, w; } CK;
enum { CUT_PTS = 19, CUT_NEW = 3 + 2 + 4 + 6 + 8 + 12, CUT_MAX = 2 * (CUT_PTS - 2) + 1 };           /* points of one triangle, cut, at most; entries of their fan */
/* the triangle of entries e, records r (sw words each); rev: drawn the other way round; f: its vertices in front.  To d, or to `aside` when it does
 * not fit before dend; returns the end.  More than `left` entries: none.  No bound on the points is assumed here but the array's: a plane
 * leaves in + (sign changes round the polygon) <= in + 2 min(in, out) <= 3 n / 2 of n points, whatever the coordinates are */
NI uint32_t *cut(uint32_t *d, const uint32_t *const dend, const uint32_t left, const uint32_t *const e, const uint32_t *const r, const uint32_t sw, const uint32_t f, const uint32_t rev) {
    pv_t P[CUT_NEW], *o = P;                                      /* the points made: the vertices, then each plane's (one a sign change: an even number <= n) */
    const pv_t *L[2][CUT_PTS + 1], **a = L[0], **b = L[1];            /* the polygon.  3 -> 4, 6, 9, 13, 19 (a convex one: 8; rounding makes 9 and 10) */
    uint32_t n = 0, any = 0, all = 15;
    const uint32_t *ea = e, *ra = r;
    for (uint32_t i = 0, g = f | f << 3; i < 3; i++, g >>= 1) {
        const uint32_t *const eb = i == 2 ? e : ea + 8, *const rb = i == 2 ? r : ra + sw;
        if (g & 1) {
            const f32a *const v = (const f32a *)ea;
            const float q = v[3];
            o->x = v[1]; o->y = v[2]; o->q = q; o->s = v[4] * q; o->t = v[5] * q; o->c = ea[6]; o->e = ea;
            const uint32_t w = beyond(o->x, o->y);
            any |= w; all &= w; a[n++] = o++;
        }
        if ((g ^ g >> 1) & 1) {
            uint32_t w; pv_t *p;
            if (i == 0 && CK.e == e) { p = &CK.p[CK.i]; w = CK.w; }
            else {
                const uint32_t in = g & 1;                        /* (from the vertex in front: the same point for both triangles of an edge) */
                const uint32_t *const eA = in ? ea : eb, *const eB = in ? eb : ea;
                if (i == 1) p = &CK.p[CK.i ^= 1]; else p = o++;
                const float u = near_pt(p, (const f32a *)(in ? ra : rb) + 1, (const f32a *)(in ? rb : ra) + 1, (const f32a *)eA + 4, (const f32a *)eB + 4, S.ln, NQ.iln);
                p->c = mixc(eA[6], eB[6], u);
                w = beyond(p->x, p->y);
                if (i == 1) { CK.e = e + 8; CK.w = w; }
            }
            p->e = NULL;
            any |= w; all &= w; a[n++] = p;
        }
        ea = eb; ra = rb;
    }
    if (all) return d;                                            /* beyond one edge */
    for (int k = 0; k < 4 && n >= 3; k++) {
        if (!(any >> k & 1)) continue;
        const float g = S.g[k], sg = k & 1 ? -1.0f : 1.0f;
        const uint32_t xy = 4 * ((uint32_t)k >> 1);
        /* inside: >= 0 */
#define DIST(p) ((*(const float *)((const char *)(p) + xy) - g) * sg)
        const pv_t **i = a, **const e = a + n, **m = b, *A = *i;
        *e = A;                                                   /* (round to the first one: L has a place more) */
        float da = DIST(A);
        do {
            const pv_t *const B = *++i;
            const float db = DIST(B);
            const int ia = da >= 0.0f, ib = db >= 0.0f;
            if (ia) *m++ = A;
            if (ia != ib) {                                       /* (from the point inside: the same one for both triangles of an edge) */
                const pv_t *const I = ia ? A : B, *const O = ia ? B : A;
                const float u = (ia ? da : db) / (ia ? da - db : db - da);
                lerp5(o, I, O, u); o->c = mixc(I->c, O->c, u); o->e = NULL;
                *(float *)((char *)o + xy) = g;
                *m++ = o++;
            }
            da = db; A = B;
        } while (i < e);
#undef DIST
        n = (uint32_t)(m - b);
        const pv_t **const h = a; a = b; b = h;
    }
    if (n < 3) return d;
    const uint32_t c = 2 * (n - 2) + (n & 1);                     /* entries: a strip of 4 for two triangles, of 3 for the last odd one */
    if (__builtin_expect(c > left, 0)) return d;
    if (__builtin_expect(d + 8 * c > dend, 0)) d = aside;
    /* the program's fan from the first point (other diagonals shade otherwise on the PVR), two triangles a strip */
    for (uint32_t i = 1; i + 1 < n; i += 2) {
        d = putp(d, a[i]);
        d = rev ? putp(putp(d, a[0]), a[i + 1]) : putp(putp(d, a[i + 1]), a[0]);
        if (i + 2 < n) d = putp(d, a[i + 2]);
        d[-8] = EOL;
    }
    return d;
}
/* w entries of `aside` behind d, over the chunk's end */
NI uint32_t *spill(dc_vu1_ta_t *const k, uint32_t *d, uint32_t left) {
    const uint32_t *w = aside;
    while (left) {
        uint32_t m = (uint32_t)(k->dend - d) >> 3;
        if (m > left) m = left;
        left -= m;
        if (m) { d = putn(d, w, m); w += 8 * m; }
        if (left) { k->d = d; d = gs_pvr_vu_grow(k); }
    }
    return d;
}
/* the number of a value's highest bit: of m & -m, or m & ~(m >> 1) (no 11 on top: right in any rounding) */
AI uint32_t top1(const uint32_t b) { return (fu((float)(int32_t)b) >> 23 & 0xFF) - 127; }
NI void near_win(const dc_vu1_ta_t *const k) {   /* S.g for near_batch, skin_in */
    const float kx = 16.0f * k->kx, ox = -(k->ofx + 0.5f) * k->kx, ky = 16.0f * k->ky, oy = -(k->ofy + 0.5f) * k->ky;   /* as consts */
    S.g[0] = (GSC - GSW) * kx + ox; S.g[1] = (GSC + GSW) * kx + ox; S.g[2] = (GSC - GSW) * ky + oy; S.g[3] = (GSC + GSW) * ky + oy;
}
NI void near_edges(void) {
    const float *const M = S.M;
    static struct { float e[4]; uint32_t k[8], wk; } W = { .wk = ~0u };   /* the edges, NQ.all, m and r2 are the window's alone: made again when S.g, S.win or S.wk is another */
    const float *const e = W.e;
    const u32a *const g = (const u32a *)S.g, *const w = (const u32a *)S.win;
    NQ.ok = 1; NQ.tgen = S.tgen; NQ.r = NULL;
    if (__builtin_expect((W.k[0] ^ g[0]) | (W.k[1] ^ g[1]) | (W.k[2] ^ g[2]) | (W.k[3] ^ g[3]) | (W.k[4] ^ w[0]) | (W.k[5] ^ w[1]) | (W.k[6] ^ w[2]) | (W.k[7] ^ w[3]) | (W.wk ^ (uint32_t)S.wk), 0)) {
        float far = 1.0e9f;                                       /* the window's edge nearest to 0, 0; not above 0: that point is not inside */
        W.wk = (uint32_t)S.wk;
        NQ.all = S.wk == 0;
        for (int i = 0; i < 4; i++) { W.k[i] = g[i]; W.k[4 + i] = w[i]; }
        for (int i = 0; i < 4; i += 2) {
            const float g0 = S.g[i], g1 = S.g[i + 1], kk = (g1 - g0) * (0.5f / GSW), oo = g0 - (GSC - GSW) * kk;
            W.e[i] = S.wk ? (S.win[i] - 2.0f) * kk + oo : g0; W.e[i + 1] = S.wk ? (S.win[i + 1] + 2.0f) * kk + oo : g1;
            NQ.all |= (uint32_t)(W.e[i] < g0) | (uint32_t)(W.e[i + 1] > g1);
            if (-g0 < far) far = -g0;
            if (g1 < far) far = g1;
            NQ.m[i] = (g0 + g1) * 0.5f; NQ.m[i + 1] = (g1 - g0) * 0.5f;
        }
        NQ.r2 = far > 0.0f ? far * far * 0.999f : 0.0f;           /* (FIPR's error: far less) */
    }
    for (int j = 0; j < 4; j++) {
        const float x = M[4 * j], y = M[4 * j + 1], w = M[4 * j + 3];
        float *const E = NQ.E + 4 * j;
        E[0] = x - e[0] * w; E[1] = e[1] * w - x; E[2] = y - e[2] * w; E[3] = e[3] * w - y; NQ.c[j] = w;
    }
    NQ.c[4] = S.ln; NQ.iln = 1.0f / S.ln;
}
/* n entries, all in front, all inside the clipper's window.  Nearly always every one lies in the circle NQ.r2, which lies in the window: one FIPR an entry; a vertex it does not
 * prove inside (not a number: neither) has all of them asked exactly.  The loop reads x and y of one entry more */
NI int inside(const uint32_t *d, uint32_t n) {
    {
        const uint32_t *p = d + 1; uint32_t c = 0, i = n; const uint32_t z = 0;
        __asm__("fldi0 fr2\n fldi0 fr3\n fmov.s @%0+,fr0\n fmov.s @%0+,fr1\n add #24,%0\n fipr fv0,fv0\n clrt\n"
                "1:\n fmov.s @%0+,fr0\n fmov fr3,fr4\n fmov.s @%0+,fr1\n fcmp/gt fr4,%4\n fldi0 fr3\n add #24,%0\n addc %3,%1\n dt %2\n bf/s 1b\n fipr fv0,fv0\n"
                : "+&r"(p), "+&r"(c), "+&r"(i) : "r"(z), "f"(NQ.r2) : "fr0", "fr1", "fr2", "fr3", "fr4", "t", "memory");
        if (__builtin_expect(c == n, 1)) return 1;
    }
    const float cx = NQ.m[0], rx = NQ.m[1], cy = NQ.m[2], ry = NQ.m[3];
    do {
        const f32a *const e = (const f32a *)d;
        if (!(fabsf(e[1] - cx) <= rx) || !(fabsf(e[2] - cy) <= ry)) return 0;
        d += 8;
    } while (--n);
    return 1;
}
/* n entries of records r, all in front: where they belong, as any other batch's.  0: one is beyond the clipper's window (nothing is taken) or the chunk ends */
NI uint32_t plain(const dc_vu1_ta_t *const k, uint32_t **const dd, const uint32_t *const r, const uint32_t n, const uint32_t ss, const uint32_t look) {
    uint32_t *const d = *dd;
    if (d + 8 * n > k->dend) return 0;
    strip1(r, d, ss | 1u << n);
    if (look && !inside(d, n)) return 0;
    if (S.r->fam & DC_STRIP_LIT) light(r, d, n);
    if (POST) post(d, n);
    *dd = d + 8 * n;
    return n;
}
/* near_batch's batches with a triangle to cut or to leave out, a third of them: a function of its own, the others' way is short in the instruction cache.  dr: the triangles to draw by first
 * vertex, not 0; o: dc_near_m's masks */
NI uint32_t near_rest(dc_vu1_ta_t *const k, uint32_t **const dd, const uint32_t *const r, const uint32_t n, const uint32_t starts, uint32_t dr, const uint32_t *const o) {
    const uint32_t lit = S.r->fam & DC_STRIP_LIT, sw = lit ? 6 : 5, ft = o[0], odd = S.r->cull != PVR_CULLING_SMALL, out = NQ.all ? ~0u : o[2];
    const uint32_t m = dr | dr << 1 | dr << 2, v0 = top1(m & -m), v1 = top1(m & ~(m >> 1));
    strip1(r + sw * v0, NE + 8 * v0, 2u << (v1 - v0));
    NE[8 * v1] = 0xE0000000u;
    uint32_t in = ft;                                             /* in front and inside the clipper's window */
    {
        const float g0 = S.g[0], g1 = S.g[1], g2 = S.g[2], g3 = S.g[3];
        const f32a *e = (const f32a *)NE + 8 * v0 + 1;
        uint32_t bit = 1u << v0;
        for (uint32_t b = (m & ft & out) >> v0; b; b >>= 1, bit <<= 1, e += 8)
            if (b & 1) { const float x = e[0], y = e[1]; if (x < g0 || x > g1 || y < g2 || y > g3) in ^= bit; }
    }
    if (lit) { light(r + sw * v0, NE + 8 * v0, v1 - v0 + 1); dc_strip_xm(S.M); }
    dr |= dr << 1 & dr >> 1 & (in & in >> 1 & in >> 2);           /* one left out between two drawn ones: the strip goes on */
    uint32_t *d = *dd, *s = d, *dend = k->dend;                   /* s: from here on post is due */
    uint32_t open = 0, ne = 0, left = dr & ((2u << (v1 - 2)) - 1u);   /* left: triangles to go; open: vertices i, i + 1 are the open strip's last two */
    const uint32_t whole = left & in & in >> 1 & in >> 2;
    CK.e = NULL;
    do {
        const uint32_t i = top1(left & -left);
        uint32_t swp = 0, *w = d, *x;
        const uint32_t *e = NE + 8 * i;
        if (odd) { const uint32_t b = starts & ((2u << i) - 1u); swp = (i - (b ? top1(b & ~(b >> 1)) : 0)) & 1; }   /* (the strip's first vertex) */
        if (whole >> i & 1) {
            uint32_t c = 0, g = whole >> i;                       /* so many in a row: one copy */
            do { c++; g >>= 1; } while (g & 1);
            if (__builtin_expect(d + 8 * (c + 3) > dend, 0)) { c = 1; if (d + 8 * 4 > dend) w = aside; }
            left &= ~(((1u << c) - 1u) << i);
            x = w;
            uint32_t m = c;
            if (open) e += 16;
            else { m += 2; if (swp) x = put(x, e); }
            x = putn(x, e, m);
            open = whole >> (i + c) & 1;
        } else {
            left &= left - 1;
            /* the batch's room is 12 entries a triangle (the convex most) and 24, at most NEAR_MAX (keep() asks NEAR_ENT of it); more, from rounding, only out of what others left */
            x = cut(d, dend, 12 * (i + 1 + (n > DC_NM1_VMAX - 2 ? DC_NM1_VMAX - n : 2)) - ne, e, r + sw * i, sw, ft >> i & 7, swp);
            if (__builtin_expect((uint32_t)x - (uint32_t)aside <= 32 * CUT_MAX, 0)) w = aside;
            if (x == w) continue;
        }
        const uint32_t c1 = (uint32_t)(x - w) >> 3;
        ne += c1;
        if (!open) x[-8] = EOL;                                   /* (a cut triangle's last has it) */
        if (__builtin_expect(w != d, 0)) {
            if (POST) { if (d != s) post(s, (uint32_t)(d - s) >> 3); post(aside, c1); }
            s = d = spill(k, d, c1); dend = k->dend;
        } else d = x;
    } while (left);
    if (POST && d != s) post(s, (uint32_t)(d - s) >> 3);
    *dd = d;
    return ne;
}
/* the triangles that show anything, by first vertex (over a strip start: none) */
AI uint32_t near_tri(const uint32_t *const o, const uint32_t n, const uint32_t starts) { return ~o[1] & (o[0] | o[0] >> 1 | o[0] >> 2) & ((1u << (n - 2)) - 1u) & ~(starts >> 1 | starts >> 2); }
/* the batch's entries at *dd (and in the chunks after it: k->dend); returns their number.  behind: not all of it is known to be in front of the near plane.  The
 * sphere's tests take a wide margin: mostly every vertex wanted is in front and inside the window, and the batch is drawn as any other (plain) */
NI uint32_t near_batch(dc_vu1_ta_t *const k, uint32_t **const dd, const uint32_t *const r, const uint32_t n, const uint32_t starts, const uint32_t behind) {
    const uint32_t lit = S.r->fam & DC_STRIP_LIT, sw = lit ? 6 : 5;
    if (n < 3) return 0;
    if (!NQ.ok | (uint32_t)(NQ.tgen != S.tgen)) { near_win(k); near_edges(); }
    if (!behind && plain(k, dd, r, n, starts, 1)) return n;
    uint32_t *const o = NQ.o;
    if (NQ.r != r) {
        dc_strip_xm(NQ.E);
        dc_near_m(NQ.c, r + 1, o, n, 4 * sw - 12);
        dc_strip_xm(S.M);
    }
    const uint32_t ft = o[0], dr = near_tri(o, n, starts);
    if (!dr) return 0;
    const uint32_t m = dr | dr << 1 | dr << 2, v0 = top1(m & -m), v1 = top1(m & ~(m >> 1));   /* the vertices needed; first, last */
    const uint32_t odd = S.r->cull != PVR_CULLING_SMALL;             /* a strip's odd triangles are wound the other way: kept so */
    const uint32_t out = NQ.all ? ~0u : o[2];                     /* vertices that may be beyond the clipper's window */
    if (behind) {
        uint32_t v = v0;
        if (odd) { const uint32_t b = starts & ((2u << v) - 1u); v -= (v - (b ? top1(b & ~(b >> 1)) : 0)) & 1; }
        const uint32_t c = v1 - v + 1, all = ((1u << c) - 1u) << v;
        if (!(all & ~ft) && plain(k, dd, r + sw * v, c, starts >> v & ((1u << c) - 1u), out & all)) return c;
    }
    return near_rest(k, dd, r, n, starts, dr, o);
}
/* gs_pvr's zf (dc_vu1_ta.h) at depth word q: the GS z is A + B q on every vertex (the z row is A times the w row but for its last) */
NI float zf(const float q) {
    const float *const Z = S.r->R[2], *const W = S.r->R[3], a0 = fabsf(W[0]), a1 = fabsf(W[1]), a2 = fabsf(W[2]);
    const int j = a0 > a1 ? (a0 > a2 ? 0 : 2) : (a1 > a2 ? 1 : 2);
    const float A = Z[j] / W[j];
    return (float)(((int32_t)(A + (Z[3] - A * W[3]) * q) & 0xFFFFFF) >> 1) * 2.0f;
}
#ifndef DC_NOSTATS
#define ROOM_CHK(fr) do { static uint32_t bad; if ((fr) > 0 && (fr) < 1 << 24 && gs_pvr_vu_low((uint32_t)(fr)) && ++bad <= 4) printf("PVR-GUARD strip run: %ld entries free by its count, fewer in the pool #%lu\n", (long)(fr), (unsigned long)bad); } while (0)
#else
#define ROOM_CHK(fr) ((void)0)
#endif
static uint32_t pair;                   /* pool entries of a run's two layers and what they may leave in chunks: asked for before the first, so that no cut falls between them (its alpha would be lost) */
static uint32_t drew;                   /* a run drew something */
static int again;                       /* a run ended because its batch takes no more (after at least one packet): asked again for the others */
/* what the program leaves behind after a batch: base of the last buffer, its next entry, the registers a following program may read */
AI void ran(dc_vu1_t *const v, const uint32_t fam, const uint32_t nc, const uint32_t pc, const uint32_t first, const uint32_t cont, const uint32_t tops) {
    v->tops = tops;
    v->tpc = cont;
    if ((fam & DC_STRIP_ENV) && !(fam & DC_STRIP_LAYER2) && nc && pc == first) memcpy(v->vf[28], &v->mem[1008], 64);   /* (loaded by the first batch; a second layer: strip_two) */
    if (!nc && !dc_vu1_noted) {
        const float *const g = v->mem[506].f;
        v->vf[16][0] = g[0]; v->vf[16][1] = g[1]; v->vf[16][2] = g[2]; v->vf[16][3] = g[3];
        v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF; v->i = 255.0f;
    }
}
/* the ne entries of a run whose next one goes to d need not be read for their depths (pvr_ta.h ta_far); a: no vertex of them has the GS alpha 0 */
static __attribute__((noinline, noclone)) void far_to(const uint32_t *const d, const uint32_t ne, const uint32_t a) {   /* (its name is in text_order.txt) */
    const dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    const float q = S.nq;
    S.nq = 0.0f;
    if (S.r->orth) return;                                        /* (2D, its depths are not 1 / w) */
    ta_far(k->less, d, ne, k->less != &ta_less[TA_TR] || (a && k->alut[1]));   /* (asked for that list only: the table is a line of its own; it rises, or is one value) */
    if (q > 0.0f) ta_far_z(k->less, q * k->zf);
}
/* A batch's depths, w0 to w1, against the range known: beyond it they go into k (the two ends, on the same line as the vertices' samples) and 1 comes back.  The divisions
 * only where the products (rounded: well under 2^-20 off) do not say that they are inside */
AI uint32_t beyond_q(dc_vu1_ta_t *const k, const float w0, const float w1) {
    if (__builtin_expect((uint32_t)(w1 * S.qlo < 0.999999f) & (uint32_t)(w0 * S.qhi > 1.000001f), 1)) return 0;
    const float lo = 1.0f / w1, hi = 1.0f / w0;
    if (!((lo < S.qlo) | (hi > S.qhi))) return 0;
    k->qlo = lo; k->qhi = hi; k->zlo = zf(lo); k->zhi = zf(hi);
    return 1;
}
/* a batch whose nearest w is w: a depth of 1 or nearer? */
AI void near_q(const float w) { if (!(w > TA_FAR_W)) { const float q = 1.0f / w; if (q > S.nq) S.nq = q; } }
/* tests() of t was 5: near the eye, else nothing.  1: wholly in front of the near plane, not across the clipper's window and inside the depth range known: drawn like any other */
AI uint32_t close_by(const dc_nnmesh_pk_t *const t) {
    const float r = (float)t->r, w = (((S.G[2][0] * (float)t->q[0] + S.G[2][1] * (float)t->q[1]) + S.G[2][2] * (float)t->q[2]) + S.G[2][3]) - (r * S.n + S.e);
    if (!((uint32_t)(w > S.r->lo) & (uint32_t)(w >= S.gk * r) & (uint32_t)(w * S.qhi > 1.000001f))) return 0;
    near_q(w);
    return 1;
}
/* the programs' entries for the first batch and the later ones: [NC, ITOF, ENV, LIT] */
static const uint8_t PC[16][2] = { { 24, 96 }, { 34, 110 }, { 0, 0 }, { 34, 120 }, { 0, 0 }, { 34, 112 }, { 0, 0 }, { 34, 120 },
                                   { 47, 93 }, { 47, 96 }, { 0, 0 }, { 47, 107 }, { 0, 0 }, { 47, 98 }, { 0, 0 }, { 47, 110 } };
enum { KEPT = 1 << 28 };                                          /* fr of a kept mesh: its room is kept free (gs_pvr_tp_new) */
#pragma GCC push_options
#pragma GCC optimize("Os")
/* A batch by its box (dc_nm1_boxes; a mesh without them: 0).  1: nothing of it can be seen, all of it behind the near plane or beyond one edge of the drawn area (tests()' planes, the box's reach in place
 * of the radius).  2, only in an open run: in front of the near plane, inside the clipper's window and the depth range known, no vertex looked at: it goes like any other.  A flat batch near the eye
 * reaches far less along most of the planes' normals than its sphere, which crosses nearly all of them there */
static float BX[2][4][7] __attribute__((aligned(32)));            /* the drawn area's edges (S.p[0..3]); the way inside each of the clipper's window's edges, times w (inwin's), in grid units: n, c, |n| of n P + c */
NI void box_rows(void) {
    S.gnok |= 2;
    for (int i = 0; i < 4; i++) {
        const float *const p = S.p[i], *const X = S.G[i >> 1], *const W = S.G[2], a = i & 1 ? 1.0f : -1.0f, c = GSW * 0.999f - a * GSC;
        float *const e = BX[0][i], *const w = BX[1][i];
        for (int j = 0; j < 4; j++) { e[j] = p[j]; w[j] = c * W[j] + a * X[j]; }
        e[3] = -p[4];
        w[3] -= (S.mg[i >> 1] + 2.0f * GSC * S.mg[2]) * SLACK;
        for (int j = 0; j < 3; j++) { e[4 + j] = fabsf(e[j]); w[4 + j] = fabsf(w[j]); }
    }
}
/* for four of BX: 1 where the whole box is on the side n points to, |n| b - (n P + c) < 0; the first one highest.  FIPR's error is under the planes' slack (tests() has it too) */
AI uint32_t box_sides(const float *p, const float x, const float y, const float z, const float bx, const float by, const float bz) {
    register float x_ __asm__("fr0") = x, y_ __asm__("fr1") = y, z_ __asm__("fr2") = z, w_ __asm__("fr3") = 1.0f;
    register float a_ __asm__("fr8") = bx, b_ __asm__("fr9") = by, c_ __asm__("fr10") = bz, d_ __asm__("fr11") = -1.0f;
    uint32_t o = 0;
#define L3 "fmov.s @%[p]+,fr4\n\tfmov.s @%[p]+,fr5\n\tfmov.s @%[p]+,fr6\n\t"
#define T4 "fmov.s @%[p]+,fr7\n\tfipr fv0,fv4\n\t" L3 "fipr fv8,fv4\n\t"
#define C1 "fcmp/gt fr7,%[k]\n\t"
#define R1 "rotcl %[o]\n\t"
    __asm__(L3 T4 L3 C1 R1 T4 L3 C1 R1 T4 L3 C1 R1 T4 C1 R1 : [p] "+r"(p), [o] "+r"(o)
            : "f"(x_), "f"(y_), "f"(z_), "f"(w_), "f"(a_), "f"(b_), "f"(c_), "f"(d_), [k] "f"(0.0f), "m"(BX) : "fr4", "fr5", "fr6", "fr7", "t");
#undef L3
#undef T4
#undef C1
#undef R1
    return o;
}
NI uint32_t boxed(const dc_nnmesh_pk_t *const t, const float *const grid, const uint32_t open) {
    const dc_nm1_t *const h = (const dc_nm1_t *)((const char *)grid - offsetof(dc_nm1_t, grid));
    if (!(h->fmt & DC_NM1_BOX)) return 0;
    if (!(S.gnok & 2)) box_rows();                                /* (first: no value is kept across the call) */
    const uint8_t *const b = dc_nm1_boxes(h) + 3 * (t - dc_nm1_batches(h));
    const float s = (float)t->r * (1.0001f / 255.0f), x = (float)t->q[0], y = (float)t->q[1], z = (float)t->q[2], bx = (float)b[0] * s, by = (float)b[1] * s, bz = (float)b[2] * s;
    const float *const p = S.G[2], w = dot3(p[0], p[1], p[2], x, y, z) + p[3], e = dot3(fabsf(p[0]), fabsf(p[1]), fabsf(p[2]), bx, by, bz) + S.e, w0 = w - e, w1 = w + e;
    if (w1 < S.r->lo) return 1;
    if (box_sides(BX[0][0], x, y, z, bx, by, bz)) return 1;
    if (!(open & (uint32_t)(w0 > S.r->lo) & (uint32_t)(w1 * S.qlo < 0.999999f) & (uint32_t)(w0 * S.qhi > 1.000001f))) return 0;
    if (box_sides(BX[1][0], x, y, z, bx, by, bz) != 15) return 0;
    near_q(w0);
    return 2;
}
/* a batch near the eye, records of sw words at pos, tests() without the far limit's bit, in an open run of a program that cuts: 1 nothing of it can be seen; 2 it goes like any other, every vertex in front and
 * inside the drawn area, its depths in the range known; 0 plain_rare's (near_batch: with this answer).  Leaves XMTRX to the caller: *xm 1 = NQ.E's.
 * xm NULL: no run open yet, only 1 for a sphere wholly behind or by the box */
static struct { const dc_nnmesh_pk_t *t; float w0; uint32_t behind; } NL;      /* near_look's last batch to be cut (t; NQ.r: its records, in this run), in front of the far limit, inside the depth range known; its nearest w */
NI uint32_t near_look(const dc_nnmesh_pk_t *const t, const uint32_t *const pos, const float *const grid, const uint32_t sw, uint32_t *const xm) {
    const uint32_t ns = t->ns, n = ns >> 26, all = (1u << n) - 1u;
    const float w = ((S.G[2][0] * (float)t->q[0] + S.G[2][1] * (float)t->q[1]) + S.G[2][2] * (float)t->q[2]) + S.G[2][3], e = (float)t->r * S.n + S.e, w1 = w + e;
    float w0 = w - e;
    if (w1 < S.r->lo) return 1;
    const uint32_t b = boxed(t, grid, xm != NULL), behind = !(w0 > S.r->lo);
    if (b) return b;
    if (behind) w0 = S.r->lo;
    else if (!(w0 < S.gk * (float)t->r) || inwin(t, grid)) return 0;
    if ((n < 3) | (uint32_t)(xm == NULL)) return 0;
    if (!NQ.ok | (uint32_t)(NQ.tgen != S.tgen)) { near_win(&dc_vu1n_fb_k); near_edges(); *xm = 0; }
    if (NQ.r != pos) {                                            /* (asked in strip_run's join already) */
        if (!*xm) { *xm = 1; dc_strip_xm(NQ.E); }
        dc_near_m(NQ.c, pos + 1, NQ.o, n, 4 * sw - 12);
        NQ.r = pos;
    }
    if (!near_tri(NQ.o, n, ns & 0x3FFFFFFu)) return 1;
    NL.t = NULL;
    if (beyond_q(&dc_vu1n_fb_k, w0, w1)) return 0;
    if (!(NQ.all | NQ.o[2] | (NQ.o[0] ^ all))) { near_q(w0); return 2; }
    if (w1 < S.r->hi) { NL.t = t; NL.w0 = w0; NL.behind = behind; }
    return 0;
}
/* The programs that do not cut (DC_STRIP_NC) are given models that are in front of the eye.  A batch that is wide for its distance (backdrops) has a sphere that reaches behind it
 * all the same: its vertices are asked, records of sw words at r.  1: every one is in front of the near limit, *w0 and *w1 are the nearest and the farthest; else the kernels' */
NI uint32_t in_front(const uint32_t *r, uint32_t n, const uint32_t sw, float *const w0, float *const w1) {
    const float *const W = S.r->R[3], a = W[0], b = W[1], c = W[2], d = W[3], e = S.e;
    float lo = 3.0e38f, hi = -3.0e38f;
    do {
        const f32a *const p = (const f32a *)r;
        const float w = dot3(a, b, c, p[1], p[2], p[3]) + d;
        r += sw;
        if (w < lo) lo = w;
        if (w > hi) hi = w;
    } while (--n);
    lo -= e;
    if (!(lo > S.r->lo)) return 0;
    *w0 = lo; *w1 = hi + e;
    return 1;
}
#pragma GCC pop_options
static struct { dc_face_t f; float E[3]; uint32_t gen, cull, ok; } FB __attribute__((aligned(32))) = { .cull = ~0u };   /* E, ok: the eye for the rows of gen and cull */
/* the batches from t on turned away, 1 a byte; NULL: not to be asked */
#pragma GCC push_options
#pragma GCC optimize("Os")
NI const uint8_t *faces(const dc_nm1_t *const h, const dc_nnmesh_pk_t *const t, const uint32_t nt) {
    const dc_rows_t *const r = S.r;
    if (((h->fmt & DC_NM1_DIR) == 0) | (r->cull == PVR_CULLING_SMALL) | r->orth | (nt > DC_FACE_MAX)) return NULL;
    const int8_t *const d = dc_face_dirs(h) + 5 * (t - dc_nm1_batches(h));
    __builtin_prefetch(d);
    if ((FB.gen ^ r->gen) | (FB.cull ^ r->cull)) { FB.gen = r->gen; FB.cull = r->cull; FB.ok = (uint32_t)dc_face_eye(FB.E, r->R, r->cull == PVR_CULLING_CW, GSC); }
    if (!FB.ok) return NULL;
    const float i = iroot(h->grid[3]);
    dc_face_grid(&FB.f, FB.E, h->grid, i * i);
    dc_face_m(&FB.f, d, t->q, nt);
    return FB.f.m;
}
#pragma GCC pop_options
/* whole()'s last answer for a mesh drawn next: r, gen: its rows, r NULL: not for another caller.  in; the depth range it was given with: strip_run's first layer for the second (the same rows, area and
 * mesh; the range only grows, but in another scene (no room between the layers) it is that one's), dc_strip_rec's for dc_strip_run */
static struct { uint32_t in; float lo, hi; const dc_rows_t *r; uint32_t gen, wgen; } L1;
AI uint32_t whole_l1(const dc_nm1_t *const h, const uint32_t nc) { return L1.r == S.r && !((L1.gen ^ S.r->gen) | (L1.wgen ^ S.wgen)) && S.qlo <= L1.lo && S.qhi >= L1.hi ? L1.in : whole(h, nc); }
NI uint32_t lit_in(const dc_nm1_t *h, uint32_t fam, const dc_nnmesh_pk_t *t, uint32_t nt, const uint32_t **pp, int st);
/* q: a kept lit mesh (dc_strip_lit): state, rows, room and whole()'s answer are there, v's registers are not touched */
AI uint32_t strip_run(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2], const uint32_t c0, const dc_tp_t *const q) {
    const float *const grid = h->grid;
    const uint32_t lit = fam & DC_STRIP_LIT, nc = (fam & 7) == DC_STRIP_NC, key = lit ? fam | FMT_KEY(h) << 8 : fam, sw = lit ? 6 : 5;
    static const uint8_t P2[2][2] = { { 36, 187 }, { 36, 191 } };
    const uint8_t *const pcs = fam & DC_STRIP_TWO ? P2[fam >> 5 & 1] : PC[(fam >> 3 & 7) | nc << 3];
    const uint32_t first = pcs[0], cont = pcs[1];
    /* the packet's GIF tags (dc_vu1.c nm_ht); the opening one's NLOOP asks for ROOM entries */
    enum { ROOM = NEAR_MAX + 3 * DC_NM1_VMAX };
    static const uint32_t rt[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, 0x300E4000u, 0x412u, 0 };
    const uint32_t pc = q ? 0 : v->tpc & 0x7FF;
    int st = 0;                                                   /* != 0: no strip batch open yet */
    if (__builtin_expect((((pc != first) & (pc != cont)) | (uint32_t)(dc_vu1_ta_on == 0)) & (uint32_t)(q == NULL), 0)) { ST(dc_strip_stats.r_state++); return 0; }
    int32_t fr = 0;                                               /* entries left in unused chunks, at least (0: not known) */
    if (q) { st = 3; fr = KEPT; }
    else if (!dc_vu1_ta_sopen && (fr = gs_pvr_vu_run(0x1C, &S, (int)(pair > ROOM ? pair : ROOM)))) { st = 3; pair = 0; }
    else if (!dc_vu1_ta_sopen && (st = gs_pvr_vu_state(rt)) <= 0) {
        if (!st) { ST(dc_strip_stats.r_state++); return 0; }
        const uint32_t *p = *pp;                                  /* nothing of this state is drawn: all batches done, before matrices, strips, room */
        for (uint32_t i = 0; i < nt; i++) p += sw * (t[i].ns >> 26);
        *pp = p;
        ran(v, fam, nc, pc, first, cont, top[(c0 + nt - 1) & 1]);
        ST(dc_strip_stats.undrawn += nt);
        drew = 1;                                                 /* (strip_two: the second layer may) */
        L1.lo = -3.0e38f;                                         /* (and asks whole() itself: L1 is an earlier mesh's) */
        return nt;
    }
    __builtin_prefetch(t);                                        /* (the first batches, read behind the rows and the planes) */
    if (!q && (STALE(v, key) | (lit & (uint32_t)(SLr != S.r) << 3)) && !rows(v, key)) { ST(dc_strip_stats.r_rows++); return 0; }   /* (a kept mesh's lights may be the last made) */
    __builtin_prefetch(*pp);
    const uint32_t la = lit ? SL.a : 0;                           /* (an entry's z is 0 there) */
    const uint32_t cull = S.r->cull != PVR_CULLING_SMALL;            /* its own TA batch, under a header with the culling */
    if (dc_vu1_ta_sopen && (cull || (fr = (int32_t)dc_vu1n_run_room(rt)) < ROOM)) {   /* no room, the chunk just full, another state's batch: a new one below, never the kernels (layers share a path) */
        if ((fr = gs_pvr_vu_run(0x1C, &S, (int)(pair > ROOM ? pair : ROOM)))) { st = 3; pair = 0; }
        else if (dc_vu1_ta_sopen) gs_pvr_vu_shut();
    }
    if (!dc_vu1_ta_sopen && st != 3) {
        if (!st && (st = gs_pvr_vu_state(rt)) <= 0) { ST(dc_strip_stats.r_state++); return 0; }   /* (a batch was open) */
        if (gs_pvr_vu_room(pair > ROOM ? pair : ROOM)) ST(dc_strip_stats.room++);
        pair = 0;
    }
    if (cull & (uint32_t)(st != 3)) gs_pvr_vu_cull(S.r->cull);
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    uint32_t in;                                                  /* whole()'s W_IN: no planes, no range, no batch looked at */
    const float *pe = NULL;                                       /* W_DEEP: edge_planes' end */
    {
        float r6[6] __attribute__((aligned(8)));
        float *r = S.nw;
        int w = 1;
        if (__builtin_expect(st != 3, 0)) { r = r6; w = gs_pvr_vu_window(rt, r); S.qlo = 3.0e38f; S.qhi = -3.0e38f; if (w) { S.qlo = r[4]; S.qhi = r[5]; } }
        const u32a *const R = (const u32a *)r, *const Q = (const u32a *)S.win, *const N = (const u32a *)S.nw;
        in = 0;
        if (q) in = S.r->wok == S.wgen ? q->in : 0;
        else if ((fam & DC_STRIP_LAYER2) && S.qlo <= L1.lo && S.qhi >= L1.hi) in = L1.in;
        else if (((uint32_t)w & (S.r->orth ^ 1)) && !((R[0] ^ N[0]) | (R[1] ^ N[1]) | (R[2] ^ N[2]) | (R[3] ^ N[3]))) in = whole_l1(h, nc);
        L1.r = NULL;
        L1.in = in; L1.lo = S.qlo; L1.hi = S.qhi;
        if ((in & W_OUT) && nt == h->nb && !q) {                        /* (a part of it: batch by batch) */
            *pp += sw * h->nv;
            ran(v, fam, nc, pc, first, cont, top[(c0 + nt - 1) & 1]);
            ST(dc_strip_stats.runs++; dc_strip_stats.batches += nt; dc_strip_stats.out += nt);
            return nt;
        }
        if ((in >> 3 & (uint32_t)(lit != 0) & (S.r->orth ^ 1) & (uint32_t)((st == 0) | (st == 3))) && fr >= (int32_t)(ROOM + TA_CHUNK + h->nv)) {
            const uint32_t c = lit_in(h, fam, t, nt, pp, st);
            if (c && !q) ran(v, fam, nc, pc, first, cont, top[(c0 + c - 1) & 1]);
            return c;
        }
        const uint32_t deep = in & W_DEEP, cut = in >> 4;
        in &= W_IN;
        if (deep) { if (!in) pe = edge_planes(grid, cut); }
        else if (__builtin_expect((uint32_t)(S.grid != grid) | (uint32_t)(S.wk != w)
            | (w ? (R[0] ^ Q[0]) | (R[1] ^ Q[1]) | (R[2] ^ Q[2]) | (R[3] ^ Q[3]) : 0), 0)) planes(grid, w ? r : NULL);
        if (S.r->orth) { S.qlo = 1.0e-30f; S.qhi = 3.0e38f; }        /* (no samples for the depth fit) */
        if (!deep) range();
    }
    if (__builtin_expect(S.zf != k->zf, 0)) S.tgen = ~0u;         /* (a batch cut into two scenes) */
    if (st == 3) uv_max(h, fam);
    const uint8_t *const fb = faces(h, t, nt);
    const dc_nnmesh_pk_t *const t0 = t, *const te = t + nt;
    const uint32_t *p = *pp;
    uint32_t *d = k->d, *dend = k->dend, *last = !st && k->pre == 3 ? k->last : NULL;
    uint32_t nd = 0, ne = 0, nv = 0, am = 256, xm = 0, lu = 0, lb = 0, ncut = 0;   /* am: the smallest alpha accepted (S.av is 1 at least: 0 only if a batch has it); xm: XMTRX stays ours; lu, lb: units, units - strips drawn whole; ncut: vertices of the cut batches */
    const uint32_t *lc = NULL;                                    /* the last drawn vertex's colour */
    const dc_nnmesh_pk_t *tk = NULL; uint32_t ok = 0;             /* a batch looked at already, its tests */
    for (; t < te; t++) {
        const uint32_t ns = t->ns, n = ns >> 26, z = (uint8_t)t->z | la, *const pos = p, *const pn = p + sw * n;
        __builtin_prefetch(t + 4);                                /* (two batches a line) */
        uint32_t near = 0, behind = 0;                            /* near: to be cut (near plane, clipper's window) */
        if (fb && fb[t - t0]) { p = pn; ST(dc_strip_stats.away++); continue; }
        float w0 = 0.0f, w1 = 0.0f;                               /* (a: the sphere's nearest and farthest w) */
        const uint32_t o = in ? 1 : t == tk ? ok : pe ? over(t, pe) : tests(t);
        uint32_t a = o & 6;
        if (__builtin_expect(o != 1, 0)) {
            if ((uint32_t)(o > 7) & (uint32_t)!(o & (nc ? 6 : 2))) { p = pn; ST(dc_strip_stats.out++); continue; }     /* beyond an edge, and neither the far limit nor the near one ends the run (scan's stop) */
            if (a) {
                const float w = ((S.G[2][0] * (float)t->q[0] + S.G[2][1] * (float)t->q[1]) + S.G[2][2] * (float)t->q[2]) + S.G[2][3], e = (float)t->r * S.n + S.e;
                w0 = w - e; w1 = w + e;
                if (!(w1 < S.r->hi)) { ST(dc_strip_stats.r_far++); break; }
                behind = !(w0 > S.r->lo);
                if (behind & nc) {
                    if (!in_front(pos, n, sw, &w0, &w1)) { ST(dc_strip_stats.r_near++); break; }
                    behind = 0;
                }
                if (behind) {
                    if (w1 < S.r->lo) { p = pn; ST(dc_strip_stats.behind++); continue; }
                }
                if (o >> 3) { p = pn; ST(dc_strip_stats.out++); continue; }
                near = behind || (w0 < S.gk * (float)t->r && !inwin(t, grid));
            }
            if (__builtin_expect(near & S.r->orth, 0)) { ST(dc_strip_stats.r_near++); break; }   /* (cut has the depth from w only) */
            if (near) {                                           /* (scan's: in an open run) */
                uint32_t e = 0;
                const uint32_t l = (uint32_t)((o & 6) == 4) & (uint32_t)((nc | (uint32_t)st | (S.tgen ^ dc_vu1n_fb_gen)) == 0) ? near_look(t, pos, grid, sw, &e) : boxed(t, grid, (st | (int)(S.tgen ^ dc_vu1n_fb_gen)) == 0);
                if (e) xm = 0;
                if (l == 1) { p = pn; ST(dc_strip_stats.out++); continue; }
                if (l) near = a = 0;                              /* like any other */
            }
            if (!(o & 1) && !near && small(t, grid)) { p = pn; ST(dc_strip_stats.small++); continue; }
        }
        if (__builtin_expect(st | (int)(S.tgen ^ dc_vu1n_fb_gen), 0)) {
            if (__builtin_expect(st == 3, 1)) { gs_pvr_vu_run_open(k, &S); d = k->d; dend = k->dend; if (S.av < am) am = S.av; if (lit) lit_k(k); }
            else if (st) {
                if (!dc_vu1n_run_open(ro, st)) { if (gs_pvr_vu_low(ROOM)) ST(dc_strip_stats.r_room++); else ST(dc_strip_stats.r_state++); break; }
                d = k->d; dend = k->dend;
            }
            if (S.tgen != dc_vu1n_fb_gen) consts(k);
        }
        const float wn = behind ? S.r->lo : w0;
        const uint32_t np = a && beyond_q(k, wn, w1);
        if (__builtin_expect(np | (uint32_t)(z < am), 0)) {    /* a new alpha minimum, a depth outside the known range: gs_pvr's answer */
            k->npos = np ? n : 0; k->ndraw = n - 2; k->amin = z;
            if (last) { k->pre = 3; k->last = last; }
            if (!gs_pvr_vu_fuse_done(k, n)) { if (st) { gs_pvr_vu_cancel(); dc_vu1_ta_sopen = 0; } ST(dc_strip_stats.r_done++); break; }
            if (z < am) am = z;
            if (np) { S.qlo = k->qlo; S.qhi = k->qhi; range(); }
        }
        if (a) near_q(wn);
        if (st == 3) st = 0;
        if (last) last[0] = EOL;                                  /* (the strip the old path left open) */
        last = NULL;
        p = pn;
        nd++; nv += n;
        if (xm == 0) { xm = lit ^ DC_STRIP_LIT; dc_strip_xm(S.M); }
        if (__builtin_expect(near, 0)) {
            ST(dc_strip_stats.near++);
            ta_look(k->dend);
            const uint32_t e = near_batch(k, &d, pos, n, ns & 0x3FFFFFFu, behind);
            if (e) ta_look(k->dend);
            ncut += n; ne += e;
            if (dend != k->dend) { fr -= (int32_t)((e / TA_CHUNK + 1) * TA_CHUNK); dend = k->dend; }
        } else {
            /* the batches behind it that need nothing else go with it: one call of each loop a chunk.  A batch across the chunk's end is cut there, the rest first in the next one */
            const uint32_t *q = pos;
            uint32_t ss = (ns & 0x3FFFFFFu) | 1u << n, un = n, xe = 0, more = 1;   /* the batch at hand: its strips, entries left of it (0: none) */
            for (;;) {
                uint32_t ends[TA_CHUNK / 3 + 4], *cp = ends, m = 0;
                const uint32_t left = (uint32_t)(dend - d) >> 3;
                for (;;) {
                    if (un > left - m) break;
                    *cp++ = ss >> 1; m += un; un = 0;
                    if (!more) break;
                    const dc_nnmesh_pk_t *const u = t + 1;
                    if (u >= te || ((uint8_t)u->z | la) < am || (fb && fb[u - t0]) || ((u->ns >> 26) > left - m && fr < ROOM)   /* (no new chunk before the room is asked for: behind this batch) */
                        || (!in && (tk = u, ok = pe ? over(u, pe) : tests(u)) != 1 && !(ok == 5 && close_by(u))
                            && !(((ok | 1) == 5) & (uint32_t)((nc | S.r->orth) == 0) && near_look(u, q + sw * m, grid, sw, &xe) == 2))) { more = 0; break; }
                    __builtin_prefetch(u + 3);
                    const uint32_t us = u->ns;
                    lu += t->z >> 8 & 15; lb += t->z >> 12;
                    un = us >> 26; ss = (us & 0x3FFFFFFu) | 1u << un;
                    nv += un; nd++; t = u;
                }
                const uint32_t f = un ? left - m : 0;             /* of the batch at hand, still in this chunk */
                if (f) { *cp++ = ((ss & ((1u << f) - 1u)) | 1u << f) >> 1; m += f; ss >>= f; un -= f; }
                if (m) {
                    *cp = 0;
                    if (__builtin_expect(xe != 0, 0)) { dc_strip_xm(S.M); xe = 0; }
                    const int own = !lit && S.u16 == 2;
                    (own ? dc_strip_h : S.fn)(&S.k, q, d, ends);
                    if (lit) for (uint32_t i = 0, g = fam & DC_STRIP_ENV ? LIGHT_MAX : m; i < m; i += g) light(q + sw * i, d + 8 * i, m - i < g ? m - i : g);
                    if (!own && POST) post(d, m);
                    if (__builtin_expect(S.od, 0)) zdep(q, d, m, sw);
                    d += 8 * m; q += sw * m; ne += m;
                }
                if (!un) break;
                if (f && !(ss & 1)) d[-8] = 0xE0000000u;          /* (the strip goes on) */
                k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend;
                fr -= (int32_t)TA_CHUNK;
                if (fr < ROOM) more = 0;                          /* the room is asked for again behind this batch */
                if (lit) dc_strip_xm(S.M);                        /* (light has its own) */
            }
            p = q; lc = lit ? NULL : p - 1;
            lu += t->z >> 8 & 15; lb += t->z >> 12;
#ifndef DC_NOSTATS
            {   /* the mesh packet's units are the strips' (assets/tools/sno/afs_plugin.py) */
                static uint32_t bad;
                const uint32_t n = t->ns >> 26, u = t->z >> 8 & 15, a = 40 * n - (k->vs * (n + 2 * (t->z >> 12)) + 12 * u), b = less((t->ns & 0x3FFFFFFu) | 1u << n, n, k->vs);
                if (u && a != b && ++bad <= 4) printf("PVR-GUARD mesh packet's strip units #%lu: %04x, strips %08lx\n", (unsigned long)bad, t->z, (unsigned long)t->ns);
            }
#endif
        }
        ROOM_CHK(fr);
        if (__builtin_expect(fr < ROOM, 0)) {                     /* the lists' room again, the batch's first packet (fr is 0) */
            k->d = d; dc_vu1_ta_sopen = 1; st = 0;
            if ((fr = (int32_t)dc_vu1n_run_room(rt)) < ROOM) { t++; again = 1; break; }
            d = k->d; dend = k->dend;
        }
    }
    NQ.r = NULL;                                                  /* (as plain_go) */
    const uint32_t c = (uint32_t)(t - t0);
    drew |= nd;
    if (nd) k->d = d;
    if (ne) {
        const uint32_t *const e = d - 8;
        uint32_t *const f = dc_vu1n_fb_last;                      /* the GS vertex registers at the batch's end */
        k->last = d - 8; k->pre = 3; k->nput += ne; k->ntri += nv - 2 * nd;
        far_to(d, ne, am);
        if (lu) *k->less += 40 * (nv - ncut) - (k->vs * (nv - ncut + 2 * lb) + 12 * lu);   /* (less(), summed: the packet has each batch's units; an older converter's has none: nothing is taken off) */
        const uint32_t cl = lc ? *lc : e[6];
        f[0] = S.u16 ? e[4] & 0xFFFF0000u : e[4]; f[1] = S.u16 ? e[4] << 16 : e[5]; f[2] = S.r->orth ? 0x3F800000u : fu(((const f32a *)e)[3] * S.zi); f[3] = 0; f[4] = cl >> 17 & 127; f[5] = cl >> 9 & 127; f[6] = cl >> 1 & 127; f[7] = lit ? la : cl >> 25;
        f[8] = f[9] = f[10] = f[11] = 0;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
#ifndef DC_NOSTATS
        if (dc_vu1n_bfp.prog != dc_vu1_cur_prog) dc_vu1n_bf_flush();
        dc_vu1n_bfp.np += nd; dc_vu1n_bfp.tri += nv - 2 * nd;
#endif
    }
    if (!c) return 0;
    *pp = p;
    if (!q) ran(v, fam, nc, pc, first, cont, top[(c0 + c - 1) & 1]);
    ST(dc_strip_stats.runs++; dc_strip_stats.batches += c; dc_strip_stats.verts += nv; dc_strip_stats.entries += ne;
       if (lit) { dc_strip_stats.lruns++; dc_strip_stats.lbatches += c; dc_strip_stats.lverts += nv; });
    return c;
}
NI uint32_t runs(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2], const dc_tp_t *const q) {
    uint32_t c = 0;
    do {
        again = 0;
        c += strip_run(v, fam, h, t + c, nt - c, pp, top, c, q);
        if (S.r->cull != PVR_CULLING_SMALL) gs_pvr_vu_cull_end();
    } while (__builtin_expect((again != 0) & (uint32_t)(c < nt), 0));
    return c;
}
/* A program's two layers: its PRMODE packets (mem[504..505]; the second one's value is the upper half of the first's) */
NI void layer(dc_vu1_t *v, const int two) {
    dc_vq_t *const m = v->mem;
    if (two) { m[222] = m[504]; m[223] = m[505]; m[223].u[0] = m[505].u[1]; }
    dc_vu1n_xgkick(v, two ? 222 : 504);
}
/* what can refuse the second layer alone is asked before the first one is drawn (the program draws both again): one A+D, PRMODE; ABE with an alpha under 1; no
 * depth test or no depth written by the first: the last one drawn is seen, so the order is the program's; q of the second uv not 1 (plain: they are M (s, t, 1, 1), not E (n, 1)), its lights.
 * The geometry, the target and the depth range are the first one's */
NI int two_ok(const dc_vu1_t *v, const uint32_t plain) {
    const dc_vq_t *const m = v->mem;
    if ((dc_vu1_ta_on == 0) | (gs_pvr_vu_depth() == 0) | ((m[504].u[0] & 0x7FFF) != 1) | (m[504].u[2] != 0xE) | (m[505].u[2] != 0x1B)
        | (m[505].u[0] >> 6 & (uint32_t)!((m[1023].f[3] * m[497].f[3] >= 128.0f) & (m[499].f[2] >= 128.0f)))) { ST(dc_strip_stats.r_state++); return 0; }
    S.r->fam = 0;                                                    /* (lights: SL is no longer what rows made) */
    if (((m[1012].u[2] | m[1013].u[2] | (plain ? 0 : m[1014].u[2])) << 1) | (fu(m[1014].f[2] + m[1015].f[2]) ^ 0x3F800000u) | (uint32_t)!lights(v, 1)) { ST(dc_strip_stats.r_env++); return 0; }
    return 1;
}
/* The batches at ns (one word each step) drawn as one slice, first layer then second: as many as get the room of both layers at once, or a cut of the pool could fall between
 * them (no destination alpha, no depth of the first layer).  8 chunks with gs_pvr_vu_room's 16 entries, as the largest packet: the streamed scene's budget (ta_lim) can be under the 25 that
 * three quarters of the pool ask for, and then no spill and no new lists make the room: a cut in every update (stage 0x2E) */
enum { SLICE_X = 2 * 128 + NEAR_MAX + 3 * DC_NM1_VMAX, SLICE_V = (8 * 128 - 16 - SLICE_X) / 2 };       /* entries: what may stay unused in chunks, strip_run's ROOM (or its second layer asks again); vertices */
NI uint32_t slice(const uint32_t *ns, const uint32_t step, const uint32_t nb, const uint32_t blend) {
    const uint32_t f = ta_free_chunks(), v = (f > 10) & !blend ? ((f < 18 ? f - 2 : 16) * TA_CHUNK - 16 - SLICE_X) / 2 : SLICE_V;   /* more where the pool has it free (but the chunk of the list and that of gs_pvr_vu_room): two runs, states and headers less a slice.  Not where the first layer blends: behind its translucent texels the second one's order shows */
    uint32_t n = 0, c = 0;
    for (; c < nb && n + (*ns >> 26) <= v; c++, ns += step) n += *ns >> 26;
    pair = 2 * n + SLICE_X;
    return c;
}
/* 95a108bb / bca5ca92, 03863a48 / 1ff34e24 (rigid, lit, no near-plane clip) send each batch twice: as db955cfa does, then with other colour factors and caps and uv = M (s, t, 1, 1) / E (n, 1),
 * M, E = mem[1012..1015].  As skin_two: per slice all batches of the first layer, then all of the second, one GS state each */
NI uint32_t strip_two(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *const t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2]) {
    const uint32_t env = fam & DC_STRIP_ENV, one = fam ^ env;
    if (dc_vu1_cnew) { ST(dc_strip_stats.r_rows++); return 0; }   /* its matrix and fog are the init's: other ones in memory by now */
    if (!two_ok(v, env == 0)) return 0;
    uint32_t done = 0, nb, c;
    do {
        const uint32_t *const p = *pp, pc = v->tpc, tops = v->tops, tb[2] = { top[done & 1], top[~done & 1] };
        const dc_nnmesh_pk_t *const b = t + done;
        nb = slice(&b->ns, sizeof *b / 4, nt - done, v->mem[505].u[0] & 64); drew = 0;
        layer(v, 0);
        c = runs(v, one, h, b, nb, pp, tb, NULL);
        pair = 0;
        if (!c) break;
        if ((pc & 0x7FF) == 36) memcpy(v->vf[28], &v->mem[1012], 64);     /* (loaded by the first batch) */
        if (drew) {                                               /* (else outside or small, every one) */
            const uint32_t c1 = c;
            v->tpc = pc; *pp = p;
            layer(v, 1);
            c = runs(v, fam | DC_STRIP_LAYER2, h, b, c1, pp, tb, NULL);
            ST(dc_strip_stats.half += c1 - c);
            if (!c) { v->tpc = pc; v->tops = tops; }              /* (a layer that draws nothing took all its batches) */
        }
        done += c;
    } while (c == nb && done < nt);
    return done;
}
/* whose entries are in the open batch from here on (dc_vu1_ta.h own): the ones before are taken first */
AI void mine(const uint32_t on) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (__builtin_expect(k->zf != 1.0f, 0) && dc_vu1_ta_sopen) gs_pvr_vu_steps(k);
    k->own = on;
}
uint32_t dc_strip_run(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const uint32_t top[2]) {
    DC_TP_SYNC();
    if (dc_vu1_ta_sopen && (gs_pvr_vu_fgen & 7) == 4) gs_pvr_vu_shut();   /* (a run with the table's fog, gs_pvr_vu_run_open: a new one asks again, under the same header if it may) */
    mine(1);
    const uint32_t c = fam & DC_STRIP_TWO ? strip_two(v, fam, h, t, nt, pp, top) : runs(v, fam, h, t, nt, pp, top, NULL);
    mine(0);
    return c;
}

/* dc_strip_run for nearly every mesh (rigid, vertex colours, one layer; an open batch is ended first): gs_pvr_vu_run's state, a loop for the batches that are plainly inside, everything
 * else in plain_rare.  strip_run's result to the bit; what only that one does ends the run, and it goes on from there (dc_vu1.c dc_nnmesh_run).
 * The constants hold for the run: the depth step (k->zf) and dc_vu1n_fb_gen change only where a batch opens. VF16, VI6 and VI7 are not left as ran() leaves them:
 * the caller asks dc_vu1_noted != 0 */
typedef struct { uint32_t *d, *dend; int32_t fr; uint32_t ne, nv, nd, ncut, lu, lb, am, kept; } plain_t;    /* d NULL: no batch open yet; the rest as in strip_run */
#pragma GCC push_options
#pragma GCC optimize("Os")
/* before the first batch drawn */
NI void plain_open(plain_t *const L) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    gs_pvr_vu_run_open(k, &S);
    L->d = k->d; L->dend = k->dend; L->am = S.av;
    dc_strip_xm(S.M);
}
/* a batch to be cut (ns: its word), its nearest w w0 */
NI void near_put(plain_t *const L, const uint32_t *const pos, const uint32_t ns, const float w0, const uint32_t behind) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    const uint32_t n = ns >> 26;
    near_q(w0);
    ta_look(k->dend);
    const uint32_t e = near_batch(k, &L->d, pos, n, ns & 0x3FFFFFFu, behind);
    if (e) ta_look(k->dend);
    L->nd++; L->nv += n; L->ncut += n; L->ne += e;
    if (L->dend != k->dend) { L->fr -= (int32_t)((e / TA_CHUNK + 1) * TA_CHUNK); L->dend = k->dend; }
}
/* 0: the run ends before this batch; 1: done, not drawn or cut; 2: drawn whole */
NI uint32_t plain_rare(plain_t *const L, const dc_nnmesh_pk_t *const t, const uint32_t *const pos, const uint32_t o, const float *const grid) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    const uint32_t ns = t->ns, n = ns >> 26, z = (uint8_t)t->z;
    uint32_t a = o & 6, near = 0, behind = 0;
    float w0 = 0.0f, w1 = 0.0f;
    if (a) {
        const float w = ((S.G[2][0] * (float)t->q[0] + S.G[2][1] * (float)t->q[1]) + S.G[2][2] * (float)t->q[2]) + S.G[2][3], e = (float)t->r * S.n + S.e;
        w0 = w - e; w1 = w + e;
        if (!(w1 < S.r->hi)) return 0;
        behind = !(w0 > S.r->lo);
        if (behind & (uint32_t)(S.r->fam == DC_STRIP_NC)) { if (!in_front(pos, n, 5, &w0, &w1)) return 0; behind = 0; }
        if (behind && w1 < S.r->lo) return 1;
    }
    if (o >> 3) return 1;
    if (a) near = behind || (w0 < S.gk * (float)t->r && !inwin(t, grid));
    if (!(o & 1) && !near && small(t, grid)) return 1;
    if (!L->d) {
        plain_open(L);
        if (near && boxed(t, grid, 1) == 2) near = a = 0;         /* (scan asked before the run was open) */
    }
    const float wn = behind ? S.r->lo : w0;                       /* (as strip_run) */
    const uint32_t np = a && beyond_q(k, wn, w1);
    if (np | (uint32_t)(z < L->am)) {
        k->npos = np ? n : 0; k->ndraw = n - 2; k->amin = z;
        if (!gs_pvr_vu_fuse_done(k, n)) {
            if (!L->nd) { gs_pvr_vu_cancel(); dc_vu1_ta_sopen = 0; L->d = NULL; }
            return 0;
        }
        if (z < L->am) L->am = z;
        if (np) { S.qlo = k->qlo; S.qhi = k->qhi; range(); }
    }
    if (near) { near_put(L, pos, ns, wn, behind); return 1; }
    if (a) near_q(wn);
    uint32_t *d = L->d;
    L->nd++; L->nv += n;
    {
        const uint32_t ss = (ns & 0x3FFFFFFu) | 1u << n;
        uint32_t m = (uint32_t)(L->dend - d) >> 3, i = 0;
        if (m < n) {                                              /* across the chunk's end: m entries, the rest in the next one */
            if (m) {
                strip1(pos, d, (ss & ((1u << m) - 1u)) | 1u << m);
                if (POST) post(d, m);
                d += 8 * m;
                if (!(ss >> m & 1)) d[-8] = 0xE0000000u;          /* (the strip goes on) */
            }
            k->d = d; d = gs_pvr_vu_grow(k); L->dend = k->dend; L->fr -= (int32_t)TA_CHUNK;
            i = m;
        }
        strip1(pos + 5 * i, d, ss >> i);
        if (POST) post(d, n - i);
        d += 8 * (n - i);
        L->ne += n; L->lu += t->z >> 8 & 15; L->lb += t->z >> 12;
    }
    L->d = d;
    return 2;
}
enum { ROOM = NEAR_MAX + 3 * DC_NM1_VMAX };                       /* strip_run's */
/* the GS vertex registers at the end of plain_go's batch, from its last vertex: the entry, its colour before the state's */
static struct { const uint32_t *e, *c; uint32_t m; } LR;       /* m: u's bits of the entry's word */
void dc_strip_regs(void) {
    const uint32_t *const e = LR.e;
    if (!e) return;
    uint32_t *const f = dc_vu1n_fb_last;
    const uint32_t cl = *LR.c;
    LR.e = NULL;
    f[0] = e[4] & LR.m; f[1] = ~LR.m ? e[4] << 16 : e[5]; f[2] = fu(((const f32a *)e)[3] * S.zi); f[3] = 0; f[4] = cl >> 17 & 127; f[5] = cl >> 9 & 127; f[6] = cl >> 1 & 127; f[7] = cl >> 25;
    f[8] = f[9] = f[10] = f[11] = 0;
}
/* batches side by side in the records and in one chunk go to the vertex loop together: there the next one costs some 6 cycles, a call of its own about 100 */
enum { ENDS = TA_CHUNK / 3 + 3 + 32 };                           /* (32: batches before the last chunk, plain_rest; the rest: that chunk's, a cut batch's part, the 0) */
typedef struct { const uint32_t *r, *lc; uint32_t *d, *e, *c, o; const uint8_t *tb; const dc_nnmesh_pk_t *t0; uint32_t ends[ENDS]; } chain_t;       /* first record, the last one's colour of those scan has drawn or NULL, first entry, the end of the entries and of the words so far, tests() of the batch that is no more in it; dc_strip_sh4.c's words (a batch has 3 entries or more, afs_plugin.py's unit count fails with fewer; the rest of one at the chunk's start may have 1: 1 + 42 + 1 words and the 0) */
/* drawn, what q holds; returns the record behind it */
NI const uint32_t *chain(chain_t *const q, plain_t *const L) {
    uint32_t *const d = q->e, *const c = q->c;
    const uint32_t n = (uint32_t)(d - q->d) >> 3;
    *c = 0;
    L->nd += (uint32_t)(c - q->ends); L->ne += n; L->nv += n; L->d = d;
    if (__builtin_expect(S.u16 == 2, 0)) dc_strip_h(&S.k, q->r, q->d, q->ends);
    else { S.fn(&S.k, q->r, q->d, q->ends); if (POST) post(q->d, n); }
    return q->r + 5 * n;
}
/* a batch of n records that is not drawn, behind those in q: these go first, for their records lie side by side, and q begins again behind it */
static __attribute__((noinline)) void chain_on(chain_t *const q, plain_t *const L, uint32_t *const d, uint32_t *const c, const uint32_t n) {
    q->e = d; q->c = c;
    const uint32_t *const p = chain(q, L);
    q->lc = p - 1; q->r = p + 5 * n; q->d = d;
}
/* the batches from t on that need no look (pe: edge_planes' end, S.p[0]: no edge crossed, tests() is 1; NULL: all of tests()) and end in this chunk go into q; returns the first that does not, or te.  f: faces()' answers from t on */
NI const dc_nnmesh_pk_t *scan(chain_t *const q, plain_t *const L, const uint8_t *f, const dc_nnmesh_pk_t *t, const dc_nnmesh_pk_t *const te, const float *const pe, const float *const grid) {
    uint32_t *d = q->e, *c = q->c, *const dend = L->dend;
    const uint32_t am = L->am;
    const uint32_t stop = (S.r->fam & 7) == DC_STRIP_NC ? 6 : 2;   /* (a batch at the far limit ends the run; at the near plane too where the program does not cut) */
    uint32_t o = 1, a = 0, b = 0, xm = 0;
    const uint8_t *const tb = q->tb;                              /* balls()' answers, or NULL */
    const dc_nnmesh_pk_t *const tq = q->t0;
    for (; t < te; t++) {
        const uint32_t ns = t->ns, n = ns >> 26, z = t->z;
        uint32_t *const e = d + 8 * n;
        __builtin_prefetch(t + 4);                                /* (two batches a line) */
        if (f && *f++) {
            ST(dc_strip_stats.away++);
            goto skip;                                            /* (as beyond an edge) */
        }
        if (tb) {                                                 /* (most: no number of the batch is read) */
            o = tb[t - tq];
            if (o == 1) goto take;
            if ((uint32_t)(o > 7) & (uint32_t)!(o & stop)) goto skip;
        }
        if (pe != S.p[0]) {
            if (!tb) o = pe ? over(t, pe) : tests(t);
            if (o != 1 && !(o == 5 && close_by(t))) {
                if (!((uint32_t)(o > 7) & (uint32_t)!(o & stop))) {
                    if ((o & 6) != 4 || stop != 2) break;
                    const uint32_t l = near_look(t, q->r + 5 * ((uint32_t)(d - q->d) >> 3), grid, 5, d ? &xm : NULL);
                    if (l == 2) goto take;
                    if (!l) break;
                }
                goto skip;                                        /* beyond an edge */
            }
        take:
            o = 1;
        }
        if (e > dend) break;
        if ((uint8_t)z < am) break;
        *c++ = ((ns & 0x3FFFFFFu) | 1u << n) >> 1;
        d = e; a += z >> 8; b += z >> 12;
        continue;
    skip:
        if (c == q->ends) q->r += 5 * n;
        else {
            if (xm) { xm = 0; dc_strip_xm(S.M); }
            chain_on(q, L, d, c, n);
            c = q->ends;
        }
    }
    if (xm) dc_strip_xm(S.M);
    q->e = d; q->c = c; q->o = o;
    L->lu += a - 16 * b; L->lb += b;
    return t;
}
/* the end of plain_go's run, c batches done; lc: the last drawn vertex's colour */
NI void plain_end(const plain_t *const L, const uint32_t *const lc, const uint32_t c) {
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    uint32_t *const d = L->d;
    if (L->nd) k->d = d;
    if (L->ne) {                                                   /* (as strip_run) */
        const uint32_t *const e = d - 8;
        const uint32_t nv = L->nv - L->ncut;
        k->last = d - 8; k->pre = 3; k->nput += L->ne; k->ntri += L->nv - 2 * L->nd;
        far_to(d, L->ne, L->am);
        if (L->lu) *k->less += 40 * nv - (k->vs * (nv + 2 * L->lb) + 12 * L->lu);
        LR.e = e; LR.c = lc ? lc : e + 6; LR.m = S.u16 ? 0xFFFF0000u : ~0u;
        if (!L->kept || S.r->cull != PVR_CULLING_SMALL) dc_strip_regs();      /* (kept: once behind the last one; with a culling of its own the batch ends below) */
        dc_vu1n_fb_g = dc_vu1n_fb_last; dc_vu1n_fb_n = 1;
#ifndef DC_NOSTATS
        if (dc_vu1n_bfp.prog != dc_vu1_cur_prog) dc_vu1n_bf_flush();
        dc_vu1n_bfp.np += L->nd; dc_vu1n_bfp.tri += L->nv - 2 * L->nd;
#endif
    }
    NQ.r = NULL;                                                  /* (the same records with other rows) */
    ST(dc_strip_stats.runs++; dc_strip_stats.batches += c; dc_strip_stats.verts += L->nv; dc_strip_stats.entries += L->ne);
    if (S.r->cull != PVR_CULLING_SMALL) gs_pvr_vu_cull_end();
    mine(0);
}
/* plain_go but for the meshes it does itself; L_: d set: a batch is open; fb: faces()' answers, known for kn & W_IN */
NI uint32_t plain_rest(const dc_nm1_t *const h, const uint32_t **const pp, const uint32_t kn, plain_t *const L_, const uint8_t *fb) {
#define L (*L_)
    const float *const grid = h->grid;
    const u32a *const R = (const u32a *)S.nw, *const Q = (const u32a *)S.win;
    const uint32_t in = kn & W_IN;
    const float *pe = NULL;
    if (in) pe = S.p[0];
    else if (kn & W_DEEP) pe = edge_planes(grid, kn >> 4);
    else {
        if ((uint32_t)(S.grid != grid) | (uint32_t)(S.wk != 1) | (R[0] ^ Q[0]) | (R[1] ^ Q[1]) | (R[2] ^ Q[2]) | (R[3] ^ Q[3])) planes(grid, S.nw);
        range();
    }
    const dc_nnmesh_pk_t *t = dc_nm1_batches(h), *const t0 = t, *te = t + h->nb;
    const uint32_t *p = *pp, *lc = NULL;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    if (!in) fb = faces(h, t0, h->nb);
    chain_t q;
    q.t0 = t0; q.tb = in | (uint32_t)(pe != NULL) ? NULL : balls(t0, h->nb);        /* (no batch is open yet: plain_open loads xmtrx) */
    if (q.tb && !L.d) {                                           /* one is sure to be drawn, and none before it ends the run: opened here, not after a scan() up to it */
        const uint32_t stop = (S.r->fam & 7) == DC_STRIP_NC ? 6 : 2;
        for (uint32_t i = 0; i < h->nb; i++) {
            const uint32_t o = q.tb[i];
            if (fb && fb[i]) continue;
            if (o == 1) { plain_open(L_); break; }
            if (o & stop) break;
        }
    }
    uint32_t rest = 0, rn = 0;                                    /* the part behind the chunk's end of the batch before t: its strips' ends, its entries */
    do {
        uint32_t *dend = L.dend;
        q.r = p; q.lc = NULL; q.d = q.e = L.d; q.c = q.ends;
        if (rest) { *q.c++ = rest; q.e += 8 * rn; rest = 0; }
    on:
        t = scan(&q, L_, fb ? fb + (t - t0) : NULL, t, te, pe, grid);
        p = q.r;
        uint32_t ns = 0, n = 0, m = 0, cut = 0;
        const uint32_t o = q.o;
        if (t < te) {
            const uint32_t z = t->z;
            if ((uint32_t)(o == 1) & (uint32_t)(L.d == NULL)) { plain_open(L_); continue; }        /* the first one to draw: it goes with the ones behind it */
            ns = t->ns; n = ns >> 26;
            cut = (uint32_t)(o == 1) & (uint32_t)((uint8_t)z >= L.am);
            if (cut) {                                            /* across the chunk's end */
                if (q.c - q.ends <= 32 && L.fr >= ROOM + (int32_t)TA_CHUNK && gs_pvr_vu_more(k)) {   /* mostly the next one lies behind it: no end then */
                    dend = L.dend = k->dend; L.fr -= (int32_t)TA_CHUNK;
                    p = q.r;
                    goto on;
                }
                m = (uint32_t)(dend - q.e) >> 3;                  /* m entries, the rest in the next one */
                if (m) { *q.c++ = ((ns & ((1u << m) - 1u)) | 1u << m) >> 1; q.e = dend; L.nd--; }
                L.lu += z >> 8 & 15; L.lb += z >> 12;
            }
        }
        if (q.lc) lc = q.lc;
        if (q.c != q.ends) { p = chain(&q, L_); lc = p - 1; }
        if (t >= te) break;
        t++;
        if (cut) {
            const uint32_t ss = (ns & 0x3FFFFFFu) | 1u << n;
            if (m && !(ss >> m & 1)) dend[-8] = 0xE0000000u;      /* (the strip goes on) */
            k->d = dend; L.d = gs_pvr_vu_grow(k); L.dend = k->dend; L.fr -= (int32_t)TA_CHUNK;
            rest = ss >> m >> 1; rn = n - m;
        } else if ((uint32_t)(NQ.r == p) & (uint32_t)(NL.t == t - 1) & (uint32_t)((uint8_t)t[-1].z >= L.am)) {      /* near_look has asked it all */
            near_put(L_, p, ns, NL.w0, NL.behind);
            p += 5 * n;
        } else {
            const uint32_t r = plain_rare(L_, t - 1, p, o, grid);
            if (!r) {
                if (L.d && !L.nd) { gs_pvr_vu_cancel(); dc_vu1_ta_sopen = 0; L.d = NULL; }      /* (opened for a batch behind this one) */
                t--; break;
            }
            p += 5 * n;
            if (r == 2) lc = p - 1;
        }
        if (__builtin_expect(L.fr < ROOM, 0)) te = t;             /* the lists' room again: strip_run */
    } while ((t < te) | (uint32_t)(rest != 0));
    const uint32_t c = (uint32_t)(t - t0);
    *pp = p;
    plain_end(L_, lc, c);
#undef L
    return c;
}
/* h's batches on the rows in S, fr entries in unused chunks at least; kn: keep's kin; *pp: its first record, then that of the first batch not done.  Returns the batches done.
 * Here: a mesh wholly inside, every batch of it to be drawn and in one chunk, in one call of the vertex loop; any other in plain_rest, whose code it does not touch then */
NI uint32_t plain_go(const dc_nm1_t *const h, const int32_t fr, const uint32_t **const pp, const uint32_t kn) {
    plain_t L;
#ifdef __sh__
    _Static_assert(sizeof L == 44, "plain_go: eleven words");
    {   void *e = &L + 1;                                         /* (no memset call a mesh) */
        __asm__ __volatile__("fldi0 fr0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\t"
                             "fmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0\n\tfmov.s fr0,@-%0" : "+r"(e), "=m"(L) : : "fr0"); }
#else
    memset(&L, 0, sizeof L);
#endif
    L.fr = fr; L.kept = fr == KEPT;
    const dc_nnmesh_pk_t *t = dc_nm1_batches(h);
    const uint32_t nb = h->nb;
    const uint8_t *fb = NULL;
    __builtin_prefetch(t);
    dc_vu1n_fb_k.own = 1;                                         /* mine(1), no batch open */
    uv_max(h, 0);
    NQ.r = NULL;
    if (kn & W_IN) {
        uint32_t i = nb;
        if ((fb = faces(h, t, nb)) != NULL) for (i = 0; i < nb && !fb[i]; i++) ;
        if ((i == nb) & (uint32_t)(h->nv <= TA_CHUNK)) {
            plain_open(&L);
            if (dc_nm1_all(h)->am >= L.am && ((uint32_t)(L.dend - L.d) >= 8u * h->nv
                || ((L.kept | (uint32_t)(fr >= ROOM + (int32_t)TA_CHUNK)) && gs_pvr_vu_more(&dc_vu1n_fb_k) && (L.dend = dc_vu1n_fb_k.dend, L.fr -= (int32_t)TA_CHUNK, 1)))) {
                uint32_t ends[TA_CHUNK / 3 + 3], *c = ends, a = 0, b = 0, n = 0;
                do {
                    const uint32_t ns = t->ns, z = t->z;
                    t++; n += ns >> 26; a += z >> 8; b += z >> 12;
                    *c++ = ((ns & 0x3FFFFFFu) | 1u << (ns >> 26)) >> 1;
                } while (--i);
                *c = 0;
                const uint32_t *const p = *pp;
                uint32_t *const d = L.d;
                L.nd = nb; L.ne = L.nv = n; L.lu = a - 16 * b; L.lb = b; L.d = d + 8 * n;
                if (__builtin_expect(S.u16 == 2, 0)) dc_strip_h(&S.k, p, d, ends);
                else { S.fn(&S.k, p, d, ends); if (POST) post(d, n); }
                *pp = p + 5 * n;
                plain_end(&L, p + 5 * n - 1, nb);
                return nb;
            }
        }
    }
    return plain_rest(h, pp, kn, &L, fb);
}
/* ---- meshes kept: the strips after the state of several (dc_strip_s.h) ---- */
/* A record instead of the strips, on dc_strip_plain's state.  Later nothing can be asked again (the registers and the constants are the next meshes'), so only a mesh whose
 * every batch plain_go is certain to take: no far plane in it, no alpha the state refuses, room for all of it, and with a depth beyond the range known (its sample then moves the fit
 * when the strips are made, before anything else reads it) only where gs_pvr's merge cannot refuse it (zends, gs_pvr_tp_new).  A batch
 * behind the near plane, across it or across the clipper's window is taken, but its room asked for.  0: not one to keep, nothing done; 1: nothing of it shows; 2: a record */
/* the GS Z of the rows' line (zf's, not cut to 24 bits) at both ends of the range known; 0: it falls, or leaves the 24 bits between w = b and w = f */
NI uint32_t zends(float *const o, const float b, const float f) {
    const float *const Z = S.r->R[2], *const W = S.r->R[3], a0 = fabsf(W[0]), a1 = fabsf(W[1]), a2 = fabsf(W[2]);
    const int j = a0 > a1 ? (a0 > a2 ? 0 : 2) : (a1 > a2 ? 1 : 2);
    const float A = Z[j] / W[j], B = Z[3] - A * W[3];
    o[0] = A + B * S.qlo; o[1] = A + B * S.qhi;
    return (uint32_t)(B > 0.0f) & (uint32_t)(A * f + B >= 0.0f) & (uint32_t)(A * b + B <= 16777200.0f * b);   /* (zf cuts to 24 bits: below 0 it would come back at the top) */
}
/* what a batch of n vertices may take if it is cut: 12 entries a triangle (the convex most) and 24 for rounding's; more of those only out of the chunks TP_LEFT leaves.
 * Not NEAR_MAX and a chunk each: a list fills its chunks without a gap, and eight such batches asked for more than the pool holds, so meshes near the edge were never kept */
#define NEAR_ENT(n) (12 * (n))
uint32_t dc_near_k(const float *c, const uint16_t *q, uint32_t n, float *o);      /* dc_strip_sh4.c */
static uint32_t kin, kfull;             /* keep's other answers, kept or not: whole()'s; not kept: it had no room behind the others (DC_TP_FULL) */
static dc_tp_t *kq;                     /* the last record */
/* keep's first half: what the mesh asks for, from its rows and the range known alone.  The answer: 0 and 1 are keep's, 2: ask for the record (keep_at) */
typedef struct { uint32_t need, kin, wide; float zl[2]; } keep_t;
NI uint32_t keep_geo(const dc_nm1_t *const h, const uint32_t nc, const uint32_t in, keep_t *const o_) {   /* in: whole()'s answer */
    dc_rows_t *const K = S.r;
    const float *const W = K->R[3], *const g = h->grid, s = g[3];
    o_->kin = 0; o_->wide = 0;
    if (!(S.qlo <= S.qhi)) { TP_NO(0); return 0; }                /* (no range yet) */
    if (in & W_OUT) return 1;                                     /* nothing to draw later either */
    const float lo = K->lo, qlo = S.qlo, qhi = S.qhi, gb = K->gb * s;
    uint32_t need = h->nv + 8, wide = 0;           /* (a header, a clip rectangle and the strip before it).  wide: some depth beyond the range known (0.1 % before its ends) */
    float bm, fm;                                                 /* the nearest and the farthest w drawn */
    if (in) { o_->kin = in; goto kept; }
    __builtin_prefetch(dc_nm1_batches(h));
    const float w0 = W[0] * s, w1 = W[1] * s, w2 = W[2] * s, a0 = W[0] * g[0], a1 = W[1] * g[1], a2 = W[2] * g[2], wc = ((a0 + a1) + a2) + W[3];
    const float e = (((fabsf(a0) + fabsf(a1)) + (fabsf(a2) + fabsf(W[3]))) + 65536.0f * (fabsf(w0) + fabsf(w1) + fabsf(w2))) * KSLACK, n = len3(w0, w1, w2) * 1.001f;
    {   /* the batches' w in lengths of n from lo: nearest a radius before the centre's, farthest a radius behind it.  b > lo and b > gb r: not to be cut */
        const float i = 1.0f / n, c[7] = { w0 * i, w1 * i, w2 * i, (wc - e - lo) * i, gb * i, nc ? -3.0e38f : -2.0f * e * i, lo * i };
        float o[2] = { 3.0e38f, -3.0e38f };                       /* the nearest, but of those behind; the farthest */
        const uint32_t nn = dc_near_k(c, dc_nm1_batches(h)->q, h->nb, o);
        if (nn) need = (need + NEAR_ENT(nn)) | DC_TP_CUT;
        fm = o[1] * n + 2.0f * e + lo;
        if (!(fm < S.r->hi)) { TP_NO(1); return 0; }
        if (nc && !(o[0] > 0.0f)) { TP_NO(2); return 0; }
        if (o[1] < c[5]) return 1;                                /* every one behind */
        bm = o[0] > 0.0f ? o[0] * n + lo : lo;                    /* (lo: the nearest there is) */
    }
    wide = (uint32_t)(!(fm * qlo < 0.999f)) | (uint32_t)(!(bm * qhi > 1.001f));
    if (wide && !zends(o_->zl, bm, fm)) { TP_NO(3); return 0; }
kept:
    o_->need = need; o_->wide = wide;
    return 2;
}
/* its second: the record of a mesh with that answer (k) in the state that is built */
NI uint32_t keep_at(const dc_nm1_t *const h, const uint32_t k, const keep_t *const o) {
    dc_rows_t *const K = S.r;
    const uint32_t am = K->fam & DC_STRIP_LIT ? SL.a : dc_nm1_all(h)->am;      /* (lit: one alpha for the mesh, an entry's z is 0) */
    kin = o->kin; kfull = 0;
    if (k != 2) return k;
    dc_tp_t *const q = gs_pvr_tp_new(o->need, am, o->wide ? o->zl : NULL);
    if ((uintptr_t)q <= (uintptr_t)DC_TP_FULL) { kfull = q != NULL; return 0; }
    q->h = h; q->K = rkept = K; kq = q;
    q->in = kin;                                                  /* (the range known only grows until it is drawn) */
    __asm__("" : : : "memory");
    dc_tp_n++;                                                    /* (last: the record is whole) */
    return 2;
}
NI uint32_t keep(const dc_nm1_t *const h, const uint32_t nc, const uint32_t in) { keep_t o; const uint32_t k = keep_geo(h, nc, in, &o); return keep_at(h, k, &o); }
/* pp: plain_go's; top: strip_run's.  Returns the batches done, or kept: all (*pp is not moved then) */
uint32_t dc_strip_plain(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const uint32_t **const pp, const uint32_t top[2]) {
    const uint32_t pc = v->tpc & 0x7FF, nc = fam == DC_STRIP_NC, cont = nc ? 93 : 96;
    if (((pc != (nc ? 47u : 24u)) & (pc != cont)) | (uint32_t)(dc_vu1_ta_on == 0)) return 0;       /* (dc_strip_run runs the queue) */
    if (dc_tp_n == DC_TP_MAX) gs_pvr_tp_flush();
    int32_t fr = gs_pvr_vu_run(0x1C, &S, ROOM);
    if (!fr || (STALE(v, fam) && !rows(v, fam)) || S.r->orth) { TP_NO(7); return 0; }   /* (strip_run asks again: the state is clean, nothing is open) */
    uint32_t c = h->nb;
    if (!keep(h, nc, whole(h, nc))) {                             /* (most have no batch near the near plane or the window's edge) */
        if (dc_tp_n) {                                            /* the kept ones first, then its state again: clean, but the strip is theirs, and so are the rows */
            dc_rows_t *const r = S.r;
            gs_pvr_tp_flush();
            S.r = r; S.tgen = ~0u; S.grid = NULL;                 /* (no kept mesh's place) */
            fr = gs_pvr_vu_run(0x1C, &S, ROOM);
            if (!fr || (STALE(v, fam) && !rows(v, fam))) return 0;
            if (kfull && keep(h, nc, whole(h, nc))) goto kept;    /* the first of the next ones */
        }
        c = plain_go(h, fr, pp, S.r->wok == S.wgen ? kin : 0);
    kept:;
    }
    if (c) { v->tops = top[(c - 1) & 1]; v->tpc = cont; }         /* ran */
    return c;
}
/* The records p and q, one behind the other: the same mesh in the same state under the same lights, every batch of both whole inside, no fuse to ask for the alpha: only the matrices differ (rings) */
NI uint32_t in_row(const dc_tp_t *const p, const dc_tp_t *const q) {
    const dc_rows_t *const a = p->K, *const b = q->K;
    if ((uint32_t)(p->h != q->h) | (uint32_t)(p->serial != q->serial) | (a->wok ^ b->wok) | (a->fam ^ b->fam) | ((p->in & q->in & W_IN) ^ W_IN) | (uint32_t)(SL.a < q->avmin + (q->avmin == 0))) return 0;
    const u32a *const x = (const u32a *)p, *const y = (const u32a *)q, *const f = (const u32a *)a->uv, *const g = (const u32a *)b->uv;
    uint32_t o = (uint32_t)(a->cull ^ b->cull) | a->orth | b->orth | (*(const u32a *)&a->xu ^ *(const u32a *)&b->xu) | (*(const u32a *)&a->xv ^ *(const u32a *)&b->xv);
    for (uint32_t i = 0; i < offsetof(dc_tp_t, h) / 4; i++) o |= x[i] ^ y[i];
    for (uint32_t i = 0; i < 8; i++) o |= f[i] ^ g[i];            /* (uv, fb, fa, lo, hi) */
    if ((a->lid != b->lid) & (o == 0)) {                          /* made again, perhaps the same ones */
        const u32a *const l = (const u32a *)&lk[a - rk], *const m = (const u32a *)&lk[b - rk];
        for (uint32_t i = 0; i < (a->fam & DC_STRIP_ENV ? sizeof lk[0] : offsetof(dc_tpl_t, E)) / 4; i++) o |= l[i] ^ m[i];
    }
    return o == 0;
}
/* dc_strip_plain for a lit mesh of one layer, environment maps too: kept (h's batches come back) or 0, nothing done but the state: dc_strip_run.  Its lights go into a record beside its rows */
uint32_t dc_strip_lit(dc_vu1_t *v, const uint32_t fam, const dc_nm1_t *const h, const uint32_t top[2]) {
    const uint32_t nc = (fam & 7) == DC_STRIP_NC, key = fam | FMT_KEY(h) << 8, pc = v->tpc & 0x7FF;
    const uint8_t *const pcs = PC[(fam >> 3 & 7) | nc << 3];
    if (((pc != pcs[0]) & (pc != pcs[1])) | (uint32_t)(dc_vu1_ta_on == 0)) return 0;
    if (dc_tp_n == DC_TP_MAX) gs_pvr_tp_flush();
    if (!gs_pvr_vu_run(0x1C, &S, ROOM) || ((STALE(v, key) | (uint32_t)(SLr != S.r)) && !rows(v, key)) || S.r->orth) { TP_NO(7); return 0; }
    uint32_t kept = keep(h, nc, whole_l1(h, nc));
    if (!kept && kfull) {                                         /* as dc_strip_plain: the first of the next ones */
        dc_rows_t *const r = S.r;
        gs_pvr_tp_flush();
        S.r = r; S.tgen = ~0u; S.grid = NULL;
        if (!gs_pvr_vu_run(0x1C, &S, ROOM) || ((STALE(v, key) | (uint32_t)(SLr != S.r)) && !rows(v, key))) return 0;
        kept = keep(h, nc, whole_l1(h, nc));
    }
    if (!kept) return 0;
    dc_rows_t *const K = S.r;
    if (kept == 2) {
        if (!K->lid) {
            dc_tpl_t *const l = &lk[K - rk];
            K->lid = SLn; l->a = SL.a;
            for (int i = 0; i < 16; i++) { l->C[i] = SL.C[i]; l->N[i] = SL.N[i]; }
            if (fam & DC_STRIP_ENV) for (int i = 0; i < 4; i++) { l->E[i] = S.E[0][i]; l->E[4 + i] = S.E[1][i]; }
        }
        if (dc_tp_n > 1 && in_row(kq - 1, kq)) kq[-1].in |= DC_TP_MORE;
    }
    ran(v, fam, nc, pc, pcs[0], pcs[1], top[(h->nb - 1) & 1]);
    return h->nb;
}
/* the lights of a kept mesh's rows S.r */
AI void lights_back(void) {
    if (SLr != S.r) {
        const dc_tpl_t *const l = &lk[S.r - rk];
        for (int i = 0; i < 16; i++) { SL.C[i] = l->C[i]; SL.N[i] = l->N[i]; }
        SL.a = l->a; SLr = S.r; LS.key = 0;
        if (S.r->fam & DC_STRIP_ENV) for (int i = 0; i < 4; i++) { S.E[0][i] = l->E[i]; S.E[1][i] = l->E[4 + i]; }
    }
}
/* n vertices under the matrix in XMTRX, in one chunk: strip_run's calls for a lit mesh */
NI void lit_n(const uint32_t *const pos, uint32_t *const d, const uint32_t n, const uint32_t *const ends) {
    const uint32_t a = (uint32_t)((uintptr_t)pos - (uintptr_t)LK.base) / 24;
    if (LK.on && LK.base && S.fn == dc_lit_n && a + n <= LK_N && LK.base + 6 * a == pos && lk_has(a, n)) dc_lit_m(LK.v[a], pos, d, ends);
    else {
        S.fn(&S.k, pos, d, ends);
        for (uint32_t i = 0, g = S.r->fam & DC_STRIP_ENV ? LIGHT_MAX : n; i < n; i += g) light(pos + 6 * i, d + 8 * i, n - i < g ? n - i : g);
    }
    if (POST) post(d, n);
}
#pragma GCC push_options
#pragma GCC optimize("Os")
/* strip_run's batches of a lit mesh that is wholly inside, with room for all of them: none is looked at but for its side.  The same entries and calls of light(), to the bit; the other
 * loop's code is not touched then.  st: 3 or 0, strip_run's.  Returns the batches done; *pp behind them */
NI uint32_t lit_in(const dc_nm1_t *const h, const uint32_t fam, const dc_nnmesh_pk_t *t, const uint32_t nt, const uint32_t **const pp, const int st) {
    const dc_nnmesh_pk_t *const t0 = t, *const te = t + nt;
    const uint32_t *q = *pp, la = SL.a;
    if (st) uv_max(h, fam);
    const uint8_t *fb = faces(h, t, nt);
    if (fb) while (t < te && *fb) { q += 6 * (t->ns >> 26); t++; fb++; ST(dc_strip_stats.away++); }
    NQ.r = NULL;                                                  /* (as plain_go) */
    if (t < te) {
        dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
        uint32_t *last = !st && k->pre == 3 ? k->last : NULL, am = 256;
        if (st) { gs_pvr_vu_run_open(k, &S); if (S.av < am) am = S.av; lit_k(k); }
        if ((S.tgen != dc_vu1n_fb_gen) | (uint32_t)(S.zf != k->zf)) consts(k);      /* (zf: a batch cut into two scenes) */
        if (la < am) {                                            /* a new alpha minimum: gs_pvr's answer, the same for every batch */
            const uint32_t n = t->ns >> 26;
            k->npos = 0; k->ndraw = n - 2; k->amin = la;
            if (last) { k->pre = 3; k->last = last; }
            if (!gs_pvr_vu_fuse_done(k, n)) { if (st) { gs_pvr_vu_cancel(); dc_vu1_ta_sopen = 0; } ST(dc_strip_stats.r_done++); goto end; }
            am = la;
        }
        if (last) last[0] = EOL;                                  /* (the strip the old path left open) */
        uint32_t *d = k->d, *dend = k->dend;
        uint32_t nd = 0, ne = 0, a = 0, b = 0, ss = 0, un = 0;    /* the batch at hand: its strips, entries left of it */
        for (;;) {
            uint32_t ends[TA_CHUNK / 3 + 4], *c = ends, m = 0, gap = 0, f = 0;
            const uint32_t left = (uint32_t)(dend - d) >> 3;
            for (;;) {
                if (!un) {
                    if (t == te) break;
                    const uint32_t ns = t->ns, z = t->z;
                    __builtin_prefetch(t + 4);
                    t++; un = ns >> 26;
                    if (fb && *fb++) { gap = 6 * un; un = 0; ST(dc_strip_stats.away++); break; }
                    ss = (ns & 0x3FFFFFFu) | 1u << un; a += z >> 8; b += z >> 12; nd++;
                }
                if (un > left - m) { f = left - m; break; }
                *c++ = ss >> 1; m += un; un = 0;
            }
            if (f) { *c++ = ((ss & ((1u << f) - 1u)) | 1u << f) >> 1; m += f; ss >>= f; un -= f; }     /* across the chunk's end: the rest in the next one */
            if (m) {
                *c = 0;
                dc_strip_xm(S.M);                                 /* (light has its own) */
                lit_n(q, d, m, ends);
                d += 8 * m; q += 6 * m; ne += m;
            }
            q += gap;
            if (un) {
                if (f && !(ss & 1)) d[-8] = 0xE0000000u;          /* (the strip goes on) */
                k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend;
            } else if (t == te) break;
        }
        const uint32_t *const e = d - 8;
        uint32_t *const g = dc_vu1n_fb_last;                      /* the GS vertex registers at the batch's end */
        const uint32_t lu = a - 16 * b, cl = e[6];
        drew |= nd;
        k->d = d; k->last = d - 8; k->pre = 3; k->nput += ne; k->ntri += ne - 2 * nd;
        far_to(d, ne, am);
        if (lu) *k->less += 40 * ne - (k->vs * (ne + 2 * b) + 12 * lu);
        g[0] = S.u16 ? e[4] & 0xFFFF0000u : e[4]; g[1] = S.u16 ? e[4] << 16 : e[5]; g[2] = fu(((const f32a *)e)[3] * S.zi); g[3] = 0; g[4] = cl >> 17 & 127; g[5] = cl >> 9 & 127; g[6] = cl >> 1 & 127; g[7] = la;
        g[8] = g[9] = g[10] = g[11] = 0;
        dc_vu1n_fb_g = g; dc_vu1n_fb_n = 1;
        ST(dc_strip_stats.verts += ne; dc_strip_stats.lverts += ne; dc_strip_stats.entries += ne);
#ifndef DC_NOSTATS
        if (dc_vu1n_bfp.prog != dc_vu1_cur_prog) dc_vu1n_bf_flush();
        dc_vu1n_bfp.np += nd; dc_vu1n_bfp.tri += ne - 2 * nd;
#endif
    }
end:
    *pp = q;
    ST(if (t != t0) { dc_strip_stats.runs++; dc_strip_stats.lruns++; dc_strip_stats.batches += t - t0; dc_strip_stats.lbatches += t - t0; });
    return (uint32_t)(t - t0);
}
#pragma GCC pop_options
/* Kept lit meshes one behind the other that differ in the matrix alone (in_row: rings), q and those behind it up to the first without DC_TP_MORE: one header, one run; each has its matrix and its
 * batches turned away, nothing else is asked again.  The entries are strip_run's for each of them */
NI void lit_row(const dc_tp_t *q) {
    const dc_nm1_t *const h = q->h;
    const dc_nnmesh_pk_t *const t0 = dc_nm1_batches(h), *const te = t0 + h->nb;
    const uint32_t *const rec = (const uint32_t *)te;
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    lights_back();
    mine(1);
    dc_strip_regs();
    uv_max(h, S.r->fam & 0xFF);
    gs_pvr_vu_run_open(k, &S);
    lit_k(k);
    if (S.r->fam & DC_STRIP_ENV) LK.on = gs_pvr_frame_no && !((fu(S.yu) | fu(S.yv)) << 1);     /* (from the first one on: more of them follow) */
    uint32_t *d = k->d, *dend = k->dend, ne = 0, nd = 0, lu = 0, lb = 0, nm = 0;
    for (;;) {
        const uint8_t *const fb = faces(h, t0, h->nb);
        const uint32_t *p = rec;
        nm++;
        for (const dc_nnmesh_pk_t *t = t0; t < te;) {
            uint32_t ends[TA_CHUNK / 3 + 3], *c = ends, m = 0;
            const uint32_t n0 = t->ns >> 26;
            if (fb && fb[t - t0]) { p += 6 * n0; t++; ST(dc_strip_stats.away++); continue; }
            dc_strip_xm(S.M);
            if (__builtin_expect(d + 8 * n0 > dend, 0)) {         /* across the chunk's end */
                const uint32_t ss = (t->ns & 0x3FFFFFFu) | 1u << n0;
                m = (uint32_t)(dend - d) >> 3;
                if (m) {
                    ends[0] = ((ss & ((1u << m) - 1u)) | 1u << m) >> 1; ends[1] = 0;
                    lit_n(p, d, m, ends);
                    d += 8 * m;
                    if (!(ss >> m & 1)) d[-8] = 0xE0000000u;      /* (the strip goes on) */
                    dc_strip_xm(S.M);
                }
                k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend;
                ends[0] = ss >> m >> 1; ends[1] = 0;
                lit_n(p + 6 * m, d, n0 - m, ends);
                d += 8 * (n0 - m); m = n0;
                lu += t->z >> 8 & 15; lb += t->z >> 12; nd++; t++;
            } else {
                do {
                    const uint32_t ns = t->ns, n = ns >> 26;
                    if (d + 8 * (m + n) > dend || (fb && fb[t - t0])) break;
                    *c++ = ((ns & 0x3FFFFFFu) | 1u << n) >> 1;
                    lu += t->z >> 8 & 15; lb += t->z >> 12; nd++; m += n; t++;
                } while (t < te);
                *c = 0;
                lit_n(p, d, m, ends);
                d += 8 * m;
            }
            p += 6 * m; ne += m;
        }
        if (!(q->in & DC_TP_MORE)) break;
        S.r = (dc_rows_t *)(++q)->K;
        SLr = S.r;                                                /* (the same lights) */
        gs_pvr_vu_run_mat(&S);
    }
    S.grid = NULL; NQ.r = NULL;
    drew |= nd;
    k->d = d;
    if (ne) {                                                     /* strip_run's end */
        const uint32_t *const e = d - 8;
        uint32_t *const f = dc_vu1n_fb_last, cl = e[6];
        k->last = d - 8; k->pre = 3; k->nput += ne; k->ntri += ne - 2 * nd;
        far_to(d, ne, S.av);
        if (lu) *k->less += 40 * ne - (k->vs * (ne + 2 * lb) + 12 * lu);
        f[0] = S.u16 ? e[4] & 0xFFFF0000u : e[4]; f[1] = S.u16 ? e[4] << 16 : e[5]; f[2] = fu(((const f32a *)e)[3] * S.zi); f[3] = 0; f[4] = cl >> 17 & 127; f[5] = cl >> 9 & 127; f[6] = cl >> 1 & 127; f[7] = SL.a;
        f[8] = f[9] = f[10] = f[11] = 0;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
#ifndef DC_NOSTATS
        if (dc_vu1n_bfp.prog != dc_vu1_cur_prog) dc_vu1n_bf_flush();
        dc_vu1n_bfp.np += nd; dc_vu1n_bfp.tri += ne - 2 * nd;
#endif
    } else { gs_pvr_vu_cancel(); dc_vu1_ta_sopen = 0; }
    ST(dc_strip_stats.runs += nm; dc_strip_stats.lruns += nm; dc_strip_stats.batches += nm * h->nb; dc_strip_stats.lbatches += nm * h->nb; dc_strip_stats.verts += ne; dc_strip_stats.lverts += ne;
       dc_strip_stats.entries += ne; dc_strip_stats.rowm += nm);
    if (S.r->cull != PVR_CULLING_SMALL) gs_pvr_vu_cull_end();
    mine(0);
}
/* a kept lit mesh, on its rows */
NI uint32_t lit_go(const dc_tp_t *const q, const uint32_t **const pp) {
    static const uint32_t no[2];
    lights_back();
    mine(1);
    dc_strip_regs();                                              /* (a kept mesh before it: this one writes them itself, if it draws anything) */
    const uint32_t f = S.r->fam & 0xFF;
    const dc_nm1_t *const h = q->h;
    uint32_t c;
    if ((q->in & W_IN) && S.r->wok == S.wgen) {                   /* (never orthographic, dc_strip_lit; its room is there) */
        L1.r = NULL; L1.lo = -3.0e38f;                            /* (an earlier mesh's) */
        c = lit_in(h, f, dc_nm1_batches(h), h->nb, pp, 3);
        if (S.r->cull != PVR_CULLING_SMALL) gs_pvr_vu_cull_end();
    } else c = runs(NULL, f, h, dc_nm1_batches(h), h->nb, pp, no, q);
    mine(0);
    return c;
}
AI void rows_are(dc_rows_t *const r) { if (S.r != r) { S.r = r; S.tgen = ~0u; S.grid = NULL; } }   /* (a queue run between left the kept mesh's) */
/* dc_strip_plain for a mesh whose program and target are the last one's (dc_vu1.c dc_nnmesh_next): seen or not comes first, on the rows and the drawn area there are; the state
 * is built only for one that shows (else its registers wait for the next one).  The batches done, 0: dc_strip_run is next, as after dc_strip_plain. */
uint32_t dc_strip_rec(dc_vu1_t *const v, const uint32_t fam, const dc_nm1_t *const h, const uint32_t **const pp, const uint32_t top[2]) {
    const uint32_t nc = (fam & 7) == DC_STRIP_NC, lit = fam & DC_STRIP_LIT, key = lit ? fam | FMT_KEY(h) << 8 : fam, pc = v->tpc & 0x7FF;
    const uint8_t *const pcs = PC[(fam >> 3 & 7) | nc << 3];
    if (((fam & DC_STRIP_TWO) != 0) | (uint32_t)(dc_vu1_ta_on == 0) | ((pc != pcs[0]) & (pc != pcs[1])) || (STALE(v, key) && !rows(v, key)) || S.r->orth || !gs_pvr_vu_area())
        return lit ? dc_strip_run(v, fam, h, dc_nm1_batches(h), h->nb, pp, top) : (fam == DC_STRIP_CLIP) | (fam == DC_STRIP_NC) ? dc_strip_plain(v, fam, h, pp, top) : 0;   /* (another target: as behind a start) */
    dc_rows_t *const r = S.r;
    const uint32_t g = S.wgen; const float a = S.qlo, b = S.qhi;
    uint32_t in = whole(h, nc), c = h->nb;
    if (!(in & W_OUT)) {
        if (lit) {
            if (in) { L1.in = in; L1.lo = a; L1.hi = b; L1.r = r; L1.gen = r->gen; L1.wgen = g; }      /* (0: a wider range may say more) */
            c = fam & DC_STRIP_LAYER2 ? 0 : dc_strip_lit(v, fam, h, top);
            if (!c) c = dc_strip_run(v, fam, h, dc_nm1_batches(h), h->nb, pp, top);
            L1.r = NULL;
            return c;
        }
        if (dc_tp_n == DC_TP_MAX) gs_pvr_tp_flush();
        int32_t fr = gs_pvr_vu_run(0x1C, &S, ROOM);
        rows_are(r);
        if (!fr) return 0;
        if ((uint32_t)(g != S.wgen) | (uint32_t)(S.qlo > a) | (uint32_t)(S.qhi < b)) in = whole(h, nc);   /* (another scene) */
        if (!keep(h, nc, in)) {
            if (dc_tp_n) {
                gs_pvr_tp_flush();
                rows_are(r); S.tgen = ~0u; S.grid = NULL;
                if (!(fr = gs_pvr_vu_run(0x1C, &S, ROOM))) return 0;
                if (kfull && keep(h, nc, whole(h, nc))) goto kept;    /* (as dc_strip_plain) */
            }
            c = plain_go(h, fr, pp, r->wok == S.wgen ? kin : 0);
        kept:;
        }
    } else gs_pvr_vu_unseen(0x1C);
    if (c) { v->tops = top[(c - 1) & 1]; v->tpc = pcs[1]; }
    return c;
}
/* Small rings (dc_ringflat.h): n places d (x y z -, added to the model's own) of the lit mesh h with an environment map, the constants of the ring drawn last in VU1's memory.
 * One run under one header, no culling.  Every ring wholly between the program's near and far limits, or none: 0, nothing drawn, the state clean: the caller draws them one by one */
NI uint32_t rings(dc_vu1_t *const v, const uint32_t fam, const dc_nm1_t *const h, const float *const d, const uint32_t n) {
    static rf_model_t rm;
    const uint32_t key = fam | FMT_KEY(h) << 8;
    if ((fam & (DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_ITOF | DC_STRIP_TWO | DC_STRIP_LAYER2)) != (DC_STRIP_LIT | DC_STRIP_ENV | DC_STRIP_ITOF) || !dc_vu1_ta_on || !rf_model(&rm, h)
        || !gs_pvr_vu_run(0x1C, &S, (int)(RF_ENT * n)) || ((STALE(v, key) | (uint32_t)(SLr != S.r)) && !rows(v, key)) || S.r->orth) return 0;
    float w0 = 3.0e38f, w1 = -3.0e38f;
    {
        const float *const W = S.r->R[3], e = (rm.rc + rm.rt) * len3(W[0], W[1], W[2]) * 1.05f, c = dot3(W[0], W[1], W[2], rm.c[0], rm.c[1], rm.c[2]) + W[3], *q = d;
        for (uint32_t i = n; i; i--, q += 4) { const float w = dot3(W[0], W[1], W[2], q[0], q[1], q[2]) + c; if (w < w0) w0 = w; if (w > w1) w1 = w; }
        w0 -= e; w1 += e;
        if (!((w0 > S.r->lo) & (w1 < S.r->hi))) return 0;
    }
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    dc_rows_t *const r = S.r;
    const uint8_t cull = r->cull;
    r->cull = PVR_CULLING_NONE; S.um = 3.0e38f;                   /* (its u v are floats) */
    gs_pvr_vu_run_open(k, &S); lit_k(k);
    r->cull = cull;
    LK.on = 0;                                                    /* (no records of the mesh's) */
    const uint32_t la = SL.a, np = beyond_q(k, w0, w1);
    uint32_t am = S.av;
    if (np | (uint32_t)(la < am)) {
        k->npos = np ? RF_ENT * n : 0; k->ndraw = (RF_ENT - 2) * n; k->amin = la;
        if (!gs_pvr_vu_fuse_done(k, RF_ENT * n)) { gs_pvr_vu_cancel(); dc_vu1_ta_sopen = 0; gs_pvr_vu_cull_end(); return 0; }
        if (la < am) am = la;
        if (np) { S.qlo = k->qlo; S.qhi = k->qhi; }
    }
    near_q(w0);
    rf_shape_t s; rf_look_t l;
    const float *const M = S.M;
    {
        uint32_t rec[6 * (RF_NRM + 1)];                           /* (one more is read) */
        for (int i = 0; i < 6 * (RF_NRM + 1); i++) rec[i] = 0;
        for (int i = 0; i < RF_NRM; i++) {
            const int16_t *const a = rf_dir[i == RF_CORNERS && M[11] > 0.0f ? i + 1 : i];
            rec[6 * i + 4] = (uint16_t)a[0] | (uint32_t)(uint16_t)a[1] << 16; rec[6 * i + 5] = (uint16_t)a[2];
        }
        light(rec, NE, RF_NRM);
    }
    rf_look(&l, NE);
    rf_shape(&s, &rm, M);
    const float X = dot3(M[0], M[4], M[8], rm.c[0], rm.c[1], rm.c[2]) + M[12], Y = dot3(M[1], M[5], M[9], rm.c[0], rm.c[1], rm.c[2]) + M[13], W = dot3(M[3], M[7], M[11], rm.c[0], rm.c[1], rm.c[2]) + M[15];
    uint32_t *o = k->d, *end = k->dend;
    const float *p = d;
    for (uint32_t i = n; i; i--, p += 4) {
        const float a = p[0], b = p[1], c = p[2], q = 1.0f / (dot3(M[3], M[7], M[11], a, b, c) + W);
        const uint32_t fog = S.k.fogmask ? ((uint32_t)(int32_t)(S.k.fa + S.k.fb * q) ^ 0x80000000u) & S.k.fogmask : 0;
        const uint32_t left = (uint32_t)(end - o) >> 3;
        const float x = dot3(M[0], M[4], M[8], a, b, c) + X, y = dot3(M[1], M[5], M[9], a, b, c) + Y;
        if (__builtin_expect(left >= RF_ENT, 1)) { rf_put(o, &s, &l, x, y, q, fog); o += 8 * RF_ENT; continue; }
        rf_put(NE, &s, &l, x, y, q, fog);                         /* across the chunk's end */
        const uint32_t *f = NE;
        for (uint32_t j = 8 * left; j; j--) *o++ = *f++;
        k->d = o; o = gs_pvr_vu_grow(k); end = k->dend;
        for (uint32_t j = 8 * (RF_ENT - left); j; j--) *o++ = *f++;
    }
    const uint32_t ne = RF_ENT * n;
    const uint32_t *const e = o - 8;
    uint32_t *const f = dc_vu1n_fb_last;                          /* the GS vertex registers at the batch's end (strip_run) */
    k->d = o; k->last = o - 8; k->pre = 3; k->nput += ne; k->ntri += (RF_ENT - 2) * n;
    far_to(o, ne, am);
    *k->less += n * less(1u << RF_ENT, RF_ENT, k->vs);
    f[0] = e[4]; f[1] = e[5]; f[2] = fu(((const f32a *)e)[3] * S.zi); f[3] = 0; f[4] = e[6] >> 17 & 127; f[5] = e[6] >> 9 & 127; f[6] = e[6] >> 1 & 127; f[7] = la;
    f[8] = f[9] = f[10] = f[11] = 0;
    dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
    gs_pvr_vu_cull_end();
    return 1;
}
#ifndef DC_NOSTATS
static uint32_t rings_n, rings_no;
#endif
uint32_t dc_strip_rings(dc_vu1_t *const v, const uint32_t fam, const dc_nm1_t *const h, const float *const d, const uint32_t n) {
    DC_TP_SYNC();
    if (dc_vu1_ta_sopen && (gs_pvr_vu_fgen & 7) == 4) gs_pvr_vu_shut();   /* (dc_strip_run's) */
    mine(1);
    const uint32_t c = rings(v, fam, h, d, n);
    mine(0);
    ST(if (c) rings_n += n; else rings_no += n);
    return c;
}
/* The meshes of a GP_MESHES_CODE tag (dc_gspacket.h), which differ in their texture alone: dc_strip_rec for n of them, one set of rows for all.  What each asks for comes first, for up
 * to RECS of them, their registers and records after: either's code stays in the instruction cache.  An answer from another drawn area or depth range than the present is made again.
 * How many are done; *ep: the next entry.  *cp: ~0, or that many batches of the mesh *hp behind them (its records go on at *pp), its registers written and *ep behind it: the caller's */
#define RECS 8u
uint32_t dc_strip_recs(dc_vu1_t *const v, const uint32_t fam, const uint32_t **const ep, const uint32_t n, const uint32_t top[2], uint32_t *const cp, const dc_nm1_t **const hp, const uint32_t **const pp) {
    const uint32_t nc = fam == DC_STRIP_NC, pc = v->tpc & 0x7FF;
    const uint8_t *const pcs = PC[nc << 3];
    *cp = ~0u;
    if (((fam != DC_STRIP_CLIP) & (fam != DC_STRIP_NC)) | (uint32_t)(dc_vu1_ta_on == 0) | ((pc != pcs[0]) & (pc != pcs[1])) || (STALE(v, fam) && !rows(v, fam)) || S.r->orth) return 0;
    dc_rows_t *const r = S.r;
    const uint32_t *e = *ep;
    uint32_t i = 0, last = 0;
    do {
        struct { const dc_nm1_t *h; uint32_t in, k; keep_t o; } x[RECS];
        const uint32_t g = S.wgen; const float a = S.qlo, b = S.qhi;
        const uint32_t *f = e;
        uint32_t m = 0;
        do {
            const dc_nm1_t *const h = (const dc_nm1_t *)(uintptr_t)f[1];
            if ((h->fmt & (DC_NM1_SKIN | DC_NM1_LIT | DC_NM1_TA)) != DC_NM1_TA) break;
            f = gp_mesh_next(f);
            if (i + m + 1 < n) { const char *const y = (const char *)(uintptr_t)f[1]; __builtin_prefetch(y); __builtin_prefetch(y + 32); }
            x[m].h = h; x[m].in = whole(h, nc); x[m].k = keep_geo(h, nc, x[m].in, &x[m].o);
        } while (++m < RECS && i + m < n);
        if (!m) break;
        for (uint32_t j = 0; j < m; j++) {
            if (!gs_pvr_vu_area()) { i += j; goto out; }          /* another target or drawn area: as behind a start */
            const dc_nm1_t *const h = x[j].h;
            const uint32_t *p = (const uint32_t *)(dc_nm1_batches(h) + h->nb);
            uint32_t c = h->nb, in = x[j].in, k = x[j].k, w = g; float lo = a, hi = b;
            e = gs_pvr_mesh_regs(e);
            rows_are(r);                                          /* (a register that runs the queue) */
            /* behind the state whole() is asked again as in dc_strip_rec, not for a range that has only grown: the batches go the same way through plain_go */
#define ANEW(again) do { if ((uint32_t)(w != S.wgen) | (uint32_t)(lo != S.qlo) | (uint32_t)(hi != S.qhi)) { if (again) in = whole(h, nc); w = S.wgen; lo = S.qlo; hi = S.qhi; k = keep_geo(h, nc, in, &x[j].o); } } while (0)
            ANEW(1);
            if (in & W_OUT) gs_pvr_vu_unseen(0x1C);               /* (every batch behind, k 1: only behind the state) */
            else {
                if (dc_tp_n == DC_TP_MAX) gs_pvr_tp_flush();
                int32_t fr = gs_pvr_vu_run(0x1C, &S, ROOM);
                rows_are(r);
                if (!fr) c = 0;
                else {
                    ANEW((uint32_t)(w != S.wgen) | (uint32_t)(S.qlo > lo) | (uint32_t)(S.qhi < hi));
                    if (!keep_at(h, k, &x[j].o)) {                /* (as dc_strip_rec) */
                        if (dc_tp_n) {
                            gs_pvr_tp_flush();
                            rows_are(r); S.tgen = ~0u; S.grid = NULL;
                            fr = gs_pvr_vu_run(0x1C, &S, ROOM);
                            if (fr && kfull && keep(h, nc, whole(h, nc))) goto kept;
                        }
                        c = fr ? plain_go(h, fr, &p, r->wok == S.wgen ? kin : 0) : 0;
                        rows_are(r);
                    }
                kept:;
                }
            }
#undef ANEW
            if (c != h->nb) {
                i += j;
                if (c) last = c;
                *cp = c; *hp = h; *pp = p;
                goto out;
            }
            last = c;
        }
        i += m;
    } while (i < n);
out:
    if (last) { v->tops = top[(last - 1) & 1]; v->tpc = pcs[1]; }
    *ep = e;
    return i;
}
void dc_strip_go(const dc_tp_t *const q) {
    const dc_nm1_t *const h = q->h;
    if (S.r != q->K) { S.r = (dc_rows_t *)q->K; S.tgen = ~0u; S.grid = NULL; }
    if (q->in & DC_TP_MORE) { lit_row(q); return; }
    const uint32_t *p = (const uint32_t *)(dc_nm1_batches(h) + h->nb);
    const uint32_t c = S.r->fam & DC_STRIP_LIT ? lit_go(q, &p) : plain_go(h, KEPT, &p, S.r->wok == S.wgen ? q->in : 0);
#ifndef DC_NOSTATS
    static uint32_t bad;
    if (c != h->nb && ++bad <= 8) printf("VU1-GUARD kept mesh: %lu of %u batches drawn #%lu\n", (unsigned long)c, h->nb, (unsigned long)bad);
#else
    (void)c;
#endif
}
#pragma GCC pop_options

/* ---- skinned ---- */
typedef struct {                        /* dc_skin_sh4.c: this order */
    float fa, fb, qm, qc, r2, w1; uint32_t fogmask, x80;
} dc_skin_k_t;
uint32_t dc_skin_p1(const dc_skin_k_t *k, const dc_nm1_sk_t *r, uint32_t *u, const dc_nm1_run_t *q, uint32_t nr, const float *m);
uint32_t dc_skin_p2(const dc_skin_k_t *k, const dc_nm1_sk_t *r, uint32_t *u, const dc_nm1_run_t *q, uint32_t nr, const float *m);
void dc_skin_lc(const float *C, const int16_t *nrm, uint32_t *u, const dc_nm1_run_t *q, uint32_t nr, const float *m, uint32_t or_);
void dc_skin_lf(const float *C, const float *nrm, uint32_t *u, uint32_t n, uint32_t or_);
void dc_skin_n2(const int16_t *nrm, float *l, const dc_nm1_run_t *q, uint32_t nr, const float *m, const float *w1);
void dc_skin_e(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d, uint32_t n, const float *uv);
void dc_skin_e1(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d, uint32_t n, const float *uv);
void dc_skin_e3(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d, uint32_t n, const float *m);
void dc_skin_e13(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d1, uint32_t *d2, uint32_t n, const float *uv, const float *m);
void dc_skin_e13p(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d1, uint32_t *d2, uint32_t n, const float *uv, const float *m);
void dc_skin_e2(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d, uint32_t n, int32_t w);
void dc_skin_e12(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d1, uint32_t n, uint32_t *d2, int32_t w, const float *uv);
void dc_skin_e12p(const dc_nm1_ev_t *e, const uint32_t *u, uint32_t *d1, uint32_t n, uint32_t *d2, int32_t w, const float *uv);
void dc_skin_v1(const int16_t *nrm, uint32_t *w, uint32_t n, const float *ab);
void dc_skin_v2(const float *l, uint32_t *w, uint32_t n, const float *ab);
/* bone matrices (VU columns, lane 3 free): out[b] = m bone[b], 64 bytes each at a line's start (all written: MOVCA.L); unit = 1: its 3 x 3 part without its scale, the fourth
 * column m's; 2: with it (the programs without the clip library take the normal as it comes).  0 = a bone that scales unevenly */
#define COL3(a, b, c, w, one, sc) "fmov.s @%0+," a "\n fmov.s @%0+," b "\n fmov.s @%0+," c "\n add #4,%0\n " sc "fldi" one " " w "\n"
#define UP4(a, b, c, w) "add #16,%1\n fmov.s " w ",@-%1\n fmov.s " c ",@-%1\n fmov.s " b ",@-%1\n fmov.s " a ",@-%1\n add #16,%1\n"
NI uint32_t bones(const float *const m, const float *b, float *o, uint32_t set, const int unit) {
    uint32_t ok = 1;
    dc_strip_xm(m);
    for (; set; set >>= 1, b += 16, o += 16) {
        if (!(set & 1)) continue;
        const float *p = b; float *q = o;                        /* (volatile below: nobody reads p and q afterwards, and GCC threw the stores away with them) */
        if (unit) {
            float s = 1.0f;
            if (unit == 1) {
            register float a __asm__("fr3"), c __asm__("fr7"), e __asm__("fr11"); float f, g, h;   /* (read before anything else may want them) */
            __asm__("fmov.s @%0+,fr0\n fmov.s @%0+,fr1\n fmov.s @%0+,fr2\n add #4,%0\n fldi0 fr3\n fmov.s @%0+,fr4\n fmov.s @%0+,fr5\n fmov.s @%0+,fr6\n add #4,%0\n fldi0 fr7\n"
                    " fmov.s @%0+,fr8\n fmov.s @%0+,fr9\n fmov.s @%0,fr10\n fldi0 fr11\n"
                    " fipr fv4,fv0\n fmov fr3,%4\n fldi0 fr3\n fipr fv8,fv0\n fipr fv8,fv4\n fmov fr3,%5\n fldi0 fr3\n fmov fr7,%6\n fldi0 fr7\n"
                    " fipr fv8,fv8\n fipr fv0,fv0\n fipr fv4,fv4\n"
                    : "+r"(p), "=f"(a), "=f"(c), "=f"(e), "=&f"(f), "=&f"(g), "=&f"(h) : "m"(*(const float (*)[16])b) : "fr0", "fr1", "fr2", "fr4", "fr5", "fr6", "fr8", "fr9", "fr10");
            const float t = 4.0e-3f * a;
            s = a;
            ok &= (fabsf(s - c) < t) & (fabsf(s - e) < t) & (fabsf(f) < t) & (fabsf(g) < t) & (fabsf(h) < t);
            __asm__("fsrra %0" : "+f"(s));
            p = b;
            }
            __asm__ __volatile__("movca.l %3,@%1\n"
                    COL3("fr0", "fr1", "fr2", "fr3", "0", "fmul %2,fr0\n fmul %2,fr1\n fmul %2,fr2\n ") "ftrv xmtrx,fv0\n"
                    COL3("fr4", "fr5", "fr6", "fr7", "0", "fmul %2,fr4\n fmul %2,fr5\n fmul %2,fr6\n ") "ftrv xmtrx,fv4\n"
                    COL3("fr8", "fr9", "fr10", "fr11", "0", "fmul %2,fr8\n fmul %2,fr9\n fmul %2,fr10\n ") UP4("fr0", "fr1", "fr2", "fr3") "ftrv xmtrx,fv8\n" UP4("fr4", "fr5", "fr6", "fr7")
                    "movca.l %3,@%1\n" UP4("fr8", "fr9", "fr10", "fr11")
                    : "+r"(p), "+r"(q) : "f"(s), "z"(0) : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "memory");
            q[0] = m[12]; q[1] = m[13]; q[2] = m[14]; q[3] = m[15];
        } else
            __asm__ __volatile__("movca.l %2,@%1\n"
                    COL3("fr0", "fr1", "fr2", "fr3", "0", "") "ftrv xmtrx,fv0\n"
                    COL3("fr4", "fr5", "fr6", "fr7", "0", "") "ftrv xmtrx,fv4\n"
                    COL3("fr8", "fr9", "fr10", "fr11", "0", "") UP4("fr0", "fr1", "fr2", "fr3") "ftrv xmtrx,fv8\n"
                    COL3("fr0", "fr1", "fr2", "fr3", "1", "") UP4("fr4", "fr5", "fr6", "fr7") "ftrv xmtrx,fv0\n"
                    "movca.l %2,@%1\n" UP4("fr8", "fr9", "fr10", "fr11") UP4("fr0", "fr1", "fr2", "fr3")
                    : "+r"(p), "+r"(q) : "z"(0) : "fr0", "fr1", "fr2", "fr3", "fr4", "fr5", "fr6", "fr7", "fr8", "fr9", "fr10", "fr11", "memory");
    }
    return ok;
}
#undef COL3
#undef UP4
/* the environment map's uv, a second layer's (at = 1012) or the only one's (1008): E (n, 1) of the unit normals n (unit = 2: of up to 8 times that) for u_nrm, which gives 2 max(x, 0): lifted above 0, B takes it off again.  0 = a bone that scales unevenly */
static struct { float E[16], L[16], b[16 * 28], up[2]; } SE __attribute__((aligned(32)));
NI uint32_t env_rows(const dc_vq_t *const E, const float *const rb, const uint32_t set, const int unit) {
    float *const up = SE.up;
    for (int i = 0; i < 2; i++) {
        const float l = root((E[0].f[i] * E[0].f[i] + E[1].f[i] * E[1].f[i]) + E[2].f[i] * E[2].f[i]) * (unit == 1 ? 1.01f : 8.0f) - E[3].f[i];
        up[i] = l > 0.0f ? l : 0.0f;
    }
    for (int j = 0; j < 4; j++) {
        SE.L[4 * j] = E[j].f[0] + (j == 3 ? up[0] : 0.0f); SE.L[4 * j + 1] = E[j].f[1] + (j == 3 ? up[1] : 0.0f);
        SE.L[4 * j + 2] = 0.0f; SE.L[4 * j + 3] = j == 3 ? 1.0f : 0.0f;
        for (int i = 0; i < 4; i++) SE.E[4 * j + i] = SE.L[4 * j + i] * (j < 3 ? 1.0f / 32767.0f : 1.0f);
    }
    return bones(SE.E, rb, SE.b, set, unit);
}
/* the resume address of the programs with two layers: 641dc91d, 44c00b88 (environment map), 7600187b, e06fa48a (uv matrix) */
#define SKIN_CONT(fam) (((fam) & 7) == DC_STRIP_SKIN1 ? 270 + ((fam) >> 4 & 1) : 296 + ((fam) >> 4 & 1))
/* scratch of skin_run and skin_two: bone matrices for positions and normals, lights.  skin_two finds its own there when `kept` says so */
static float mb[28 * 16] __attribute__((aligned(32))), lb[28 * 16] __attribute__((aligned(32))), nl[3 * (DC_NM1_UMAX + 2)] __attribute__((aligned(32)));
static uint32_t kept;
static struct { uint32_t k, n; } ln;                               /* u_nrm's: the part's first k runs, n vertices, are of one bone each; the others' unit normals are in nl */
static float mbM[16]; static uint32_t lbok, lbf;                    /* skin_run's: the matrix mb was made with; what bones said of lb (1) and SE.b (2), the program's kind they are for, ~0: none made (dc_skin_mesh = 1: all the open mesh's) */
/* A skinned batch across the near plane or with a vertex past the GS range.  The programs' init turns the library's clipping off (mem[221].x = 0): it draws the
 * triangles with all three vertices in front of the near plane and inside its window whole and drops every other one; so do these.  Not inline: the loops share the code cache */
#define COLD static __attribute__((noinline, cold))
/* 1: a vertex beyond the GS range (2048 pixels from the screen's corner; g_gs_out's reason) */
COLD uint32_t gs_range(const uint32_t *q, const uint32_t n) {
    uint32_t some = 0;
    for (uint32_t j = n; j; j--, q += 8) some |= (0x45000000u - (q[1] & 0x7FFFFFFFu)) | (0x45000000u - (q[2] & 0x7FFFFFFFu));
    return some >> 31;
}
/* the triangles to draw, by first vertex, of the n entries o (starts: strips' first vertices); k's depth range over the vertices inside.  0: none; ~0u: the program's (the far plane) */
COLD uint32_t skin_in(dc_vu1_ta_t *const k, const uint32_t *const o, const uint32_t n, const uint32_t starts) {
    near_win(k);
    const float lo = 1.0f / S.r->hi, hi = 1.0f / S.r->lo;
    float a = 3.0e38f, b = 0.0f;
    uint32_t in = 0;
    for (uint32_t i = 0; i < n; i++) {
        const f32a *const e = (const f32a *)o + 8 * i;
        const float q = e[3] * S.zi;
        if (!((q > 0.0f) & (q < hi))) continue;
        if (!(q > lo)) return ~0u;
        if (beyond(e[1], e[2])) continue;
        in |= 1u << i;
        if (q < a) a = q;
        if (q > b) b = q;
    }
    in &= in >> 1 & in >> 2 & ~(starts >> 1 | starts >> 2);       /* (n <= 26: no bit from outside) */
    if (in) { k->npos = n; k->ndraw = n - 2; k->qlo = a; k->qhi = b; k->zlo = zf(a); k->zhi = zf(b); }
    return in;
}
/* only the triangles dr of the entries o, moved up; returns their entries, *ss: the strips' first ones and the end, as less() wants them.  Never more than there
 * were, nor written before read: between two runs lies a vertex outside or a strip's start, and only behind one outside does a run begin with a turned triangle */
COLD uint32_t skin_keep(uint32_t *const o, uint32_t dr, const uint32_t starts, uint32_t *const ss) {
    const uint32_t odd = S.r->cull != PVR_CULLING_SMALL;             /* a strip's odd triangles are wound the other way: kept so (the first vertex twice) */
    uint32_t m = 0, s = 0;
    do {
        const uint32_t i = top1(dr & -dr), b = starts & ((2u << i) - 1u), t = odd & (i - (b ? top1(b & ~(b >> 1)) : 0));
        uint32_t c = 2, g = dr >> i;
        do { c++; g >>= 1; } while (g & 1);
        dr &= ~(((1u << (c - 2)) - 1u) << i);
        s |= 1u << m;
        for (uint32_t j = 0; j < c + t; j++, m++) if (m != i + j - (j ? t : 0)) put(o + 8 * m, o + 8 * (i + j - (j ? t : 0)));
        for (uint32_t j = m - c - t; j < m; j++) o[8 * j] = 0xE0000000u;
        o[8 * (m - 1)] = EOL;
    } while (dr);
    *ss = s | 1u << m;
    return m;
}
/* the part in work: its vertices once, as entries {command word, x, y, 1 / w, colour, fog}, which the strips' entries are copied from; U2: an environment map's {-, -, u, v, colour, -}.
 * A second layer without one has its colours in the command words' place (dc_skin_e1, _e3).
 * Slices of one skin_all find them there when they are of the same part and state (uk) */
#define UW 6u
static uint32_t U_[8 + UW * (DC_NM1_UMAX + 2)] __attribute__((aligned(32))), U2[UW * (DC_NM1_UMAX + 2)] __attribute__((aligned(32)));   /* (8: skin_two's cu starts 4 words before U) */
#define U (U_ + 8)
static const dc_nm1_part_t *part;
typedef struct { float M[16]; dc_strip_k_t k; float qm, qc; uint32_t two, co; } ukey_t;
static ukey_t uk;
static uint32_t ubad, uset;                                       /* ubad: vertices that may lie outside; uset: uk is right */
static float ur2[2];                                              /* the part's 1 / w range (S.M's units), if ur2k */
static uint32_t ur2k, uout;                                       /* uout: u_range's answer */
/* 1: they are there already; else k is noted */
NI uint32_t u_same(const ukey_t *const k) {
    const uint32_t *const a = (const uint32_t *)k; uint32_t *const b = (uint32_t *)&uk, d = uset ^ 1;
    for (uint32_t i = 0; i < sizeof uk / 4; i++) { d |= a[i] ^ b[i]; b[i] = a[i]; }
    uset = 1;
    return d == 0;
}
/* the lines of b bytes at p that are about to be written whole: into the cache without a read from RAM (what was in them is gone; whole lines of p's array) */
AI void fresh(void *const p, const uint32_t b) {
    uint32_t *d = p, *const e = d + (b + 31) / 32 * 8;
    do { ta_movca(d, 0xE0000000u); d += 8; } while (d < e);
}
/* 1: a vertex is not in front, or lies beyond the GS range; the depth range into ur2 */
AI uint32_t u_range(void) {             /* (as words: a positive float's order is its word's; not a number is above every bound) */
#if defined(__sh__)
    return dc_skin_rng(U + 1, part->nu, ur2);
#endif
    const u32a *q = (const u32a *)U + 1, *const e = q + UW * part->nu;
    int32_t a = (int32_t)q[2], b = a; uint32_t m = 0;
    do {
        const uint32_t x = q[0], y = q[1]; const int32_t z = (int32_t)q[2];
        q += UW;
        m |= (0x45000000u - (x & 0x7FFFFFFFu)) | (0x45000000u - (y & 0x7FFFFFFFu)) | (uint32_t)(z - 1);
        if (__builtin_expect(z < a, 0)) a = z;
        if (__builtin_expect(z > b, 0)) b = z;
    } while (q < e);
    memcpy(&ur2[0], &a, 4); memcpy(&ur2[1], &b, 4);
    return m >> 31;
}
/* the range alone (every vertex is inside: positive floats, as words).  Two at a time, one question each: z - a above b - a is below a or above b */
AI void u_depth(void) {
    const u32a *q = (const u32a *)U + 3, *const e = q + UW * part->nu;
    uint32_t a = q[0], w = 0;
    if (part->nu & 1) q += UW;
    for (; q < e; q += 2 * UW) {
        const uint32_t x = q[0], y = q[UW], i = x - a;
        if (__builtin_expect(i > w, 0)) { if ((int32_t)i < 0) { w -= i; a = x; } else w = i; }
        const uint32_t j = y - a;
        if (__builtin_expect(j > w, 0)) { if ((int32_t)j < 0) { w -= j; a = y; } else w = j; }
    }
    const uint32_t b = a + w;
    memcpy(&ur2[0], &a, 4); memcpy(&ur2[1], &b, 4);
}
/* the part's runs of one bone (the converter puts them first) and their vertices */
AI uint32_t u_ones(uint32_t *const nv) {
    const dc_nm1_run_t *const q = dc_nm1_runs(part);
    uint32_t k = 0, n = 0;
    while (k < part->nr && q[k].a == q[k].b) n += q[k++].n;
    *nv = n;
    return k;
}
/* positions, and the command words; ubad: how many may be outside the window of K or the GS range.  The depth range at once, while they are in the cache, if u_look will want it */
NI void u_pos(const dc_skin_k_t *const K, const dc_nm1_sk_t *r, const uint32_t known) {
    const dc_nm1_run_t *const q = dc_nm1_runs(part);
    uint32_t good = 0, n;
    const uint32_t k = u_ones(&n);
    for (uint32_t *d = U, *const o = d + UW * part->nu; d < o; d += 4 * UW) {   /* four vertices are three lines; as fresh() */
        ta_movca(d, 0xE0000000u); d[UW] = 0xE0000000u; ta_movca(d + 8, 0xE0000000u); d[2 * UW] = 0xE0000000u; ta_movca(d + 16, 0xE0000000u); d[3 * UW] = 0xE0000000u;
    }
    if (k) good = dc_skin_p1(K, r, U, q, k, mb);
    if (k < part->nr) good += dc_skin_p2(K, r + n, U + UW * n, q + k, part->nr - k, mb);
    ubad = part->nu - good; ur2k = ubad | (known ^ 1);
    if (ubad) uout = u_range(); else if (!known) u_depth();
}
/* 1: nothing of the part can be seen and leaving it out changes nothing else: every vertex in front and beyond the same edge of the drawn area w (gs_pvr_vu_window's, known), the depths
 * inside the depth fit's range ql .. qh (dc_vu1_ta.h gs_pvr_vu_skip: the window rule).  Mostly the first vertex says no */
AI uint32_t u_off(const float *const w, const dc_vu1_ta_t *const k, const float ql, const float qh) {
    const f32a *u = (const f32a *)U + 1, *const e = u + UW * part->nu;
    const float kx = 16.0f * k->kx, ox = -(k->ofx + 0.5f) * k->kx, ky = 16.0f * k->ky, oy = -(k->ofy + 0.5f) * k->ky;   /* as consts */
    const float x0 = w[0] * kx + ox, x1 = w[1] * kx + ox, y0 = w[2] * ky + oy, y1 = w[3] * ky + oy;
    uint32_t o = 15;
    do {
        const float x = u[0], y = u[1];
        o &= (uint32_t)(x < x0) | (uint32_t)(x > x1) << 1 | (uint32_t)(y < y0) << 2 | (uint32_t)(y > y1) << 3;
        if (__builtin_expect(o == 0, 1)) return 0;
        u += UW;
    } while (u < e);
    return ubad == 0 || (!uout && ur2[0] * S.zi > ql && ur2[1] * S.zi < qh);   /* (0: u_pos has found all of them inside u_window's range) */
}
/* the normals before the colours (cu): nothing to do here if the bones scale evenly (one: their matrices, those of the lights, are there): a vertex of two bones is lit by the one that has more
 * of it, its run's A (afs_plugin.py), so all runs are of one bone for the lights; the blended normal took 87 cycles a vertex more.  A bone that scales unevenly: normals blended by the
 * bones rb and made unit vectors, into nl.  Returns the first ones' number */
NI uint32_t u_nrm(const dc_nm1_sk_t *r, const uint32_t one, const float *const rb) {
    static const float w1 = 1.0f / 65535.0f;
    ln.k = one ? part->nr : 0; ln.n = one ? part->nu : 0;
    if (one) return part->nu;
    fresh(nl, 12 * part->nu);
    dc_skin_n2(r->n, nl, dc_nm1_runs(part), part->nr, rb, &w1);
    return 0;
}
/* The second layer's colours are the first one's but for the alpha: the same colour matrix, and x (what is ORed to one, against the other's) in the alpha alone */
AI uint32_t same_c(const float *const c2, const uint32_t x) {
    uint32_t d = x << 8;
    for (uint32_t i = 0; i < 16; i++) d |= fu(c2[i]) ^ fu(SL.C[i]);
    return d == 0;
}
/* the colour words of the part's entries at u, behind u_nrm: C l + co, l = 2 max(L n, 0): r's normals by the bones' matrices m (those of L), nl's by L */
AI void cu(const float *const C, uint32_t *const u, const uint32_t co, const dc_nm1_sk_t *const r, const float *const m, const float *const L) {
    if (flat(C)) { fill(u + 4, part->nu, UW, flat_word(C, co)); return; }
    if (ln.k) dc_skin_lc(C, r->n, u, dc_nm1_runs(part), ln.k, m, co);
    if (ln.k != part->nr) { dc_strip_xm(L); dc_skin_lf(C, nl + 3 * ln.n, u + UW * ln.n, part->nu - ln.n, co); }
}
/* both layers' (s1 <= 0: the second one's alone, v: its entries) */
NI void cu_two(const float *const c2, uint32_t *v, const int s1, const uint32_t co1, const uint32_t co2, const dc_nm1_sk_t *const r, const float *const m, const float *const L) {
    if (s1 > 0) cu(SL.C, U, co1, r, m, L);
    if (s1 <= 0 || !same_c(c2, co1 ^ co2)) { cu(c2, v, co2, r, m, L); return; }
    const uint32_t *u = U + 4, x = co1 ^ co2;
    uint32_t n = part->nu;
    v += 4;
    do { *v = *u ^ x; u += UW; v += UW; } while (--n);
}
/* Light colours of parts that are far and small on the screen, worked out in every second picture and kept for the one between (hw-skin2); positions are always this picture's.
 * An entry is a part drawn again: the n-th time in a picture is the n-th entry of it.  Kept colours are taken only one picture old, with the same materials and lights, and while the
 * light matrix of the part's first bone has turned by less than about 10 degrees.  No room: every picture as before */
extern uint32_t gs_pvr_frame_no(void) __attribute__((weak));
enum { KEEP_N = 48, KEEP_V = 2048 };
static struct {
    const dc_nm1_part_t *p[KEEP_N];
    struct { float L[12]; uint32_t key, made, seen; uint16_t at, nu; } e[KEEP_N];   /* at, nu: its place in C; made: the picture its colours are of; seen: the last one it was drawn in */
    uint32_t C[KEEP_V], n, top, now, wipe;
} KP;
/* 1: the colours are in U.  0: they are to be worked out, and noted at *to unless NULL */
NI uint32_t kept_light(const float *const rb, const uint32_t co, const int unit, uint32_t **const to) {
    static float P[16] __attribute__((aligned(32)));
    *to = NULL;
    if (!gs_pvr_frame_no) return 0;
    const f32a *const u = (const f32a *)U;
    const uint32_t nu = part->nu;
    if (!(fabsf(S.M[0]) * u[3] < 50.0f)) return 0;                /* pixels a unit (a metre; the bones' matrices end in view space) */
    float x0 = u[1], x1 = x0, y0 = u[2], y1 = y0;
    for (uint32_t i = 8; i < nu; i += 8) {
        const float x = u[UW * i + 1], y = u[UW * i + 2];
        x0 = x < x0 ? x : x0; x1 = x > x1 ? x : x1; y0 = y < y0 ? y : y0; y1 = y > y1 ? y : y1;
    }
    if (!((x1 - x0 < 64.0f) & (y1 - y0 < 64.0f))) return 0;       /* (a boss is far and large) */
    const uint32_t now = gs_pvr_frame_no();
    if (now != KP.now) {
        KP.now = now;
        if (KP.wipe) KP.n = KP.top = KP.wipe = 0;
    }
    uint32_t i = 0, key = co;
    while (i < KP.n && ((KP.p[i] != part) | (KP.e[i].nu != nu) | (KP.e[i].seen == now))) i++;   /* (after a load another mesh may lie there) */
    const uint32_t old = i < KP.n;
    if (!old) {
        if ((i == KEEP_N) | (uint32_t)(KP.top + nu > KEEP_V)) {   /* full: anew from the next picture on if it is with parts that are gone */
            uint32_t n = 0, v = nu;
            for (uint32_t j = 0; j < i; j++) if (now - KP.e[j].seen < 2) { n++; v += KP.e[j].nu; }
            KP.wipe |= (uint32_t)((n < KEEP_N * 3 / 4) & (v < KEEP_V * 3 / 4));
            return 0;
        }
        KP.p[i] = part; KP.e[i].at = (uint16_t)KP.top; KP.e[i].nu = (uint16_t)nu; KP.n++; KP.top += nu;
    }
    for (int j = 0; j < 16; j++) key = (key << 5 | key >> 27) ^ fu(SL.C[j]);
    for (int j = 12; j < 15; j++) key = (key << 5 | key >> 27) ^ fu(SL.L[j]);
    bones(SL.L, rb + 16 * dc_nm1_runs(part)->a, P, 1, unit);
    float d = 0.0f, s = 0.0f;
    for (int j = 0; j < 12; j++) { const float a = P[j], b = a - KP.e[i].L[j]; s += a * a; d += b * b; }
    KP.e[i].seen = now;
    uint32_t *c = KP.C + KP.e[i].at;
    if (old && (uint32_t)(KP.e[i].made == now - 1) & (uint32_t)(KP.e[i].key == key) & (uint32_t)(d < 0.03f * s)) {
        for (uint32_t *w = U + 4, *const e = w + UW * nu; w < e; w += UW) *w = *c++;
        ST(dc_skin_stats.skkept++);
        return 1;
    }
    memcpy(KP.e[i].L, P, sizeof KP.e[i].L);
    KP.e[i].key = key; KP.e[i].made = old ? now : now - (i & 1);  /* (half of those that appear together: again in the next picture, so that the work is spread) */
    *to = c;
    return 0;
}
/* a part with an environment map: u_nrm, and u v (over k's texture) into U2, whose colours are the caller's.  me: SE.b or NULL.  A normal of two bones is blended and made a
 * unit vector once for both, if u_nrm does it */
NI void u_env(const dc_nm1_sk_t *r, const float *const me, const uint32_t one, const float *const rb, const dc_vu1_ta_t *const k) {
    const float ab[4] = { k->ua, k->ub - SE.up[0] * k->ua, k->va, k->vb - SE.up[1] * k->va };   /* (SE's rows are lifted by up) */
    const uint32_t nu = part->nu, n = u_nrm(r, me && one, rb);
    const dc_nm1_run_t *const q = dc_nm1_runs(part);
    uint32_t *w = U2 + 2;
    fresh(U2, 24 * nu);
    for (uint32_t i = 0; i < ln.k; r += q[i].n, w += UW * q[i].n, i++) {
        __builtin_prefetch(me + 16 * q[i + 1 < ln.k ? i + 1 : i].a);
        dc_strip_xm(me + 16 * q[i].a); dc_skin_v1(r->n, w, q[i].n, ab);
    }
    if (n != nu) { dc_strip_xm(SE.L); dc_skin_v2(nl + 3 * n, w, nu - n, ab); }
}
#define U_ENV(r, u, d, n) dc_skin_e2(r, u, d, n, (int32_t)((const char *)U2 - (const char *)U))
#define U_ENV2(r, u, d1, d2, n, uv) dc_skin_e12(r, u, d1, n, d2, (int32_t)((const char *)U2 - (const char *)U), uv)   /* and the first layer's */
#define U_ENV2P(r, u, d1, d2, n, uv) dc_skin_e12p(r, u, d1, n, d2, (int32_t)((const char *)U2 - (const char *)U), uv)
/* no depth range known yet (0): 0 < 1 / w < far; u_look compares the nearest and the farthest vertex with lo */
AI void u_window(dc_skin_k_t *const K, const float a, const float b, const uint32_t known, const float far) {
    if (!known) { K->qm = 0.0f; K->qc = 2000.0f / (far * S.zf); return; }
    K->qm = (a + b) * (0.5f * S.zf); K->qc = b > a ? 2000.0f / ((b - a) * (0.5f * S.zf)) : 3.0e38f;   /* (nothing known: every vertex is outside) */
}
/* what is left to ask of the part's batches: 0 nothing, 1 every one.  *all: the part's range is in ur2 and lies inside */
AI uint32_t u_look(const uint32_t known, const float lo, const float hi, uint32_t *const all) {
    *all = 0;
    if ((ubad == 0) & known) return 0;
    if (!ur2k) { u_depth(); ur2k = 1; }                           /* (a later slice, and the state's range is gone) */
    *all = !(ubad && uout) && ur2[0] * S.zi > lo && ur2[1] * S.zi < hi;
    return *all ^ 1;
}
/* the last entry of each strip of a batch */
AI void eols(uint32_t *const o, const uint32_t n, uint32_t st) {
    o[8 * (n - 1)] = EOL;
    for (; __builtin_expect(st != 0, 0); st &= st - 1) o[8 * top1(st & -st) - 8] = EOL;
}
/* A row: the strips of the batches ns[0 .. nb - 1] that go out in one go, from the records r on (vertices of U, all of them inside), as pieces: s[k].n records from r + s[k].at.  e: where each
 * strip ends in what goes out, t entries; ns_, ne: how many.  A one-sided mesh's strips that are turned away are left out, whole or their first triangles (an even number, from four on): the PVR
 * takes them all, works out the same cross product and throws them away (measured: a quarter of a boss's entries, and an eighth in such beginnings).  A triangle is turned away if the
 * culling's sign says so by more than a quarter of a pixel's square; so what a rounding could decide otherwise goes out as before.  The row's last strip always goes out: its last vertices and
 * colour are the registers' behind the mesh (k->last, LR), and a strip may go on from them.  Nothing is said about a vertex's matrix: a mirrored bone turns the
 * sign on the screen as it does for the PVR.  g, u: less(), summed: 40 t - (vs g + 12 u); g the vertices of the triangles, two again per unit, u the units */
enum { ROW_MOST = 1152 };                                         /* entries of a row at most (a row is one part's; two_more's WIDE is not above it) */
static struct { uint32_t t, g, u, np, ne; struct { uint16_t at, n; } s[ROW_MOST / 3 + 2]; uint16_t e[ROW_MOST / 3 + 2]; } RO;
static __attribute__((noinline, optimize("O2"))) void row(const dc_nm1_ev_t *const r, const uint32_t *ns, const uint32_t nb, const uint32_t cull) {
    const float side = cull == PVR_CULLING_CW ? 1.0f : -1.0f, eps = 0.25f;   /* CW: positive ones are culled */
    uint32_t at = 0, t = 0, g = 0, u = 0, np = 0, ne = 0, end = ~0u;  /* end: the record behind the last piece */
    for (const uint32_t *const nz = ns + nb; ns < nz; ns++) {
        uint32_t st = (*ns & 0x3FFFFFFu) | 1u << (*ns >> 26), v0 = 0;
        do {
            const uint32_t b = st & -st, x = top1(b); st ^= b;
            uint32_t a = at + v0, n = x - v0; v0 = x;
            if (cull != PVR_CULLING_SMALL) {
                const dc_nm1_ev_t *q = r + a; const char *const U1 = (const char *)(U + 1);
                const f32a *p = (const f32a *)(U1 + q[0].o);
                float x1 = p[0], y1 = p[1]; p = (const f32a *)(U1 + q[1].o);
                float x2 = p[0], y2 = p[1], dx = x2 - x1, dy = y2 - y1, s = side;
                uint32_t j = n - 2;
                q += 2;
                do {
                    p = (const f32a *)(U1 + q->o); q++;
                    x1 = p[0]; y1 = p[1];
                    const float ex = x1 - x2, ey = y1 - y2, c = (dx * ey - dy * ex) * s;
                    if (!(c > eps)) break;
                    x2 = x1; y2 = y1; dx = ex; dy = ey; s = -s;
                } while (--j);
                if (!j) { if (st | (uint32_t)(nz - ns - 1)) { ST(dc_skin_stats.skaway += n); continue; } j = n - 2; }   /* (the row's last strip goes out whole) */
                j = (n - 2 - j) & ~1u;
                if (j >= 4) { a += j; n -= j; ST(dc_skin_stats.skaway += j); }
            }
            if (a != end) { RO.s[np].at = (uint16_t)a; RO.s[np].n = 0; np++; }
            RO.s[np - 1].n = (uint16_t)(RO.s[np - 1].n + n); end = a + n;
            t += n; RO.e[ne++] = (uint16_t)t;
            const uint32_t z = (n + 3) * 43 >> 8;
            u += z; g += n - 2 + 2 * z;
        } while (st);
        at += *ns >> 26;
    }
    RO.t = t; RO.g = g; RO.u = u; RO.np = np; RO.ne = ne;
}
/* the ends of strips in the piece [p, p + c) of that row, at d1 and at d2 unless NULL; e: the first one to come, returned for the next piece */
AI uint32_t row_ends(uint32_t e, const uint32_t p, const uint32_t c, uint32_t *const d1, uint32_t *const d2) {
    for (uint32_t y; e < RO.ne && (y = RO.e[e] - p) <= c; e++) { d1[8 * y - 8] = EOL; if (d2) d2[8 * y - 8] = EOL; }
    return e;
}
/* 16-bit texture coordinates: 24 bytes of the scene's vertex buffer a vertex instead of 28 (16-bit floats, u in the upper half).  Where a picture needs them, gs_pvr.c takes every vertex into
 * the cache again for that (uv16: 8 ms an update at a boss of 21,000 vertices, and what it saves was not known before, so all entries were read); here they are made of
 * entries just written.  Only if the state's header says so (uv_set, under the same rule), which is then the run's own, like one with culling: skin_all ends it */
static uint32_t uv_on;                                            /* a header of this run has it */
AI float uv_abs(const float x) { return __builtin_fabsf(x); }
/* the state just built (and culled), no batch open: |s|, |t| are s, t at most */
NI uint32_t uv_set(const float s, const float t) { const uint32_t r = gs_pvr_vu_uv16(s, t); uv_on |= r; return r; }
/* the same for an environment map: E (n, 1), n as env_rows' */
NI uint32_t uv_set_env(const dc_vq_t *const E, const float f) {
    float b[2];
    for (int i = 0; i < 2; i++) b[i] = root((E[0].f[i] * E[0].f[i] + E[1].f[i] * E[1].f[i]) + E[2].f[i] * E[2].f[i]) * f + uv_abs(E[3].f[i]);
    return uv_set(b[0], b[1]);
}
/* the first or only layer's u v: S.r->uv over the mesh's */
NI uint32_t uv_set_own(void) {
    const float *const m = dc_skin_uvmax;
    return uv_set(m[0] + m[1] > 0.0f ? 2.0f * uv_abs(S.r->uv[0]) * m[0] + uv_abs(S.r->uv[1]) : 3.0e38f, 2.0f * uv_abs(S.r->uv[2]) * m[1] + uv_abs(S.r->uv[3]));
}
/* a second layer's: E (n, 1), or skin_two's m2 without the texture's size */
NI uint32_t uv_set_two(dc_vu1_t *const v, const float *const M2, const uint32_t env) {
    if (env) return uv_set_env(&v->mem[1012], 1.01f);
    const float *const m = dc_skin_uvmax;
    return uv_set(m[0] + m[1] > 0.0f ? 2.0f * uv_abs(M2[0]) * m[0] + uv_abs(M2[4]) * m[1] + uv_abs(M2[1]) : 3.0e38f, 2.0f * uv_abs(M2[2]) * m[1] + uv_abs(M2[5]) * m[0] + uv_abs(M2[3]));
}
AI uint32_t skin_run(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, uint32_t nb, const uint32_t set, const dc_nm1_ev_t *r) {
    enum { ROOM = 3 * DC_NM1_VMAX };
    static const uint32_t rt[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 }, ro[4] = { 0x8000u | ROOM / 2, 0x300E4000u, 0x412u, 0 };
    static const uint8_t sknc[4] = { 146, 124, 136, 115 };        /* the no-clip programs' resume addresses */
    const uint32_t pc = v->tpc & 0x7FF, two = fam & (DC_STRIP_ENV | DC_STRIP_TWO), col = (fam & 7) >= DC_STRIP_SKINC2, nc = fam & DC_STRIP_SKNC, env = fam & DC_STRIP_SKENV, first = nc ? 47 : two ? 2 : col ? 23 : 33,
        cont = env ? (fam & 7) == DC_STRIP_SKIN1 ? nc ? 135 : 180 : nc ? 157 : 206 : nc ? sknc[(fam & 7) - DC_STRIP_SKIN2] : two ? SKIN_CONT(fam) : col ? (fam & 7) == DC_STRIP_SKINC1 ? 120 : 141 : (fam & 7) == DC_STRIP_SKIN1 ? 170 : 196;
    int st = 0;
    if (((pc != first) & (pc != cont)) | (dc_vu1_ta_on == 0)) { ST(dc_strip_stats.r_state++); return 0; }
    if (!dc_vu1_ta_sopen && __builtin_expect((st = gs_pvr_vu_state(rt)) <= 0, 0)) {
        if (!st) { ST(dc_strip_stats.r_state++); return 0; }
        v->tpc = cont;                                            /* as strip_run */
        ST(dc_strip_stats.undrawn += nb);
        return nb;
    }
    if ((two || STALE(v, fam)) && !rows(v, fam)) { ST(dc_strip_stats.r_rows++); return 0; }   /* (two layers: skin_two's constants) */
    const uint32_t cull = S.r->cull != PVR_CULLING_SMALL, uvw = gs_pvr_uv_next | uv_on;   /* (uv_on: skin_two's; the header may still say so.  Making room may change the first) */
    if ((cull | uvw) & (uint32_t)(dc_vu1_ta_sopen != 0)) gs_pvr_vu_shut();
    int32_t fr = 0;                                               /* entries left in unused chunks, at least (0: not known) */
    if (dc_vu1_ta_sopen && (fr = (int32_t)dc_vu1n_run_room(rt)) < ROOM) { gs_pvr_vu_shut(); fr = 0; }   /* no room, the chunk just full, another tag's batch: a new one
                                                                   * below, never the kernels (layers share a path) */
    if (!dc_vu1_ta_sopen) {
        if (!st && (st = gs_pvr_vu_state(rt)) <= 0) { ST(dc_strip_stats.r_state++); return 0; }
        if (gs_pvr_vu_room(ROOM)) ST(dc_strip_stats.room++);
    }
    if (cull) gs_pvr_vu_cull(S.r->cull);
    const uint32_t uvs = uvw && (env ? uv_set_env(&v->mem[1008], nc ? 8.0f : 1.01f) : uv_set_own());
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    float ql = 3.0e38f, qh = -3.0e38f;
    float w[6] __attribute__((aligned(8))) = { -3.0e38f, 3.0e38f, -3.0e38f, 3.0e38f };   /* (not known: nothing lies outside, u_off) */
    if (gs_pvr_vu_window(rt, w)) { ql = w[4]; qh = w[5]; }
    if (st && !dc_vu1n_run_open(ro, st)) { if (gs_pvr_vu_low(ROOM)) ST(dc_strip_stats.r_room++); else ST(dc_strip_stats.r_state++); return 0; }
    if ((S.tgen != dc_vu1n_fb_gen) | (uint32_t)(S.zf != k->zf)) consts(k);
    dc_skin_k_t K = { S.k.fa, S.k.fb, 0.0f, 0.0f, 4.0e6f, 1.0f / 65535.0f, S.k.fogmask, S.k.x80 };
    const float uv[4] = { 2.0f * S.k.ua, S.k.ub, 2.0f * S.k.va, S.k.vb }, *const rb = v->mem[384].f;
    const float lo = 1.0f / S.r->hi, hi = 1.0f / S.r->lo;
    const float far = hi < TA_FAR_Q ? hi : TA_FAR_Q;              /* (u_window: a vertex nearer has every batch, or the part's range, looked at: S.nq) */
    const uint32_t co = col ? 0 : k->rgbor | (uint32_t)k->alut[SL.a] << 24;   /* (col: S.k.co; SL is another mesh's, or refused lights) */
    kept = 0;
    uint32_t lc = 0;                                              /* col: the last vertex's colour */
    uint32_t *d = k->d, *dend = k->dend, *last = !st && k->pre == 3 ? k->last : NULL;
    uint32_t i = 0, ne = 0, nt = 0, ask = 1, am = 256;                    /* am: the smallest alpha accepted */
    /* the mesh's next parts too: the same state, constants, bones and lights, and nothing of the game comes between two parts.  done: the batches of the parts before this one */
    for (uint32_t done = 0, more = ns + nb == (const uint32_t *)(part + 1) + part->nb ? dc_skin_more : 0;;) {   /* (skin_two may ask for less than the part) */
    const dc_nm1_sk_t *const ur = dc_nm1_verts(part, col);
    const uint16_t *const az = (const uint16_t *)(dc_nm1_runs(part) + part->nr) + (ns - (const uint32_t *)(part + 1));   /* col: the batches' alpha */
    const uint32_t known = qh > 0.0f;
    const uint32_t old = dc_skin_mesh & 1;                        /* the part before was this mesh's: its bones */
    dc_skin_mesh = 0;
    {
        uint32_t same = 0;
        u_window(&K, ql > lo ? ql : lo, qh < far ? qh : far, known, far);
        if (!done) {                                              /* (only a run's first part can be there already) */
            ukey_t y;
            for (int i = 0; i < 16; i++) y.M[i] = S.M[i];
            y.k = S.k; y.qm = K.qm; y.qc = K.qc; y.two = env; y.co = co;
            same = u_same(&y);
        }
        if (!same) {
            uint32_t d = old ^ 1;
            if (!done) for (int i = 0; i < 16; i++) d |= fu(mbM[i]) ^ fu(S.M[i]);
            if (d) { bones(S.M, rb, mb, set, 0); memcpy(mbM, S.M, sizeof mbM); }
            u_pos(&K, ur, known);
            if (__builtin_expect(known && u_off(w, k, ql > lo ? ql : lo, qh < hi ? qh : hi), 0)) {   /* no lights, no entries */
                uset = 0; dc_skin_mesh = 1;
                if (!old) lbf = ~0u;                              /* (lb is not made) */
                ST(dc_skin_stats.skoff++; dc_skin_stats.skoffv += part->nu);
                i = nb;
                goto next;
            }
            if (col) for (uint32_t i = 0, cm = S.k.cm, cc = S.k.co; i < part->nu; i++) U[UW * i + 4] = (dc_nm1_sk_col(ur + i) & cm) | cc;
            else {
                uint32_t *to = NULL;
                if (!env && flat(SL.C)) { fill(U + 4, part->nu, UW, flat_word(SL.C, co)); lbf = ~0u; ST(dc_skin_stats.skflat++); }   /* (lb is not made) */
                else if (!env && kept_light(rb, co, nc ? 2 : 1, &to)) lbf = ~0u;   /* (lb is not made) */
                else {
                    const uint32_t kind = fam & (DC_STRIP_SKNC | DC_STRIP_SKENV);
                    if ((old ^ 1) | (lbf ^ kind)) {
                        float L[16] __attribute__((aligned(8)));
                        for (int i = 0; i < 16; i++) L[i] = i < 12 ? SL.L[i] * (1.0f / 32767.0f) : SL.L[i];
                        lbok = bones(L, rb, lb, set, nc ? 2 : 1);
                        if (env) lbok |= env_rows(&v->mem[1008], rb, set, nc ? 2 : 1) << 1;
                        lbf = kind;
                    }
                    if (__builtin_expect(env != 0, 0)) u_env(ur, lbok & 2 ? SE.b : NULL, lbok & 1, rb, k);
                    else u_nrm(ur, lbok & 1, rb);
                    cu(SL.C, env ? U2 : U, co, ur, lb, SL.L);
                    if (to) for (uint32_t i = 0; i < part->nu; i++) to[i] = U[UW * i + 4];
                }
            }
            dc_skin_mesh = 1;
        } else dc_skin_mesh = old;
    }
    uint32_t all;
    const uint32_t chk = u_look(known, lo, hi, &all);             /* 0: no batch is looked at */
    for (; i < nb; i++) {
        const uint32_t n = ns[i] >> 26, cross = d + 8 * n > dend, z = col ? az[i] : SL.a;
        uint32_t *const o = cross ? aside : d;
        uint32_t some = 0, dr = 0, m = n, ss = (ns[i] & 0x3FFFFFFu) | 1u << n;   /* some: not every triangle, dr: these */
        float top = 0.0f;                                         /* the largest depth drawn, if looked at (else below `far`) */
        if (__builtin_expect(env != 0, 0)) U_ENV(r, U, o, n); else dc_skin_e(r, U, o, n, uv);
        if (uvs) uv_pack(o, n);
        eols(o, n, ns[i] & 0x3FFFFFFu);
        ask |= (uint32_t)(z < am);
        if (__builtin_expect((chk | ask) != 0, 0)) {              /* beyond the planes: some; the first batch, a new depth or alpha: gs_pvr's answer */
            const f32a *const q = (const f32a *)o + 3;
            float a = ur2[0], b = ur2[1];
            uint32_t in = 1;
            if (!all) {
                a = b = q[0];
                for (uint32_t j = 0; j < n; j++) { const float x = q[8 * j]; in &= (uint32_t)(x > 0.0f); a = x < a ? x : a; b = x > b ? x : b; }
            }
            a *= S.zi; b *= S.zi;
            if (!all) some = gs_range(o, n) | (uint32_t)!(in & (uint32_t)((a > lo) & (b < hi)));
            ask |= some | (uint32_t)!((a >= ql) & (b <= qh));
            top = b;
            k->npos = n; k->ndraw = n - 2; k->qlo = a; k->qhi = b; k->zlo = zf(a); k->zhi = zf(b);
        }
        if (__builtin_expect(some, 0)) {
            dr = nc ? ~0u : skin_in(k, o, n, ns[i] & 0x3FFFFFFu);  /* (no clip: whatever it makes of a vertex behind the camera) */
            if (dr == ~0u) { ST(dc_strip_stats.r_far++); break; }
            ST(dc_skin_stats.sksome++);
            if (!dr) { r += n; continue; }
            ask = 1; top = k->qhi;                                /* (skin_in's: below the near plane's) */
        }
        if (__builtin_expect(!(top < TA_FAR_Q), 0) && top > S.nq) S.nq = top;
        if (__builtin_expect(ask != 0, 0)) {
            k->amin = z;
            if (last) { k->pre = 3; k->last = last; }
            if (!gs_pvr_vu_fuse_done(k, n)) { ST(dc_strip_stats.r_done++); break; }
            ql = k->qlo; qh = k->qhi; ask = 0;
            if (z < am) am = z;
        }
        if (last) last[0] = EOL;
        last = NULL;
        if (col) {
            if (__builtin_expect(S.at != NULL, 0)) ptab(o, n);
            lc = dc_nm1_sk_col((const dc_nm1_sk_t *)((const char *)ur + r[n - 1].o / 24u * sizeof *ur));
        }
        if (__builtin_expect(some, 0)) m = skin_keep(o, dr, ns[i] & 0x3FFFFFFu, &ss);
        r += n; nt += n - 2; ne += m;
        if (__builtin_expect(cross, 0)) {
            PUT_OVER(d, aside, (uint32_t)(dend - d), m, (k->d = d, d = gs_pvr_vu_grow(k), dend = k->dend, fr -= (int32_t)TA_CHUNK));
        } else d += 8 * m;
        *k->less += less(ss, m, k->vs);
        ROOM_CHK(fr);
        for (uint32_t go = !(chk | ask | col);; go = 0) {
            if (__builtin_expect(fr < ROOM, 0)) {
                k->d = d; dc_vu1_ta_sopen = 1; st = 0;
                if ((fr = (int32_t)dc_vu1n_run_room(rt)) < ROOM) { i++; again = 1; goto full; }
                d = k->d; dend = k->dend;
            }
            if (!go) break;
            /* nothing left to ask: the batches that fit into this chunk and the free ones that are known, in one go, in pieces up to a chunk's end */
            const uint32_t w = (uint32_t)(dend - d) / 8u + ((uint32_t)fr & ~(TA_CHUNK - 1));
            uint32_t j = i + 1, t = 0;
            for (uint32_t x; j < nb && t + (x = ns[j] >> 26) <= (w < ROW_MOST ? w : ROW_MOST); j++) t += x;
            if (!t) break;
            row(r, ns + i + 1, j - i - 1, S.r->cull);
            uint32_t p = 0, z = 0;
            for (uint32_t s = 0; s < RO.np; s++) {
                const dc_nm1_ev_t *q = r + RO.s[s].at;
                for (uint32_t n = RO.s[s].n, c; n; n -= c, q += c, p += c) {
                    if (d == dend) { k->d = d; d = gs_pvr_vu_grow(k); dend = k->dend; fr -= (int32_t)TA_CHUNK; }
                    c = (uint32_t)(dend - d) / 8u;
                    if (c > n) c = n;
                    if (__builtin_expect(env != 0, 0)) U_ENV(q, U, d, c); else dc_skin_e(q, U, d, c, uv);
                    if (uvs) uv_pack(d, c);
                    z = row_ends(z, p, c, d, NULL);
                    d += 8 * c;
                }
            }
            r += t;
            *k->less += 40 * p - (k->vs * RO.g + 12 * RO.u);
            nt += p - 2 * RO.ne; ne += p;
            ST(dc_skin_stats.skrow += p);
            i = j - 1;                                            /* (the loop's own step) */
            if (j == nb) break;
        }
    }
next:
    if (more && i == nb && ne && fr < ROOM) {                     /* (the batches in one row used it up: a next part's first one may need a chunk) */
        k->d = d; dc_vu1_ta_sopen = 1;
        fr = (int32_t)dc_vu1n_run_room(rt);
        d = k->d; dend = k->dend;
        if (fr < ROOM) more = 0;                                  /* nm_skin asks for the next part */
    }
    if (more && i == nb) {
        done += nb; more--; i = 0; uset = 0;                      /* (uset: U is the part's before) */
        part = (const dc_nm1_part_t *)((const uint32_t *)part + part->words);
        ns = (const uint32_t *)(part + 1); nb = part->nb; r = (const dc_nm1_ev_t *)(dc_nm1_verts(part, col) + part->nu);
        continue;
    }
full:
    if (done && again && i < nb) dc_skin_mesh |= 4;               /* (no room in the midst of a next part: nm_skin asks for the rest) */
    i += done;
    break;
    }
    if (!i) { if (st) gs_pvr_vu_cancel(); return 0; }
    if (!ne) { if (st) gs_pvr_vu_cancel(); }                      /* (nothing of it in sight: the open batch as it was) */
    else {
        k->d = d;
        const uint32_t *const e = d - 8;
        uint32_t *const f = dc_vu1n_fb_last;
        k->last = d - 8; k->pre = 3; k->nput += ne; k->ntri += nt;
        far_to(d, ne, am);
        f[0] = uvs ? e[4] & 0xFFFF0000u : e[4]; f[1] = e[5]; f[2] = fu(((const f32a *)e)[3] * S.zi); f[3] = 0; const uint32_t cl = col ? lc : e[6];
        f[4] = cl >> 17 & 127; f[5] = cl >> 9 & 127; f[6] = cl >> 1 & 127; f[7] = col ? cl >> 25 : SL.a;
        f[8] = f[9] = f[10] = f[11] = 0;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
    }
    v->tpc = cont;
    ST(dc_skin_stats.skruns++; dc_skin_stats.skbatches += i; dc_skin_stats.skverts += ne);
    return i;                                                     /* (more than nb: the next parts' too) */
}
/* skin_two: a mesh's next parts under the same two states, bones and lights: as many of the `more` behind *next as WIDE entries and the pool's room take without a list going to the TA for
 * them.  Asked once this part's own room is made: a list that goes for it leaves room for the others */
NI uint32_t two_more(const dc_nm1_part_t **const next, uint32_t *const nv, const uint32_t more) {
    enum { WIDE = 1152 };                                         /* 22 of the pool's chunks */
    _Static_assert((int)WIDE <= (int)ROW_MOST, "row() writes behind RO");      /* (a part alone may be as long) */
    uint32_t parts = 0;
    while (parts < more) {
        const dc_nm1_part_t *const q = (const dc_nm1_part_t *)((const uint32_t *)*next + (*next)->words);
        const uint32_t *const m = (const uint32_t *)(q + 1);
        uint32_t t = *nv;
        for (uint32_t i = 0; i < q->nb; i++) t += m[i] >> 26;
        if (t > WIDE || gs_pvr_vu_low(2 * t + 4 * TA_CHUNK + 16)) break;   /* (the most gs_pvr_vu_room asks for: room, 16 and a chunk for a scene not open yet) */
        *nv = t; *next = q; parts++;
    }
    return parts;
}
/* 404d6534 / 4428160b (skinned, two / one bone, render state 3) send each batch twice: as 51e3322a / 3c86d23c do, then with uv = E (n, 1), E = mem[1012..1015], and other colour
 * factors and caps (mem[500], [501], [503] for [496], [497], [499]), each packet after its PRMODE (mem[504..505]; the second one's value is the
 * upper half of the first's).  82b9cf29 / dc3bcfb6: uv = M (s, t, 1, 1), M there too.  Here one pass over the batches writes both layers, each a run of its own: position, depth and lights are the first one's.  Both states are opened, the
 * second one's batch stays open; the first one's entries go before its header, or into their own list.  All batches of the first layer lie before those of the second: the first
 * layer's vertex alpha is 1 (else not taken), so this differs only where the first layer itself is blended by its texels' alpha (the game's are opaque), behind translucent texels of a
 * nearer batch.  It reads every constant from memory for each batch */
NI uint32_t skin_two(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, uint32_t nb, const uint32_t set, const dc_nm1_ev_t *r) {
    enum { MOST = 304 };                                          /* entries of a part's layer in one go: with the other one's, two headers and what gs_pvr_vu_two asks for 8 chunks (SLICE_V's reason) */
    static const uint32_t rt[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 };
    const uint32_t pc = v->tpc & 0x7FF, cont = SKIN_CONT(fam), env = fam & DC_STRIP_ENV;
    if ((pc != 2) & (pc != cont)) { ST(dc_strip_stats.r_state++); return 0; }
    /* the second layer's colour matrix, uv matrix, alpha; which bones scale evenly.  kept: the last slice of the same mesh made these, S, SL, SE.b, mb and lb (skin_all: nothing came between) */
    static float C2[16] __attribute__((aligned(32))), M2[6], win[5];
    static uint32_t a2, even;
    uint32_t had = kept | dc_skin_mesh >> 1;                      /* (2: the part before was this mesh's) */
    kept = 0; dc_skin_mesh = 0;
    if (!had) {
        if (!two_ok(v, !env)) return 0;                           /* (leaves the second one's colour matrix) */
        for (int i = 0; i < 16; i++) C2[i] = SL.C[i];
        a2 = SL.a;
        if (!env) {
            if (!rows(v, fam | DC_STRIP_LAYER2)) { ST(dc_strip_stats.r_rows++); return 0; }
            for (int i = 0; i < 4; i++) M2[i] = S.r->uv[i];
            M2[4] = S.r->xu; M2[5] = S.r->xv;
        }
        if (!rows(v, fam)) { ST(dc_strip_stats.r_rows++); return 0; }
    }
    uint32_t nall = nb;
    uint32_t nv = 0;
    for (uint32_t i = 0; i < nb; i++) {
        if (nv + (ns[i] >> 26) > MOST) { nb = i; again = 1; break; }
        nv += ns[i] >> 26;
    }
    const dc_nm1_part_t *next = part;
    uint32_t parts = 0, done = 0, more = nb == nall ? dc_skin_more : 0, room = 2 * nv + 3 * TA_CHUNK;
    const uint32_t ro[4] = { 0x8000u | DC_NM1_VMAX, 0x300E4000u, 0x412u, 0 };
    dc_vu1_ta_t *const k = &dc_vu1n_fb_k;
    dc_vu1_ta_t k1;
    dc_vu1_mark_t mk;
    dc_vu1_out_t A;
    int s1, s2;
    uint32_t p1 = 0, p2 = 0;                                      /* the layers with 16-bit u v */
    v->mem[221].u[0] = 0;
    for (uint32_t t = 0;; t++) {
        layer(v, 0);
        if (!(s1 = gs_pvr_vu_state(rt))) goto no;
        if (s1 > 0) {
            if (gs_pvr_vu_room(room)) ST(dc_strip_stats.room++);
            if (more) { parts = two_more(&next, &nv, more); more = 0; room = 2 * nv + 3 * TA_CHUNK; }
            gs_pvr_vu_cull(S.r->cull);
            p1 = (gs_pvr_uv_next | uv_on) && uv_set_own();        /* (uv_on: the header may still say so) */
            if (!dc_vu1n_run_open(ro, s1)) goto no;
            const int ok = gs_pvr_vu_mark(&mk, SL.a);
            k1 = *k;
            gs_pvr_vu_cancel();
            if (!ok) goto no;
        }
        layer(v, 1);
        if (!(s2 = gs_pvr_vu_state(rt))) goto no;
        if (s2 < 0) {                                             /* no pixel of the second one: the first alone */
            uint32_t c = nb;
            if (s1 > 0) { layer(v, 0); c = skin_run(v, fam, ns, nb, set, r); layer(v, 1); }
            else { v->tpc = cont; ST(dc_strip_stats.undrawn += nb); }
            return c;
        }
        if (s1 < 0) {
            if (gs_pvr_vu_room(room)) ST(dc_strip_stats.room++);
            if (more) { parts = two_more(&next, &nv, more); more = 0; room = 2 * nv + 3 * TA_CHUNK; }
        }
        gs_pvr_vu_cull(S.r->cull);
        p2 = (gs_pvr_uv_next | uv_on) && uv_set_two(v, M2, env);
        if (!dc_vu1n_run_open(ro, s2)) goto no;
        if (s1 < 0 || gs_pvr_vu_two(&A, &mk, k, a2, nv)) break;
        gs_pvr_vu_cancel();                                       /* the scene was cut or a list ended between the two: again, from there */
        if (t) goto no;
    }
    if (s1 < 0) k1 = *k;
    if ((fu(k1.kx) ^ fu(k->kx)) | (fu(k1.ky) ^ fu(k->ky)) | (fu(k1.ofx) ^ fu(k->ofx)) | (fu(k1.ofy) ^ fu(k->ofy)) | (fu(k1.zf) ^ fu(k->zf)) | (k1.fogmask ^ k->fogmask) | (uint32_t)(!k1.mode != !k->mode)) nb = parts = 0;   /* (2: textured, 1: untextured with a depth fit) */
    consts(&k1);
    S.tgen = ~0u;                                                 /* (the open batch is the second state's) */
    dc_skin_k_t K = { S.k.fa, S.k.fb, 0.0f, 0.0f, 4.0e6f, 1.0f / 65535.0f, S.k.fogmask, S.k.x80 };
    const float uv1[4] = { 2.0f * S.k.ua, S.k.ub, 2.0f * S.k.va, S.k.vb }, *const rb = v->mem[384].f;
    /* (mb holds the target's scale and offset and the depth steps too) */
    if ((had ^ 1) | (fu(win[0]) ^ fu(k1.kx)) | (fu(win[1]) ^ fu(k1.ky)) | (fu(win[2]) ^ fu(k1.ofx)) | (fu(win[3]) ^ fu(k1.ofy)) | (fu(win[4]) ^ fu(k1.zf))) {
        win[4] = k1.zf; win[0] = k1.kx; win[1] = k1.ky; win[2] = k1.ofx; win[3] = k1.ofy;
        float L[16] __attribute__((aligned(8)));
        bones(S.M, rb, mb, set, 0);
        for (int i = 0; i < 16; i++) L[i] = i < 12 ? SL.L[i] * (1.0f / 32767.0f) : SL.L[i];
        even = bones(L, rb, lb, set, 1);
        if (env) even |= env_rows(&v->mem[1012], rb, set, 1) << 1;
    }
    /* u, v = m2 (u, v, 1, 0): as consts, over the second state's texture */
    const float m2[16] __attribute__((aligned(8))) = { M2[0] * (2.0f * k->ua), M2[5] * k->va, 0, 0, M2[4] * k->ua, M2[2] * (2.0f * k->va), 0, 0, M2[1] * k->ua + k->ub, M2[3] * k->va + k->vb, 1.0f };   /* (1: dc_skin_e13p's) */
    const float lo = 1.0f / S.r->hi, hi = 1.0f / S.r->lo;
    const uint32_t c1 = k1.rgbor | (uint32_t)k1.alut[SL.a] << 24, c2 = k->rgbor | (uint32_t)k->alut[a2] << 24;
    float ql = 3.0e38f, qh = -3.0e38f;
    const float far = hi < TA_FAR_Q ? hi : TA_FAR_Q;              /* (as skin_run's) */
    float w[6] __attribute__((aligned(8))) = { -3.0e38f, 3.0e38f, -3.0e38f, 3.0e38f };   /* (as skin_run's) */
    if (gs_pvr_vu_window(rt, w)) { ql = w[4]; qh = w[5]; }
    uint32_t i = 0, ne = 0, nt = 0, ask = 1;
    for (;;) {                                                    /* a part */
    const uint32_t known = qh > 0.0f;
    {
        const dc_nm1_sk_t *const ur = dc_nm1_verts(part, 0);
        ukey_t y;
        u_window(&K, ql > lo ? ql : lo, qh < far ? qh : far, known, far);
        for (int i = 0; i < 16; i++) y.M[i] = S.M[i];
        y.k = S.k; y.qm = K.qm; y.qc = K.qc; y.two = 1; y.co = c1 ^ c2 << 1;
        if (!(u_same(&y) & had)) {
            u_pos(&K, ur, known);
            if (__builtin_expect(known && nb && u_off(w, k, ql > lo ? ql : lo, qh < hi ? qh : hi), 0)) {   /* the whole part, not only this slice: no lights, no entries */
                i = nb = nall; again = uset = 0;
                ST(dc_skin_stats.skoff++; dc_skin_stats.skoffv += part->nu);
            } else {
                if (env) u_env(ur, even & 2 ? SE.b : NULL, even & 1, rb, k);
                else if (!(flat(SL.C) & flat(C2))) u_nrm(ur, even & 1, rb);
                else ST(dc_skin_stats.skflat++);
                cu_two(C2, env ? U2 : U - 4, s1, c1, c2, ur, lb, SL.L);
            }
        }
    }
    uint32_t all;
    const uint32_t chk = u_look(known, lo, hi, &all);
    for (; i < nb; i++) {
        const uint32_t n = ns[i] >> 26, x1 = s1 < 0 || A.d + 8 * n > A.dend, x2 = k->d + 8 * n > k->dend;
        uint32_t *const o1 = x1 ? aside : A.d, *const o2 = x2 ? aside + 8 * (DC_NM1_VMAX + 2) : k->d;
        uint32_t some = 0, dr = 0, m = n, ss = (ns[i] & 0x3FFFFFFu) | 1u << n;   /* some: not every triangle, dr: these */
        float top = 0.0f;                                         /* the largest depth drawn, if looked at (else below `far`) */
        if (env) U_ENV(r, U, o2, n); else dc_skin_e3(r, U, o2, n, m2);
        if (p2) uv_pack(o2, n);
        eols(o2, n, ns[i] & 0x3FFFFFFu);
        if (__builtin_expect((chk | ask) != 0, 0)) {              /* beyond the planes: some; the first batch, a new depth: gs_pvr's answer */
            const f32a *const q = (const f32a *)o2 + 3;
            float a = ur2[0], b = ur2[1];
            uint32_t in = 1;
            if (!all) {
                a = b = q[0];
                for (uint32_t j = 0; j < n; j++) { const float x = q[8 * j]; in &= (uint32_t)(x > 0.0f); a = x < a ? x : a; b = x > b ? x : b; }
            }
            a *= S.zi; b *= S.zi;
            if (!all) some = gs_range(o2, n) | (uint32_t)!(in & (uint32_t)((a > lo) & (b < hi)));
            ask |= some | (uint32_t)!((a >= ql) & (b <= qh));
            top = b;
            k->npos = n; k->ndraw = n - 2; k->qlo = a; k->qhi = b; k->zlo = zf(a); k->zhi = zf(b);
        }
        if (__builtin_expect(some, 0)) {
            dr = skin_in(k, o2, n, ns[i] & 0x3FFFFFFu);
            if (dr == ~0u) { ST(dc_strip_stats.r_far++); break; }
            ST(dc_skin_stats.sksome++);
            if (!dr) { r += n; continue; }
            ask = 1; top = k->qhi;                                /* (skin_in's: below the near plane's) */
        }
        if (__builtin_expect(!(top < TA_FAR_Q), 0) && top > S.nq) S.nq = top;
        if (__builtin_expect(ask != 0, 0)) {
            k->amin = a2;
            if (!gs_pvr_vu_fuse_done(k, n)) { ST(dc_strip_stats.r_done++); break; }
            ql = k->qlo; qh = k->qhi; ask = 0;
        }
        if (s1 > 0) { if (env) dc_skin_e(r, U, o1, n, uv1); else dc_skin_e1(r, U, o1, n, uv1); if (p1) uv_pack(o1, n); eols(o1, n, ns[i] & 0x3FFFFFFu); }
        if (__builtin_expect(some, 0)) { m = skin_keep(o2, dr, ns[i] & 0x3FFFFFFu, &ss); if (s1 > 0) skin_keep(o1, dr, ns[i] & 0x3FFFFFFu, &ss); }   /* (both layers: the same triangles) */
        *k->less += less(ss, m, k->vs);
        if (s1 > 0) {
            *k1.less += less(ss, m, k1.vs);
            if (__builtin_expect(x1, 0)) {
                PUT_OVER(A.d, o1, (uint32_t)(A.dend - A.d), m, gs_pvr_vu_two_grow(&A));
            } else A.d += 8 * m;
        }
        if (__builtin_expect(x2, 0)) {
            PUT_OVER(k->d, o2, (uint32_t)(k->dend - k->d), m, gs_pvr_vu_grow(k));
        } else k->d += 8 * m;
        r += n; nt += n - 2; ne += m;
        if (chk || i + 1 == nb) continue;
        /* nothing left to ask: the other batches in one go, both layers in pieces up to the next end of a chunk */
        const uint32_t both = (uint32_t)(s1 > 0) & (uint32_t)(p1 != 0) & (uint32_t)(p2 != 0);
        uint32_t p = 0, z = 0;
        row(r, ns + i + 1, nb - i - 1, S.r->cull);
        for (uint32_t s = 0; s < RO.np; s++) {
            const dc_nm1_ev_t *q = r + RO.s[s].at;
            for (uint32_t n = RO.s[s].n, c; n; n -= c, q += c, p += c) {
                if (k->d == k->dend) gs_pvr_vu_grow(k);
                if (s1 > 0 && A.d == A.dend) gs_pvr_vu_two_grow(&A);
                uint32_t *const d2 = k->d, *const d1 = s1 > 0 ? A.d : NULL;
                const uint32_t w2 = (uint32_t)(k->dend - d2) >> 3, w1 = s1 > 0 ? (uint32_t)(A.dend - d1) >> 3 : w2;
                c = n;
                if (c > w2) c = w2;
                if (c > w1) c = w1;
                if (both) { if (env) U_ENV2P(q, U, d1, d2, c, uv1); else dc_skin_e13p(q, U, d1, d2, c, uv1, m2); }   /* (pack them too) */
                else if (env) { if (s1 > 0) U_ENV2(q, U, d1, d2, c, uv1); else U_ENV(q, U, d2, c); }
                else if (s1 > 0) dc_skin_e13(q, U, d1, d2, c, uv1, m2);
                else dc_skin_e3(q, U, d2, c, m2);
                if ((p2 != 0) & (both ^ 1)) uv_pack(d2, c);
                k->d = d2 + 8 * c;
                if (s1 > 0) { if ((p1 != 0) & (both ^ 1)) uv_pack(d1, c); A.d = d1 + 8 * c; }
                z = row_ends(z, p, c, d2, d1);
            }
        }
        for (uint32_t j = i + 1; j < nb; j++) r += ns[j] >> 26;
        *k->less += 40 * p - (k->vs * RO.g + 12 * RO.u);
        if (s1 > 0) *k1.less += 40 * p - (k1.vs * RO.g + 12 * RO.u);
        ne += p; nt += p - 2 * RO.ne;
        ST(dc_skin_stats.skrow += 2 * p);
        i = nb;
        break;
    }
    if (!parts | (uint32_t)(i < nb)) break;
    parts--; done += i; i = 0; had = 1; uset = 0;                  /* (uset: U is the part's before) */
    part = (const dc_nm1_part_t *)((const uint32_t *)part + part->words);
    ns = (const uint32_t *)(part + 1); nb = nall = part->nb; r = (const dc_nm1_ev_t *)(dc_nm1_verts(part, 0) + part->nu);
    }
    if (s1 > 0) { if (S.nq > 0.0f) ta_far_z(k1.less, S.nq * S.zf); gs_pvr_vu_two_end(&A, k, c1 >> 24 ? 3 : 1); }
    if (i < nb) again = 0;
    if (!ne) gs_pvr_vu_cancel();
    if (!(done += i)) return 0;
    if (ne) {
        const uint32_t *const e = k->d - 8;
        uint32_t *const f = dc_vu1n_fb_last;
        k->last = k->d - 8; k->pre = 3; k->nput += ne; k->ntri += nt;
        far_to(k->d, ne, c2 >> 24);
        f[0] = p2 ? e[4] & 0xFFFF0000u : e[4]; f[1] = e[5]; f[2] = fu(((const f32a *)e)[3] * S.zi); f[3] = 0; f[4] = e[6] >> 17 & 127; f[5] = e[6] >> 9 & 127; f[6] = e[6] >> 1 & 127; f[7] = a2;
        f[8] = f[9] = f[10] = f[11] = 0;
        dc_vu1n_fb_g = f; dc_vu1n_fb_n = 1;
        dc_vu1_ta_sopen = 1;
    }
    v->tpc = cont;
    kept = (uint32_t)again;                                       /* (cut at MOST: skin_all asks for the rest at once) */
    dc_skin_mesh = 2;
    ST(dc_skin_stats.skruns += 2; dc_skin_stats.skbatches += 2 * done; dc_skin_stats.skverts += 2 * ne; dc_skin_stats.sktwo++; dc_skin_stats.skbig += ne > 184);
    return done;                                                  /* (more than nb: the next parts' too) */
no:
    again = 0;
    ST(dc_strip_stats.r_state++);
    return 0;
}
NI uint32_t skin_all(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_ev_t *rec) {
    uint32_t c = 0;
    do {
        const uint32_t n = (again = 0, (fam & (DC_STRIP_ENV | DC_STRIP_TWO) ? skin_two : skin_run)(v, fam, ns + c, nb - c, set, rec));
        if ((S.r->cull != PVR_CULLING_SMALL) | uv_on) {
            if (dc_vu1_ta_sopen) gs_pvr_vu_shut();
            gs_pvr_vu_cull(PVR_CULLING_SMALL);
            if (uv_on) { gs_pvr_vu_uv16(3.0e38f, 0.0f); uv_on = 0; }
        }
        for (uint32_t i = 0; i < n && c + i < nb; i++) rec += ns[c + i] >> 26;   /* (n may count the next parts') */
        c += n;
        if (!n) break;                                                /* (refused: the program draws the next one) */
    } while (__builtin_expect((again != 0) & (uint32_t)(c < nb), 0));
    return c;
}
uint32_t dc_skin_run(dc_vu1_t *v, const uint32_t fam, const uint32_t *ns, const uint32_t nb, const uint32_t set, const dc_nm1_ev_t *rec, const uint32_t top[2], const dc_nm1_part_t *const p) {
    DC_TP_SYNC();
    mine(1);
    part = p; uset = 0;
    const uint32_t c = skin_all(v, fam, ns, nb, set, rec);
    mine(0);
    if (c) {
        const float *const g = v->mem[506].f;
        v->tops = top[(c - 1) & 1];
        if (dc_vu1_noted || (fam & DC_STRIP_SKNC)) return c;
        v->vf[16][0] = g[0]; v->vf[16][1] = g[1]; v->vf[16][2] = g[2]; v->vf[16][3] = g[3];
        v->vi[6] = 506; v->vi[7] = v->tops & 0xFFFF; v->i = 255.0f;
    }
    return c;
}
#endif
void dc_strip_report(void) {
    const dc_strip_stats_t *const s = &dc_strip_stats;
    printf("strips: runs %lu, batches %lu, vertices %lu, entries %lu; not drawn: outside %lu, small %lu, behind %lu; turned away %lu; near plane %lu; room made %lu; ended by: no room %lu, state %lu, "
           "rows %lu (back faces %lu, environment %lu), depth fit / alpha %lu, near %lu, far %lu; first layers without a second %lu; state draws nothing %lu\n", (unsigned long)s->runs, (unsigned long)s->batches,
           (unsigned long)s->verts, (unsigned long)s->entries, (unsigned long)s->out, (unsigned long)s->small, (unsigned long)s->behind,
           (unsigned long)s->away, (unsigned long)s->near, (unsigned long)s->room, (unsigned long)s->r_room, (unsigned long)s->r_state, (unsigned long)s->r_rows, (unsigned long)s->r_cull, (unsigned long)s->r_env, (unsigned long)s->r_done,
           (unsigned long)s->r_near, (unsigned long)s->r_far, (unsigned long)s->half, (unsigned long)s->undrawn);
    printf("lit strips: runs %lu, batches %lu, vertices %lu, of them coloured without lights %lu; meshes drawn in rows %lu\n", (unsigned long)s->lruns, (unsigned long)s->lbatches, (unsigned long)s->lverts, (unsigned long)s->lflat, (unsigned long)s->rowm);
    printf("skinned: runs %lu, batches %lu, vertices %lu, near plane / window %lu\n", (unsigned long)dc_skin_stats.skruns, (unsigned long)dc_skin_stats.skbatches, (unsigned long)dc_skin_stats.skverts, (unsigned long)dc_skin_stats.sksome);
    printf("skinned: two-layer slices %lu (over 184 entries: %lu), entries in one row %lu, parts with kept light %lu, without lights %lu, entries turned away %lu, parts outside %lu (vertices %lu)\n", (unsigned long)dc_skin_stats.sktwo, (unsigned long)dc_skin_stats.skbig, (unsigned long)dc_skin_stats.skrow, (unsigned long)dc_skin_stats.skkept, (unsigned long)dc_skin_stats.skflat, (unsigned long)dc_skin_stats.skaway, (unsigned long)dc_skin_stats.skoff, (unsigned long)dc_skin_stats.skoffv);
#ifndef DC_NOSTATS
    printf("two passes: queues of 1 to %u:", DC_TP_MAX); for (uint32_t i = 1; i <= DC_TP_MAX; i++) printf(" %lu", (unsigned long)dc_tp_stats.len[i]);
    static const char *const why[10] = { "no depth range", "far limit", "near plane", "depth line", "room", "first of its list", "depth fit", "state / rows / orthographic", "alpha", "reads" };
    printf("; not kept:"); for (int i = 0; i < 10; i++) printf(" %s %lu%s", why[i], (unsigned long)dc_tp_stats.no[i], i < 9 ? "," : "\n");
    printf("two passes: run by (address runs meshes):"); for (int i = 0; i < 16 && dc_tp_stats.by[i].n; i++) printf(" %lx %lu %lu", (unsigned long)dc_tp_stats.by[i].pc, (unsigned long)dc_tp_stats.by[i].n, (unsigned long)dc_tp_stats.by[i].m);
    printf("\n");
#endif
#ifndef DC_NOSTATS
    printf("small rings: flat %lu, one by one %lu\n", (unsigned long)rings_n, (unsigned long)rings_no);
#endif
    if (dc_quad_report) dc_quad_report();
}
