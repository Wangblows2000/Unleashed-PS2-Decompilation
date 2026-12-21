/* differential test: KDIFF_REF's vs the work tree's dc_sd_ncf_PI on random batches (|w| < FMIN, Q <= ZMIN, both scans).
 * The work tree's kernel also writes the last vertex's GIF words and k's scan (NCFEND): compared with what
 * dc_vu1_native2.c computed from the outputs before (ref_end below, run on the reference kernel's frame). */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct {
    const float *KP; const uint32_t *pos, *uv; uint32_t *d; uint32_t n; const uint32_t *col; void *in; float maxf;
    float i12, fmin, fa, fb, zmin, ub, ua, vb, va, ofx, kx, ofy, ky, f16;
    uint32_t c4080, cmd, m80, mff, cm, co, fogmask, zlo, zhi;
    float q, X, Y, Z, S, T;
    uint32_t amin, npos; float qlo, qhi;
    uint32_t *g; uint32_t w27; uint32_t *k; uint32_t *kalt;
} ncf_t;
void dc_sd_ncf_PI(ncf_t *a); void old_dc_sd_ncf_PI(ncf_t *a);
void dc_sd_ncf_PI0(ncf_t *a);         /* fogmask 0: everything but a->pos (the last F word, left to the caller) */
static uint32_t rs = 0x0F1E2D3C;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 40
static float KP[16] __attribute__((aligned(32)));
static uint32_t posb[NMAX * 3 + 9], uvb[NMAX + 9], col[NMAX + 8];
static uint32_t d1[NMAX * 8 + 32] __attribute__((aligned(32))), d2[NMAX * 8 + 32] __attribute__((aligned(32)));
static uint32_t i1[NMAX * 12 + 32] __attribute__((aligned(32))), i2[NMAX * 12 + 32] __attribute__((aligned(32)));
static ncf_t A __attribute__((aligned(32))), B __attribute__((aligned(32)));
static uint32_t g1[16], g2[16], k1[64], k2[64], ka1[8], ka2[8];
static int nfogless;
static uint32_t ftoi16(float x) { float y = x * 16.0f; int32_t t; __asm__("ftrc %1,fpul\n\tsts fpul,%0" : "=r"(t) : "f"(y) : "fpul"); return (uint32_t)t; }
static uint32_t f2u(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
/* what dc_vu1n_sd_ncf wrote from the reference kernel's frame (fog: a->pos is the F word; uv the colour word): only for
 * a KDIFF_REF before a1214288 (-DKDIFF_NCF_PRE_END); since then both kernels write g / k / kalt (NCFEND) */
static __attribute__((unused)) void ref_end(const ncf_t *a) {
    const uint32_t fw = (uint32_t)(uintptr_t)a->pos, cw = (uint32_t)(uintptr_t)a->uv;
    uint32_t *const g = a->g, *const k = a->k;
    k[24] = a->npos; k[30] = a->amin;
    uint32_t *const kq = a->npos ? k + 20 : a->kalt;
    kq[0] = f2u(a->qlo); kq[1] = f2u((float)(int32_t)(((a->zlo >> 4) & 0xFFFFFF) >> 1) * 2.0f);
    kq[2] = f2u(a->qhi); kq[3] = f2u((float)(int32_t)(((a->zhi >> 4) & 0xFFFFFF) >> 1) * 2.0f);
    g[0] = f2u(a->S); g[1] = f2u(a->T); g[2] = f2u(a->q); g[3] = a->w27;
    g[4] = cw & 255; g[5] = (cw >> 8) & 255; g[6] = (cw >> 16) & 255; g[7] = cw >> 24;
    g[8] = ftoi16(a->X); g[9] = ftoi16(a->Y); g[10] = ftoi16(a->Z); g[11] = fw;
}
static void setup(int n, int mode) {
    for (int i = 0; i < 16; i++) KP[i] = rf(mode == 3 ? 1e25f : 4.0f);
    if (mode == 2) { KP[9] = KP[11] = KP[13] = 0; KP[15] = (rnd() & 1) ? 0.0f : rf(1e-6f); }
    if (mode == 4) { KP[9] = KP[11] = KP[13] = 0; KP[15] = (rnd() & 1) ? rf(1e12f) : 1.0f + rf(0.5f); }
    const int off = rnd() & 1;
    for (int i = 0; i < n * 3 + 9; i++) { float f = rf(mode == 3 ? 1e12f : 100.0f); memcpy(&posb[i], &f, 4); }
    for (int i = 0; i < n + 9; i++) uvb[i] = rnd();
    for (int i = 0; i < n + 8; i++) col[i] = (mode & 1) ? rnd() : (rnd() | 0xC0000000u);
    memset(d1, 0x5A, sizeof d1); memset(d2, 0x5A, sizeof d2); memset(i1, 0xA5, sizeof i1); memset(i2, 0xA5, sizeof i2);
    memset(&A, 0, sizeof A);
    A.KP = KP; A.pos = posb + off; A.uv = uvb + off; A.d = d1 + 16; A.n = n; A.col = col + off; A.in = i1 + 16;
    { uint32_t m = 0x7F7FFFFFu; memcpy(&A.maxf, &m, 4); }
    A.i12 = 1.0f / 4096.0f; A.fmin = (mode == 1 || mode == 2) ? 1e-3f : 7.88860905e-31f; A.fa = rf(300.0f); A.fb = rf(300.0f); A.zmin = 1e-8f;
    A.ub = rf(1.0f); A.ua = rf(2.0f); A.vb = rf(1.0f); A.va = rf(2.0f); A.ofx = rf(2048.0f); A.kx = rf(1.0f); A.ofy = rf(2048.0f); A.ky = rf(1.0f);
    A.f16 = 16.0f; A.c4080 = 4080; A.cmd = 0xE0000000u; A.m80 = 0x80808080u; A.mff = 0x00FF00FFu;
    if (rnd() & 1) { A.cm = ~0u; A.co = rnd() & 0x00010101u; } else { A.cm = 0x00FFFFFFu; A.co = rnd() & 0xFF010101u; }
    A.fogmask = (rnd() & 1) ? 0xFF000000u : 0; A.zlo = rnd(); A.zhi = rnd();
    for (int i = 0; i < 16; i++) g1[i] = g2[i] = rnd();
    for (int i = 0; i < 64; i++) k1[i] = k2[i] = rnd();
    for (int i = 0; i < 8; i++) ka1[i] = ka2[i] = rnd();
    A.g = g1; A.w27 = rnd(); A.k = k1; A.kalt = ka1;
    B = A; B.d = d2 + 16; B.in = i2 + 16; B.g = g2; B.k = k2; B.kalt = ka2;
}
static int run(int n, int mode) {
    setup(n, mode);
    old_dc_sd_ncf_PI(&A);
#ifdef KDIFF_NCF_PRE_END          /* KDIFF_REF before a1214288: its kernel left g / k / kalt to the glue */
    ref_end(&A);
#endif
    if (A.fogmask) dc_sd_ncf_PI(&B); else { nfogless++; dc_sd_ncf_PI0(&B); }
    B.d = A.d; B.in = A.in; B.g = A.g; B.k = A.k; B.kalt = A.kalt;
    B.uv = A.uv; B.npos = A.npos; B.qlo = A.qlo; B.qhi = A.qhi;   /* no longer written (in g / k / kalt instead) */
    return (memcmp(d1, d2, sizeof d1) != 0) | (memcmp(i1, i2, sizeof i1) != 0) << 1 | (memcmp(&A, &B, sizeof A) != 0) << 2
           | ((memcmp(g1, g2, sizeof g1) != 0) | (memcmp(k1, k2, sizeof k1) != 0) | (memcmp(ka1, ka2, sizeof ka1) != 0)) << 3;
}
static uint64_t bench(void (*f)(ncf_t *), int n, int reps) {
    static ncf_t a __attribute__((aligned(32)));
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { a = A; a.n = n; f(&a); }
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game: flycast charges a block's first 3 memory ops 5 cycles with it (2 without) */
    int bad = 0, tot = 0;
    for (int mode = 0; mode < 5; mode++) for (int k = 0; k < 1200; k++) {
        const int n = 1 + (int)(rnd() % 35);
        const int r = run(n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH mode %d n %d what %d\n", mode, n, r); bad++; }
    }
    printf("KDIFF: ncf %d batches (%d fogmask 0: dc_sd_ncf_PI0), %d mismatching; fpscr %08x\n", tot, nfogless, bad, (unsigned)__builtin_sh_get_fpscr());
    setup(35, 4); KP[15] = 1.25f;                     /* the common path: Q = 0.8 for every vertex */
    uint64_t a35 = bench(old_dc_sd_ncf_PI, 35, 2000), a5 = bench(old_dc_sd_ncf_PI, 5, 2000), b35 = bench(dc_sd_ncf_PI, 35, 2000), b5 = bench(dc_sd_ncf_PI, 5, 2000);
    printf("KDIFF: ncf PI ns/vertex old %u new %u | per call old %u new %u\n", (unsigned)((a35 - a5) / (30 * 2000)), (unsigned)((b35 - b5) / (30 * 2000)),
           (unsigned)((a5 * 7 - a35) / (6 * 2000)), (unsigned)((b5 * 7 - b35) / (6 * 2000)));
    {   /* small batches (the game's strips are short): ns per call, the frame copy of bench() taken off */
        static ncf_t c __attribute__((aligned(32)));
        uint64_t t0 = timer_ns_gettime64();
        for (int i = 0; i < 4000; i++) { c = A; c.n = 3; __asm__ volatile("" : : "r"(&c) : "memory"); }
        const uint64_t cp = timer_ns_gettime64() - t0;
        for (int n = 3; n <= 6; n++)
            printf("KDIFF: ncf PI n %d ns/call old %u new %u fogless %u\n", n, (unsigned)((bench(old_dc_sd_ncf_PI, n, 4000) - cp) / 4000),
                   (unsigned)((bench(dc_sd_ncf_PI, n, 4000) - cp) / 4000), (unsigned)((bench(dc_sd_ncf_PI0, n, 4000) - cp) / 4000));
    }
    printf("KDIFF: done\n");
    return 0;
}
