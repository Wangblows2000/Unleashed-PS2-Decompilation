/* differential test: old (HEAD) vs new vu1n_p2_S2 / vu1n_p2_S1 on random batches (guard |w| < FMIN, guard-band exits) */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct __attribute__((aligned(8))) { const float *A, *B; float N[3], P[3]; } skrec_t;
typedef struct { const float *K; const void *in; skrec_t *rec; void *out; uint32_t n; const float *M; uint32_t pad[2]; float h[8]; } p2_t;
int vu1n_p2_S2(p2_t *a); int vu1n_p2_S1(p2_t *a); int old_vu1n_p2_S2(p2_t *a); int old_vu1n_p2_S1(p2_t *a);
static uint32_t rs = 0x2468ACE1;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 40
static float K[44] __attribute__((aligned(32)));
static float bones[16][16] __attribute__((aligned(32)));
static float in[NMAX * 12 + 16] __attribute__((aligned(32)));
static skrec_t r1[NMAX + 2], r2[NMAX + 2];
static uint32_t o1[NMAX * 8 + 32] __attribute__((aligned(32))), o2[NMAX * 8 + 32] __attribute__((aligned(32)));
static p2_t A __attribute__((aligned(8))), B __attribute__((aligned(8)));
static int nfail, nrare;
static void setup(int two, int n, int mode) {
    for (int i = 0; i < 44; i++) K[i] = rf(mode == 3 ? 1e20f : 3.0f);
    K[0] = 1.0f / 4096.0f; { uint32_t m = 0x7F7FFFFFu; memcpy(&K[1], &m, 4); } K[2] = (mode == 1 || mode == 2) ? 0.5f : 7.88860905e-31f; K[3] = 0;
    if (mode == 2) { K[13] = K[15] = K[17] = 0; K[19] = (rnd() & 1) ? 0.0f : rf(1e-6f); }
    K[33] = (mode == 4) ? rf(4.0f) : -1e30f; K[34] = (mode == 4) ? 8.0f + rf(4.0f) : 1e30f;
    K[39] = 255.0f; K[40] = 16.0f; K[41] = 7.88860905e-31f; K[42] = 2147483648.0f;
    for (int b = 0; b < 16; b++) for (int i = 0; i < 16; i++) bones[b][i] = rf((i >= 12) ? 50.0f : 1.2f);
    for (int i = 0; i < n * 12 + 16; i++) in[i] = rf(mode == 3 ? 1e15f : 30.0f);
    for (int i = 0; i < n; i++) { in[i * 12 + 3] = (rnd() & 3) ? rf(1.0f) * 0.5f + 0.5f : (float)(rnd() & 1); }
    memset(r1, 0x11, sizeof r1); memset(o1, 0x5A, sizeof o1);
    for (int i = 0; i < n; i++) { r1[i + 1].A = bones[rnd() & 15]; r1[i + 1].B = two ? bones[rnd() & 15] : r1[i + 1].A; }
    memcpy(r2, r1, sizeof r1); memcpy(o2, o1, sizeof o1);
    A.K = K; A.in = in; A.rec = r1 + 1; A.out = o1 + 16; A.n = n; A.M = K + 4; A.pad[0] = A.pad[1] = 0;
    for (int i = 0; i < 8; i++) A.h[i] = rf(100.0f);
    A.h[6] = (rnd() & 1) ? 1.0f : -1.0f;
    B = A; B.rec = r2 + 1; B.out = o2 + 16;
}
static int run(int two, int n, int mode) {
    setup(two, n, mode);
    const int ra = two ? old_vu1n_p2_S2(&A) : old_vu1n_p2_S1(&A), rb = two ? vu1n_p2_S2(&B) : vu1n_p2_S1(&B);
    if (ra != rb) return 8;
    if (ra) { nfail++; return memcmp(A.h, B.h, sizeof A.h) ? 4 : 0; }
    for (int i = 0; i < n; i++) { uint32_t q; memcpy(&q, (uint32_t *)A.out + 8 * i + 1, 4); if ((q & 0x7FFFFFFFu) == 0x7F7FFFFFu) nrare++; }
    return (memcmp(o1, o2, sizeof o1) != 0) | (memcmp(r1, r2, sizeof r1) != 0) << 1 | (memcmp(A.h, B.h, sizeof A.h) != 0) << 2;
}
static uint64_t bench(int (*f)(p2_t *), int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { p2_t a = A; a.n = n; f(&a); }
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game: flycast charges a block's first 3 memory ops 5 cycles with it (2 without) */
    int bad = 0, tot = 0;
    for (int two = 0; two < 2; two++) for (int mode = 0; mode < 5; mode++) for (int k = 0; k < 500; k++) {
        const int n = 1 + (int)(rnd() % 36);
        const int r = run(two, n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH S%d mode %d n %d what %d\n", two + 1, mode, n, r); bad++; }
    }
    printf("KDIFF: p2s %d batches, %d mismatching (guard-band exits %d, |w| < FMIN vertices %d); fpscr %08x\n", tot, bad, nfail, nrare, (unsigned)__builtin_sh_get_fpscr());
    for (int two = 0; two < 2; two++) {
        setup(two, 36, 0);
        int (*fo)(p2_t *) = two ? old_vu1n_p2_S2 : old_vu1n_p2_S1, (*fn)(p2_t *) = two ? vu1n_p2_S2 : vu1n_p2_S1;
        uint64_t a36 = bench(fo, 36, 1000), a6 = bench(fo, 6, 1000), b36 = bench(fn, 36, 1000), b6 = bench(fn, 6, 1000);
        printf("KDIFF: S%d ns/vertex old %u new %u | per call old %u new %u\n", two + 1, (unsigned)((a36 - a6) / (30 * 1000)), (unsigned)((b36 - b6) / (30 * 1000)),
               (unsigned)((a6 * 6 - a36) / (5 * 1000)), (unsigned)((b6 * 6 - b36) / (5 * 1000)));
    }
    printf("KDIFF: done\n");
    return 0;
}
