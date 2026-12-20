/* kdiff sw: the w test inside dc_sd_p2_PIv / Pv (sd_sh4.s SD_P2V iv 1) against sd_prelit's C w pass (dc_sd.c:
 * w = ((k0 x + k1 y) + k2 z + k3) * K[28], inside = K[33] < w && w < K[34] for every vertex).  Per batch: the flag ==
 * the C decision; vertex 0 outside: out and h[] untouched; every w inside: out and h[] == KDIFF_REF's kernel; a later
 * vertex outside: nothing written beyond the n records.  Windows: wide, random, a bound equal to one vertex's w (the
 * compares are strict), w = 0 (|w| < FMIN vertices), huge / infinite / NaN positions. */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct { const float *K; const uint32_t *pos, *uv; void *out; uint32_t n; const uint32_t *col; uint32_t pad[2]; float h[8]; } p2_t;
uint32_t dc_sd_p2_PIv(p2_t *a); uint32_t dc_sd_p2_Pv(p2_t *a); void old_dc_sd_p2_PIv(p2_t *a); void old_dc_sd_p2_Pv(p2_t *a);
typedef void (*kfo)(p2_t *); typedef uint32_t (*kfn)(p2_t *);
static const kfo fo[2] = { old_dc_sd_p2_Pv, old_dc_sd_p2_PIv }; static const kfn fn[2] = { dc_sd_p2_Pv, dc_sd_p2_PIv };
static const char *const fname[2] = { "Pv", "PIv" };
static uint32_t rs = 0x2468ACE1;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 70
#define OW (NMAX * 8 + 32)
static float K[44] __attribute__((aligned(32)));
static uint32_t posb[NMAX * 3 + 9], uvb[NMAX * 2 + 9], col[NMAX + 8];
static uint32_t o1[OW] __attribute__((aligned(32))), o2[OW] __attribute__((aligned(32)));
static p2_t A __attribute__((aligned(8))), B __attribute__((aligned(8)));
static float wc[NMAX];
static int n_in, n_v0, n_late, n_edge;
/* sd_prelit's w (dc_sd.c: KMVP(3, j) = 13 + 2 j) */
static __attribute__((noinline)) float wof(const uint32_t *p) {
    const float *P = (const float *)p;
    return (((K[13] * P[0] + K[15] * P[1]) + K[17] * P[2]) + K[19]) * K[28];
}
static void setup(int u16, int n, int mode) {
    for (int i = 0; i < 44; i++) K[i] = rf(mode == 3 ? 1e20f : 3.0f);
    K[0] = 1.0f / 4096.0f; { uint32_t m = 0x7F7FFFFFu; memcpy(&K[1], &m, 4); } K[2] = (mode == 2) ? 0.5f : 7.88860905e-31f; K[3] = 0;
    if (mode == 2) { K[13] = K[15] = K[17] = 0; K[19] = (rnd() & 1) ? 0.0f : rf(1e-6f); }
    K[39] = 255.0f; K[40] = 16.0f; K[41] = 7.88860905e-31f; K[42] = 2147483648.0f;
    const int off = rnd() & 1;
    for (int i = 0; i < n * 3 + 9; i++) { float f = rf(mode == 3 ? 1e15f : 30.0f); memcpy(&posb[i], &f, 4); }
    if (mode == 5) for (int k = 0; k < 2; k++) {          /* an infinite / NaN / huge coordinate somewhere */
        static const uint32_t sp[6] = { 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x00000001u };
        posb[rnd() % (n * 3 + 1)] = sp[rnd() % 6];
    }
    for (int i = 0; i < n * 2 + 9; i++) { if (u16) uvb[i] = rnd(); else { float f = rf(8.0f); memcpy(&uvb[i], &f, 4); } }
    for (int i = 0; i < n + 8; i++) col[i] = rnd();
    memset(o1, 0x5A, sizeof o1); memset(o2, 0x5A, sizeof o2);
    A.K = K; A.pos = posb + off; A.uv = uvb + (u16 ? 0 : off); A.out = o1 + 16; A.n = n; A.col = col + off; A.pad[0] = A.pad[1] = 0;
    for (int i = 0; i < 8; i++) A.h[i] = rf(100.0f);
    A.h[6] = (rnd() & 1) ? 1.0f : -1.0f;
    /* the window */
    K[28] = (rnd() & 3) ? rf(2.0f) : 1.0f;
    for (int i = 0; i < n; i++) wc[i] = wof(A.pos + 3 * i);
    float lo = wc[0], hi = wc[0];
    for (int i = 1; i < n; i++) { if (wc[i] < lo) lo = wc[i]; if (wc[i] > hi) hi = wc[i]; }
    switch (mode == 1 ? 1 + (int)(rnd() % 3) : mode == 2 ? (int)(rnd() % 2) * 4 : 0) {
    case 0: K[33] = lo - 1.0f - (lo < 0 ? -lo : lo) * 0.01f; K[34] = hi + 1.0f + (hi < 0 ? -hi : hi) * 0.01f; break;   /* wide */
    case 1: K[33] = rf(60.0f); K[34] = K[33] + (rf(100.0f) + 100.0f); break;                                       /* random */
    case 2: K[33] = wc[rnd() % n]; K[34] = hi + 1.0f + (hi < 0 ? -hi : hi) * 0.01f; n_edge++; break;                 /* w == the low bound */
    case 3: K[33] = lo - 1.0f - (lo < 0 ? -lo : lo) * 0.01f; K[34] = wc[rnd() % n]; n_edge++; break;                 /* w == the high bound */
    case 4: K[33] = (rnd() & 1) ? 0.0f : -0.0f; K[34] = 1.0f; break;                                                /* 0 < w fails on w = +-0 */
    }
    B = A; B.out = o2 + 16;
}
static int run(int u16, int n, int mode) {
    setup(u16, n, mode);
    uint32_t in = 1, in0;
    for (int i = 0; i < n; i++) in &= (uint32_t)(K[33] < wc[i]) & (uint32_t)(wc[i] < K[34]);
    in0 = (uint32_t)(K[33] < wc[0]) & (uint32_t)(wc[0] < K[34]);
    const p2_t B0 = B;
    fo[u16](&A);
    const uint32_t r = fn[u16](&B);
    int bad = 0;
    if (r != in) bad |= 1;
    if (in) { n_in++; bad |= (memcmp(o1, o2, sizeof o1) != 0) << 1 | (memcmp(A.h, B.h, sizeof A.h) != 0) << 2; }
    else if (!in0) {
        n_v0++;
        for (unsigned i = 0; i < OW; i++) if (o2[i] != 0x5A5A5A5Au) bad |= 8;
        if (memcmp(&B0, &B, sizeof B)) bad |= 16;
    } else {
        n_late++;
        for (unsigned i = 0; i < OW; i++) if ((i < 16 || i >= 16 + 8u * (unsigned)n) && o2[i] != 0x5A5A5A5Au) bad |= 32;
    }
    if (memcmp(&B0, &B, 32)) bad |= 64;
    return bad;
}
static uint64_t bencho(kfo f, int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { p2_t a = A; a.n = n; f(&a); }
    return timer_ns_gettime64() - t0;
}
static uint32_t bsum;
static uint64_t benchn(kfn f, int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { p2_t a = A; a.n = n; bsum += f(&a); }
    return timer_ns_gettime64() - t0;
}
/* the C w pass of dc_sd.c at KDIFF_REF (what the kernels' test replaces for a drawn batch) */
static __attribute__((noinline)) uint32_t wpass(const float *P, uint32_t n, float *wa) {
    const float k0 = K[13], k1 = K[15], k2 = K[17], k3 = K[19], s26w = K[28], g3 = K[33], h3 = K[34];
    uint32_t in = 1, i = 0;
    for (; i + 2 <= n; i += 2, P += 6) {
        const float w0 = (((k0 * P[0] + k1 * P[1]) + k2 * P[2]) + k3) * s26w;
        const float w1 = (((k0 * P[3] + k1 * P[4]) + k2 * P[5]) + k3) * s26w;
        wa[i] = w0; wa[i + 1] = w1;
        in &= (uint32_t)(g3 < w0) & (uint32_t)(w0 < h3) & (uint32_t)(g3 < w1) & (uint32_t)(w1 < h3);
    }
    if (i < n) {
        const float w0 = (((k0 * P[0] + k1 * P[1]) + k2 * P[2]) + k3) * s26w;
        wa[i] = w0; in &= (uint32_t)(g3 < w0) & (uint32_t)(w0 < h3);
    }
    return in;
}
static uint64_t benchw(int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) bsum += wpass((const float *)A.pos, (uint32_t)n, wc);
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game */
    int bad = 0, tot = 0;
    for (int u16 = 0; u16 < 2; u16++) for (int mode = 0; mode < 6; mode++) for (int k = 0; k < 1000; k++) {
        const int n = (k < 60) ? 1 + k % 4 : 1 + (int)(rnd() % 64);
        const int r = run(u16, n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH %s mode %d n %d what %d\n", fname[u16], mode, n, r); bad++; }
    }
    printf("KDIFF: sd_p2 w test (Pv PIv) %d batches, %d mismatching (every w inside %d, vertex 0 outside %d, a later one %d; bound == a w %d); fpscr %08x\n",
           tot, bad, n_in, n_v0, n_late, n_edge, (unsigned)__builtin_sh_get_fpscr());
    for (int v = 0; v < 2; v++) {
        do setup(v, 36, 0); while (!wpass((const float *)A.pos, 36, wc));
        uint64_t a36 = bencho(fo[v], 36, 1000), a6 = bencho(fo[v], 6, 1000), b36 = benchn(fn[v], 36, 1000), b6 = benchn(fn[v], 6, 1000);
        uint64_t w36 = benchw(36, 1000), w6 = benchw(6, 1000);
        printf("KDIFF: %s ns/vertex old %u + w pass %u, new %u | per call old %u + %u, new %u\n", fname[v], (unsigned)((a36 - a6) / (30 * 1000)),
               (unsigned)((w36 - w6) / (30 * 1000)), (unsigned)((b36 - b6) / (30 * 1000)),
               (unsigned)((a6 * 6 - a36) / (5 * 1000)), (unsigned)((w6 * 6 - w36) / (5 * 1000)), (unsigned)((b6 * 6 - b36) / (5 * 1000)));
        K[33] = 1e30f;              /* vertex 0 outside: the early return */
        uint64_t e = benchn(fn[v], 36, 1000);
        printf("KDIFF: %s vertex 0 outside: %u ns per call\n", fname[v], (unsigned)(e / 1000));
    }
    printf("KDIFF: done (%u)\n", (unsigned)bsum);
    return 0;
}
