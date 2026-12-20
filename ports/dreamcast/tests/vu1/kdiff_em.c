/* differential test: dc_em_k3_I / dc_em_k3_F (native_sh4.s) vs the C vertex loop of dc_vu1_native2.c em_batch (k3, ITOF12 / float normals;
 * the loop and its helpers copied below) on random batches: |w| < FMIN, w / x / y outside the guard band, fog and
 * colours beyond both clamps, l <= 0, huge / infinite / NaN positions */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
typedef union { float f[4]; uint32_t u[4]; } dc_vq_t;
typedef struct {
    float cs; const dc_vq_t *in; dc_vq_t *out; uint32_t n; const float *vf, *e; float *hist; int32_t tcc; uint32_t a3;
    uint32_t scratch[5]; float q; uint32_t pad; float k[20];
} dc_em_t;
uint32_t dc_em_k3_I(dc_em_t *a); uint32_t dc_em_k3_F(dc_em_t *a);
#define AI static inline __attribute__((always_inline))
#define FMIN_N 1.17549435e-38f
#define VU_MAXF_BITS 0x7F7FFFFFu
AI uint32_t fbits(float f) { uint32_t u; __asm__("flds %1,fpul\n\tsts fpul,%0" : "=r"(u) : "f"(f) : "fpul"); return u; }
AI float ubits(uint32_t u) { float f; __asm__("lds %1,fpul\n\tfsts fpul,%0" : "=f"(f) : "r"(u) : "fpul"); return f; }
AI int32_t ftrc_i(float x) { int32_t r; __asm__("ftrc %1,fpul\n\tsts fpul,%0" : "=r"(r) : "f"(x) : "fpul"); return r; }
AI uint32_t fge(float a, float b) {
    uint32_t r, t;
    __asm__("fcmp/gt %3,%2\n\tmovt %0\n\tfcmp/eq %3,%2\n\tmovt %1\n\tor %1,%0" : "=&r"(r), "=&r"(t) : "f"(a), "f"(b) : "t");
    return r;
}
AI uint32_t msk(uint32_t c) { uint32_t m = -c; __asm__("" : "+r"(m)); return m; }
AI float itof12u(uint32_t u) { return (float)(int32_t)u * 0.000244140625f; }
AI float vmax0b(float a) { return ubits(fbits(a) & msk(a > 0.0f)); }
AI float rcpb(float b) {
    const uint32_t t = msk(fabsf(b) < FMIN_N), r = fbits(1.0f / b);
    return ubits((r & ~t) | (((fbits(b) & 0x80000000u) | VU_MAXF_BITS) & t));
}
AI uint32_t ftoi0c(float r, float cap, int32_t tcap) {
    const int32_t t = (int32_t)((uint32_t)tcap ^ (((uint32_t)ftrc_i(r) ^ (uint32_t)tcap) & msk(r < cap)));
    return (uint32_t)(t & ~(t >> 31));
}
AI uint32_t ftoi4f(float x) {
    int32_t t = ftrc_i(x * 16.0f);
    t &= ~(t >> 31);
    const int32_t d = t - 4080;
    return (uint32_t)(t - (d & ~(d >> 31)));
}
AI float vu_ftoi16(float x) { float y = x * 16.0f, r; __asm__("ftrc %1,fpul\n\tfsts fpul,%0" : "=f"(r) : "f"(y) : "fpul"); return r; }
AI float l3(const float *k, int i, const float x, const float y, const float z) {      /* lane i of a matrix in VF order */
    float a = k[i] * x; float b = k[4 + i] * y; a = a + b; b = k[8 + i] * z; a = a + b; return a + k[12 + i];
}
/* em_batch's loop (k3) on the kernel's inputs; the same outputs */
AI uint32_t refv(dc_em_t *e, const int itofn) {
    const float *M = e->vf, *L = e->vf + 16, *C = e->vf + 32, *E = e->e, *k = e->k;
    const float s0 = k[0], s1 = k[1], s2 = k[2], s3 = k[3], g3 = k[4], h3 = k[5], o0 = k[6], o1 = k[7], o2 = k[8];
    const float g0 = k[9], h0 = k[10], g1 = k[11], h1 = k[12], fb = k[16], fa = k[17], capc = k[18];
    float a0 = e->hist[0], a1 = e->hist[1], a2 = e->hist[2], b0 = e->hist[4], b1 = e->hist[5], b2 = e->hist[6];
    float cs = e->cs, q = 0.0f, *h = e->hist;
    uint32_t rx = 0, wo = 0;
    const dc_vq_t *in = e->in; dc_vq_t *o = e->out;
    for (uint32_t i = 0; i < e->n; i++, in += 3, o += 3) {
        const float x = in[0].f[0], y = in[0].f[1], z = in[0].f[2];
        const float c0 = l3(M, 0, x, y, z), c1 = l3(M, 1, x, y, z), c2 = l3(M, 2, x, y, z), c3 = l3(M, 3, x, y, z);
        q = rcpb(c3);
        const float t0 = c0 * s0, t1 = c1 * s1, t2 = c2 * s2, t3 = c3 * s3;
        const float sx = t0 * q + o0, sy = t1 * q + o1, sz = t2 * q + o2;
        wo |= ((g3 < t3) & (t3 < h3)) ^ 1u;
        rx |= ((g0 < sx) & (sx < h0) & (g1 < sy) & (sy < h1)) ^ 1u;
        const float nx = itofn ? itof12u(in[1].u[0]) : in[1].f[0], ny = itofn ? itof12u(in[1].u[1]) : in[1].f[1];
        const float nz = itofn ? itof12u(in[1].u[2]) : in[1].f[2];
        const float l0 = vmax0b(l3(L, 0, nx, ny, nz)), l1 = vmax0b(l3(L, 1, nx, ny, nz)), l2 = vmax0b(l3(L, 2, nx, ny, nz));
        const float r = l3(C, 0, l0, l1, l2), g = l3(C, 1, l0, l1, l2), b = l3(C, 2, l0, l1, l2);
        o[1].u[0] = ftoi0c(r, capc, e->tcc); o[1].u[1] = ftoi0c(g, capc, e->tcc); o[1].u[2] = ftoi0c(b, capc, e->tcc); o[1].u[3] = e->a3;
        const float u0 = l3(E, 0, nx, ny, nz), u1 = l3(E, 1, nx, ny, nz), u2 = l3(E, 2, nx, ny, nz), u3 = l3(E, 3, nx, ny, nz);
        o[0].f[0] = u0 * q; o[0].f[1] = u1 * q; o[0].f[2] = u2 * q; o[0].f[3] = u3;
        cs = -cs;
        const float d0 = a0 - b0, d1 = a1 - b1, e0 = sx - b0, e1 = sy - b1;
        float tz = d0 * e1; tz = tz - e0 * d1;
        o[2].f[0] = vu_ftoi16(sx); o[2].f[1] = vu_ftoi16(sy); o[2].f[2] = vu_ftoi16(sz);
        o[2].u[3] = ftoi4f(fa + fb * q) | fge(tz * cs, k[14]) << 15;      /* em_batch: FMIN_N; here also 0 / 0.5 (the == half of fge) */
        b0 = a0; b1 = a1; b2 = a2; a0 = sx; a1 = sy; a2 = sz;
        h -= 4; h[0] = sx; h[1] = sy; h[2] = sz; h[3] = t3;     /* the kernel's pair store: z and the register beside it */
    }
    (void)b2;
    e->q = q; e->cs = cs;
    return wo | rx << 1;
}
static __attribute__((noinline)) uint32_t ref_I(dc_em_t *e) { return refv(e, 1); }
static __attribute__((noinline)) uint32_t ref_F(dc_em_t *e) { return refv(e, 0); }
static uint32_t rs = 0x600DF00D;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 26
static float vf[48] __attribute__((aligned(32))), E[16] __attribute__((aligned(32)));
static dc_vq_t in[3 * NMAX + 3] __attribute__((aligned(32)));
static dc_vq_t o1[3 * NMAX + 8] __attribute__((aligned(32))), o2[3 * NMAX + 8] __attribute__((aligned(32)));
static float h1[4 * (NMAX + 2) + 8] __attribute__((aligned(8))), h2[4 * (NMAX + 2) + 8] __attribute__((aligned(8)));
static dc_em_t A __attribute__((aligned(8))), B __attribute__((aligned(8)));
static int nflag[4], nrare;
static void setup(int itof, int n, int mode) {
    const float ms = mode == 3 ? 1e22f : 3.0f;
    for (int i = 0; i < 16; i++) vf[i] = rf(ms);
    if (mode == 1) { vf[3] = vf[7] = vf[11] = 0; vf[15] = (rnd() & 1) ? 0.0f : rf(1e-37f); }      /* w = 0 / tiny */
    for (int i = 16; i < 32; i++) vf[i] = rf(1.5f);
    for (int i = 32; i < 48; i++) vf[i] = rf((rnd() & 1) ? 300.0f : 30.0f);
    for (int i = 0; i < 16; i++) E[i] = rf(mode == 3 ? 1e20f : 2.0f);
    for (int i = 0; i < 3 * NMAX + 3; i++) for (int k = 0; k < 4; k++) in[i].u[k] = rnd();
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < 3; k++) { in[3 * i].f[k] = rf(mode == 3 ? 1e18f : 30.0f); in[3 * i + 1].u[k] = (uint32_t)((int32_t)rnd() >> ((mode == 3) ? 2 : 18));
            if (!itof) in[3 * i + 1].f[k] = rf(mode == 3 ? 1e18f : 1.5f); }
        if (mode == 4 && !(rnd() & 3)) in[3 * i + (itof ? 0 : (rnd() & 1))].u[rnd() % 3] = (rnd() & 1) ? 0x7FC00000u : (rnd() & 1) ? 0x7F800000u : 0xFF800000u;
    }
    memset(o1, 0x5A, sizeof o1); memset(o2, 0x5A, sizeof o2); memset(h1, 0x33, sizeof h1); memset(h2, 0x33, sizeof h2);
    float *hb = h1 + 4 * NMAX + 4;
    for (int i = 0; i < 8; i++) hb[i] = rf(2000.0f);
    memcpy(h2, h1, sizeof h1);
    memset(&A, 0, sizeof A);
    A.cs = (rnd() & 1) ? 1.0f : -1.0f; A.in = in; A.out = o1 + 2; A.n = n; A.vf = vf; A.e = E; A.hist = hb;
    const float cap = (rnd() & 3) ? 255.0f : 128.0f, wide = (mode == 2) ? 1.0f : 1e6f;
    A.tcc = (int32_t)cap; A.a3 = rnd() & 255;
    const float kk[20] = { rf(300.0f), rf(300.0f), rf(1e4f), rf(2.0f), -30.0f * wide, 30.0f * wide, 2048.0f + rf(100.0f), 2048.0f + rf(100.0f),
                           rf(1e5f), 2048.0f - 600.0f * wide, 2048.0f + 600.0f * wide, 2048.0f - 500.0f * wide, 2048.0f + 500.0f * wide,
                           0.000244140625f, FMIN_N, 16.0f, rf(400.0f), rf(300.0f), cap, 0.0f };
    memcpy(A.k, kk, sizeof kk);
    if (mode == 1) A.k[14] = (rnd() & 1) ? 0.5f : 0.0f;           /* the backface threshold (fge: > and ==) */
    B = A; B.out = o2 + 2; B.hist = h2 + 4 * NMAX + 4;
}
static int run(int itof, int n, int mode) {
    setup(itof, n, mode);
    const uint32_t ra = itof ? ref_I(&A) : ref_F(&A), rb = itof ? dc_em_k3_I(&B) : dc_em_k3_F(&B);
    nflag[ra & 3]++;
    if ((fbits(A.q) & 0x7FFFFFFFu) == VU_MAXF_BITS) nrare++;
    return (memcmp(o1, o2, sizeof o1) != 0) | (memcmp(h1, h2, sizeof h1) != 0) << 1 | (ra != rb) << 2
         | (fbits(A.q) != fbits(B.q) || fbits(A.cs) != fbits(B.cs)) << 3;
}
static uint64_t bench(uint32_t (*f)(dc_em_t *), int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { dc_em_t a __attribute__((aligned(8))) = A; a.n = n; f(&a); }
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game */
    int bad = 0, tot = 0;
    for (int itof = 0; itof < 2; itof++) for (int mode = 0; mode < 5; mode++) for (int k = 0; k < 1200; k++) {
        const int n = (k < 60) ? 1 + k % 4 : 1 + (int)(rnd() % NMAX);
        const int r = run(itof, n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH %c mode %d n %d what %d\n", itof ? 'I' : 'F', mode, n, r); bad++; }
    }
    printf("KDIFF: em %d batches, %d mismatching (flags 0/w/xy/both %d %d %d %d, last |w| < FMIN %d); fpscr %08x\n", tot, bad,
           nflag[0], nflag[1], nflag[2], nflag[3], nrare, (unsigned)__builtin_sh_get_fpscr());
    for (int itof = 0; itof < 2; itof++) {
        setup(itof, 26, 0);
        uint32_t (*fr)(dc_em_t *) = itof ? ref_I : ref_F, (*fa)(dc_em_t *) = itof ? dc_em_k3_I : dc_em_k3_F;
        uint64_t a26 = bench(fr, 26, 2000), a6 = bench(fr, 6, 2000), b26 = bench(fa, 26, 2000), b6 = bench(fa, 6, 2000);
        printf("KDIFF: em %c ns/vertex C %u asm %u | per call C %u asm %u\n", itof ? 'I' : 'F', (unsigned)((a26 - a6) / (20 * 2000)), (unsigned)((b26 - b6) / (20 * 2000)),
               (unsigned)((a6 * 13 - a26 * 3) / (10 * 2000)), (unsigned)((b6 * 13 - b26 * 3) / (10 * 2000)));
    }
    printf("KDIFF: done\n");
    return 0;
}
