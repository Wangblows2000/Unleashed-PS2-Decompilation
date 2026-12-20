/* differential test: KDIFF_REF's vs the work tree's vu1n_p3kv_S on random batches (FMIN > |N| vertices, zero / huge /
 * NaN normals, colours beyond both clamps, l <= 0) */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct __attribute__((aligned(8))) { const float *A, *B; float N[3], P[3]; } skrec_t;
typedef struct { const float *K; const float *nrm; void *out; uint32_t n, a3; } p3_t;
int vu1n_p3kv_S(p3_t *a); int old_vu1n_p3kv_S(p3_t *a);
static uint32_t rs = 0x1BADB002;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 40
static float K3[38] __attribute__((aligned(32)));
static skrec_t rec[NMAX + 2];
static uint32_t o1[NMAX * 8 + 32] __attribute__((aligned(32))), o2[NMAX * 8 + 32] __attribute__((aligned(32)));
static p3_t A, B;
static int nrare;
static void setup(int n, int mode) {
    const float ls = mode == 3 ? 1e25f : 1.5f, cs = mode == 3 ? 1e25f : (rnd() & 1) ? 300.0f : 40.0f;
    for (int i = 6; i < 22; i++) K3[i] = rf(ls);
    for (int i = 22; i < 38; i++) K3[i] = rf(cs);
    if (rnd() & 1) for (int i = 22; i < 38; i++) if (K3[i] < 0) K3[i] = -K3[i];
    K3[0] = 1.0f / 4096.0f; K3[1] = (rnd() & 3) ? 255.0f : (rnd() & 1) ? 128.0f : 300.5f; K3[2] = 128.0f;
    K3[3] = (mode == 1) ? 0.5f : 1.17549435e-38f; { uint32_t m = 0x7F7FFFFFu; memcpy(&K3[4], &m, 4); } K3[5] = 0.0f;
    memset(rec, 0x11, sizeof rec);
    for (int i = 0; i < NMAX + 2; i++) for (int k = 0; k < 3; k++) {
        rec[i].N[k] = rf(mode == 3 ? 1e19f : mode == 1 ? 0.6f : 1.5f); rec[i].P[k] = rf(1e30f);
    }
    if (mode == 2) for (int i = 0; i < n; i++) if (!(rnd() & 3)) {
        const int w = rnd() % 5; uint32_t u = w == 3 ? 0x7FC00000u : w == 4 ? 0xFF800000u : w == 2 ? (rnd() & 0x807FFFFFu) : 0;
        if (w == 1) { rec[i + 1].N[0] = rec[i + 1].N[1] = rec[i + 1].N[2] = rf(1e-20f); }
        else for (int k = 0; k < 3; k++) if (w == 0 || w == 2 || (rnd() & 1)) memcpy(&rec[i + 1].N[k], &u, 4);
    }
    for (int i = 0; i < n; i++) {
        const float *N = rec[i + 1].N; const float s = N[0] * N[0] + N[1] * N[1] + N[2] * N[2];
        if (__builtin_sqrtf(s < 0 ? -s : s) < K3[3]) nrare++;
    }
    memset(o1, 0x5A, sizeof o1); memset(o2, 0x5A, sizeof o2);
    A.K = K3; A.nrm = rec[1].N; A.out = o1 + 16 + 6; A.n = n; A.a3 = rnd() & ((mode == 4) ? ~0u : 255u);
    B = A; B.out = o2 + 16 + 6;
}
static int run(int n, int mode) {
    setup(n, mode);
    const int ra = old_vu1n_p3kv_S(&A), rb = vu1n_p3kv_S(&B);
    return (memcmp(o1, o2, sizeof o1) != 0) | (ra != rb) << 1;
}
static uint64_t bench(int (*f)(p3_t *), int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { p3_t a = A; a.n = n; f(&a); }
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game: flycast charges a block's first 3 memory ops 5 cycles with it (2 without) */
    int bad = 0, tot = 0;
    for (int mode = 0; mode < 5; mode++) for (int k = 0; k < 1200; k++) {
        const int n = (k < 60) ? 1 + k % 4 : 1 + (int)(rnd() % 38);
        const int r = run(n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH mode %d n %d what %d\n", mode, n, r); bad++; }
    }
    printf("KDIFF: p3kv_S %d batches, %d mismatching (FMIN > |N| vertices %d); fpscr %08x\n", tot, bad, nrare, (unsigned)__builtin_sh_get_fpscr());
    setup(36, 0);
    uint64_t a36 = bench(old_vu1n_p3kv_S, 36, 2000), a6 = bench(old_vu1n_p3kv_S, 6, 2000), b36 = bench(vu1n_p3kv_S, 36, 2000), b6 = bench(vu1n_p3kv_S, 6, 2000);
    printf("KDIFF: p3kv_S ns/vertex old %u new %u | per call old %u new %u\n", (unsigned)((a36 - a6) / (30 * 2000)), (unsigned)((b36 - b6) / (30 * 2000)),
           (unsigned)((a6 * 6 - a36) / (5 * 2000)), (unsigned)((b6 * 6 - b36) / (5 * 2000)));
    printf("KDIFF: done\n");
    return 0;
}
