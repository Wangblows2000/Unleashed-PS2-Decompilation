#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct { const float *K; const uint32_t *pos, *uv; void *out; uint32_t n; const uint32_t *col; uint32_t pad[2]; float h[8]; } p2_t;
void dc_sd_p2_PIv(p2_t *a); void dc_sd_p2_Pv(p2_t *a); void old_dc_sd_p2_PIv(p2_t *a); void old_dc_sd_p2_Pv(p2_t *a);
void dc_sd_p2_PI(p2_t *a); void dc_sd_p2_P(p2_t *a); void old_dc_sd_p2_PI(p2_t *a); void old_dc_sd_p2_P(p2_t *a);
typedef void (*kfn)(p2_t *);
static const kfn fo[4] = { old_dc_sd_p2_Pv, old_dc_sd_p2_PIv, old_dc_sd_p2_P, old_dc_sd_p2_PI }, fn[4] = { dc_sd_p2_Pv, dc_sd_p2_PIv, dc_sd_p2_P, dc_sd_p2_PI };
static const char *const fname[4] = { "Pv", "PIv", "P", "PI" };
static uint32_t rs = 0x13579BDF;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 70
static float K[44] __attribute__((aligned(32)));
static uint32_t posb[NMAX * 3 + 9], uvb[NMAX * 2 + 9], col[NMAX + 8];
static uint32_t o1[NMAX * 12 + 32] __attribute__((aligned(32))), o2[NMAX * 12 + 32] __attribute__((aligned(32)));
static p2_t A __attribute__((aligned(8))), B __attribute__((aligned(8)));
static int nrare;
static void setup(int u16, int n, int mode) {
    for (int i = 0; i < 44; i++) K[i] = rf(mode == 3 ? 1e20f : 3.0f);
    K[0] = 1.0f / 4096.0f; { uint32_t m = 0x7F7FFFFFu; memcpy(&K[1], &m, 4); } K[2] = (mode == 1 || mode == 2) ? 0.5f : 7.88860905e-31f; K[3] = 0;
    if (mode == 2) { K[13] = K[15] = K[17] = 0; K[19] = (rnd() & 1) ? 0.0f : rf(1e-6f); }
    if (mode == 4) { K[37] = rf(3000.0f); K[38] = rf(300.0f); }
    K[39] = 255.0f; K[40] = 16.0f; K[41] = 7.88860905e-31f; K[42] = 2147483648.0f;
    K[28] = 0.0f; K[33] = -1.0f; K[34] = 1.0f;      /* the compact kernels' w test (kdiff_sw.c): w = clip.w * 0 is inside */
    const int off = rnd() & 1;
    for (int i = 0; i < n * 3 + 9; i++) { float f = rf(mode == 3 ? 1e15f : 30.0f); memcpy(&posb[i], &f, 4); }
    for (int i = 0; i < n * 2 + 9; i++) { if (u16) uvb[i] = rnd(); else { float f = rf(8.0f); memcpy(&uvb[i], &f, 4); } }
    for (int i = 0; i < n + 8; i++) col[i] = rnd();
    memset(o1, 0x5A, sizeof o1); memset(o2, 0x5A, sizeof o2);
    A.K = K; A.pos = posb + off; A.uv = uvb + (u16 ? 0 : off); A.out = o1 + 16; A.n = n; A.col = col + off; A.pad[0] = A.pad[1] = 0;
    for (int i = 0; i < 8; i++) A.h[i] = rf(100.0f);
    A.h[6] = (rnd() & 1) ? 1.0f : -1.0f;
    B = A; B.out = o2 + 16;
}
static int run(int gif, int u16, int n, int mode) {      /* gif: the 48-byte GIF vertices (dc_sd_p2_PI / P), else the compact records */
    setup(u16, n, mode);
    fo[gif * 2 + u16](&A); fn[gif * 2 + u16](&B);
    for (int i = 0; i < n; i++) if ((o1[16 + (gif ? 12 * i + 2 : 8 * i + 1)] & 0x7FFFFFFFu) == 0x7F7FFFFFu) nrare++;
    return (memcmp(o1, o2, sizeof o1) != 0) | (memcmp(A.h, B.h, sizeof A.h) != 0) << 2;
}
static uint64_t bench(kfn f, int n, int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) { p2_t a = A; a.n = n; f(&a); }
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game: flycast charges a block's first 3 memory ops 5 cycles with it (2 without) */
    int bad = 0, tot = 0;
    for (int gif = 0; gif < 2; gif++) for (int u16 = 0; u16 < 2; u16++) for (int mode = 0; mode < 5; mode++) for (int k = 0; k < 600; k++) {
        const int n = (k < 40) ? 1 + k % 4 : 1 + (int)(rnd() % 64);
        const int r = run(gif, u16, n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH %s mode %d n %d what %d\n", fname[gif * 2 + u16], mode, n, r); bad++; }
    }
    printf("KDIFF: sd_p2 (Pv PIv P PI) %d batches, %d mismatching (|w| < FMIN vertices %d); fpscr %08x\n", tot, bad, nrare, (unsigned)__builtin_sh_get_fpscr());
    for (int v = 0; v < 4; v++) {
        setup(v & 1, 36, 0);
        uint64_t a36 = bench(fo[v], 36, 1000), a6 = bench(fo[v], 6, 1000), b36 = bench(fn[v], 36, 1000), b6 = bench(fn[v], 6, 1000);
        printf("KDIFF: %s ns/vertex old %u new %u | per call old %u new %u\n", fname[v], (unsigned)((a36 - a6) / (30 * 1000)), (unsigned)((b36 - b6) / (30 * 1000)),
               (unsigned)((a6 * 6 - a36) / (5 * 1000)), (unsigned)((b6 * 6 - b36) / (5 * 1000)));
    }
    printf("KDIFF: done\n");
    return 0;
}
