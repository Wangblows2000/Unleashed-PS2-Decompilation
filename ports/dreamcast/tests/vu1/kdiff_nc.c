/* differential test: old (HEAD) vs new dc_sd_nc_* kernels on random batches, incl. |w| < FMIN; ns/vertex of each */
#include <kos.h>
#include <arch/timer.h>
#include <arch/mmu.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
typedef struct { const float *K; const uint32_t *pos, *uv; void *out; uint32_t n; const uint32_t *col; void *in; const float *c; float r[8]; } nc_t;
#define D(v) void dc_sd_nc_##v(nc_t *a); void old_dc_sd_nc_##v(nc_t *a);
D(PI) D(P) D(PIv) D(Pv)
static uint32_t rs = 0x1234567;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float s) { return ((int32_t)rnd() / 2147483648.0f) * s; }
#define NMAX 40
static float KP[16] __attribute__((aligned(32))), C[8];
static uint32_t pos[NMAX * 3 + 8], uvb[NMAX * 2 + 8], col[NMAX + 8];
static uint32_t o1[NMAX * 12 + 32], o2[NMAX * 12 + 32], i1[NMAX * 12 + 32], i2[NMAX * 12 + 32];
static int run(int var, int n, int mode) {
    for (int i = 0; i < 16; i++) KP[i] = rf(mode == 1 ? 1e-3f : 4.0f);
    if (mode == 2) { KP[9] = KP[11] = KP[13] = 0; KP[15] = (rnd() & 1) ? 0.0f : rf(1e-6f); }   /* w = k3w: 0 or tiny */
    if (mode == 3) { for (int i = 0; i < 16; i++) KP[i] = rf(1e30f); }
    C[0] = rf(300.0f); C[1] = rf(mode == 3 ? 1e30f : 300.0f); C[2] = 255.0f; C[3] = 16.0f; C[4] = (mode == 4) ? 1.17549435e-38f : 1e-3f; C[5] = 3.4028235e38f;
    C[6] = 1.0f / 4096.0f; { uint32_t w = rnd(); memcpy(&C[7], &w, 4); }
    for (int i = 0; i < n * 3 + 8; i++) { float f = rf(mode == 3 ? 1e30f : 100.0f); memcpy(&pos[i], &f, 4); }
    const int u16 = (var == 0 || var == 2);
    for (int i = 0; i < n * 2 + 8; i++) { if (u16) uvb[i] = rnd(); else { float f = rf(8.0f); memcpy(&uvb[i], &f, 4); } }
    for (int i = 0; i < n + 8; i++) col[i] = rnd();
    memset(o1, 0x5A, sizeof o1); memset(o2, 0x5A, sizeof o2); memset(i1, 0xA5, sizeof i1); memset(i2, 0xA5, sizeof i2);
    nc_t a = { KP, pos, uvb, o1 + 16, n, col, i1 + 16, C, { 0 } }, b = a;
    b.out = o2 + 16; b.in = i2 + 16;
    switch (var) { case 0: old_dc_sd_nc_PI(&a); dc_sd_nc_PI(&b); break; case 1: old_dc_sd_nc_P(&a); dc_sd_nc_P(&b); break;
                   case 2: old_dc_sd_nc_PIv(&a); dc_sd_nc_PIv(&b); break; default: old_dc_sd_nc_Pv(&a); dc_sd_nc_Pv(&b); }
    return (memcmp(o1, o2, sizeof o1) != 0) | (memcmp(i1, i2, sizeof i1) != 0) << 1 | (memcmp(a.r, b.r, sizeof a.r) != 0) << 2;
}
static uint64_t bench(void (*f)(nc_t *), int n, int reps) {
    nc_t a = { KP, pos, uvb, o1 + 16, n, col, i1 + 16, C, { 0 } };
    uint64_t t0 = timer_ns_gettime64();
    for (int i = 0; i < reps; i++) f(&a);
    return timer_ns_gettime64() - t0;
}
int main(void) {
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    mmu_init_basic();               /* MMU on, as in the game: flycast charges a block's first 3 memory ops 5 cycles with it (2 without) */
    static const char *nm[4] = { "PI", "P", "PIv", "Pv" };
    int bad = 0, tot = 0;
    for (int var = 0; var < 4; var++) for (int mode = 0; mode < 5; mode++) for (int k = 0; k < 400; k++) {
        const int n = 1 + (int)(rnd() % 35);
        const int r = run(var, n, mode); tot++;
        if (r) { if (bad < 20) printf("KDIFF: MISMATCH %s mode %d n %d what %d\n", nm[var], mode, n, r); bad++; }
    }
    printf("KDIFF: nc %d batches, %d mismatching\n", tot, bad);
    run(2, 35, 0);
    void (*fo[4])(nc_t *) = { old_dc_sd_nc_PI, old_dc_sd_nc_P, old_dc_sd_nc_PIv, old_dc_sd_nc_Pv };
    void (*fn[4])(nc_t *) = { dc_sd_nc_PI, dc_sd_nc_P, dc_sd_nc_PIv, dc_sd_nc_Pv };
    for (int var = 0; var < 4; var++) {
        run(var, 35, 0);
        uint64_t a35 = bench(fo[var], 35, 2000), a5 = bench(fo[var], 5, 2000), b35 = bench(fn[var], 35, 2000), b5 = bench(fn[var], 5, 2000);
        printf("KDIFF: %s ns/vertex old %u new %u | per call old %u new %u\n", nm[var], (unsigned)((a35 - a5) / (30 * 2000)), (unsigned)((b35 - b5) / (30 * 2000)),
               (unsigned)((a5 * 7 - a35) / (6 * 2000)), (unsigned)((b5 * 7 - b35) / (6 * 2000)));
    }
    printf("KDIFF: done\n");
    return 0;
}
