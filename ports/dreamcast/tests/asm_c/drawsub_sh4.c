/* On the SH-4 (Flycast): the assembly kernels of src/platform/dc_drawsub.c (ds_node, ds_mul) against the steps they
 * replace (ds_trans + ds_quat + ds_scale, and Matrix4_Multiply's element formula in C), bit for bit, on random matrices
 * with signed zeros, denormals, huge values and Inf; d == s included. Then the time of each. The replaced steps are
 * checked against the translation on the host (test_drawsub.sh).
 *   sh tests/asm_c/drawsub_sh4.sh      (kos-cc + tools/run_flycast.sh; prints DRAWSUB_SH4 PASS / FAIL) */
#include <kos.h>
#include <stdio.h>
#include "../../src/platform/dc_drawsub.c"
float dc_vu0_vf[32][4], dc_vu0_acc[4];
uint32_t func_0051DE70(uint32_t a) { return a; }
uint32_t func_0051E0E0(uint32_t a) { return a; }
uint32_t func_00518AB0(uint32_t a, uint32_t b) { return a + b; }
uint32_t func_0051A470(uint32_t a, uint32_t b) { return a + b; }
float func_00516C70(uint32_t a) { return (float)a; }
uint32_t func_005165D0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, float f) { return a + b + c + d + e + (uint32_t)f; }
uint32_t Matrix4_Multiply(uint32_t a, uint32_t b, uint32_t c) { return a + b + c; }
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static uint32_t rbits(void) {
    union { float f; uint32_t u; } v;
    switch (rnd() % 48) {
    case 0: return 0; case 1: return 0x80000000u; case 2: return rnd() & 0x807FFFFFu; case 3: return 0x7E000000u | (rnd() & 0x80FFFFFFu);
    case 4: return 0x7F800000u | (rnd() & 0x80000000u); case 5: return 0x3F800000u;
    default: v.f = ((float)(int)(rnd() % 20001) - 10000.0f) / (float)(1 + rnd() % 997); return v.u;
    }
}
static int nan_(uint32_t u) { return (u & 0x7FFFFFFFu) > 0x7F800000u; }
static __attribute__((noinline)) void mul_c(float *D, const float *A, const float *B) {
    for (int j = 0; j < 4; j++) for (int l = 0; l < 4; l++) {
        float a = A[l] * B[4 * j]; a = a + A[4 + l] * B[4 * j + 1]; a = a + A[8 + l] * B[4 * j + 2]; D[4 * j + l] = a + A[12 + l] * B[4 * j + 3];
    }
}
#define U(p) ((uint32_t)(uintptr_t)(p))
int main(void) {
    static uint32_t s[16] __attribute__((aligned(32))), a[16] __attribute__((aligned(32))), b[16] __attribute__((aligned(32))), c[16] __attribute__((aligned(32))), t[12] __attribute__((aligned(32)));
    long bad = 0, n = 0, nans = 0;
    dc_vu0_vf[0][3] = 1.0f;
    for (int i = 0; i < 200000; i++) {
        const int tame = i & 1;   /* a real node: no specials */
        for (int k = 0; k < 16; k++) do s[k] = rbits(); while (tame && (s[k] & 0x7F800000u) > 0x4B000000u);
        for (int k = 0; k < 12; k++) do t[k] = rbits(); while (tame && (t[k] & 0x7F800000u) > 0x4B000000u);
        /* row 3 without denormals: ds_node leaves out the original's * 1.0 there, which only turns a denormal into 0; the
         * SH-4 reads a denormal operand as 0 (FPSCR.DN = 1), Flycast's FADD does not */
        for (int k = 12; k < 15; k++) if (!(s[k] & 0x7F800000u)) s[k] &= 0x80000000u;
        memcpy(a, s, 64);
        ds_trans(U(a), U(a), DS_F32(U(t)), DS_F32(U(t) + 4), DS_F32(U(t) + 8));
        ds_quat(U(a), U(a), U(t) + 16);
        ds_scale(U(a), U(a), DS_F32(U(t) + 32), DS_F32(U(t) + 36), DS_F32(U(t) + 40));
        if (i & 2) { memcpy(b, s, 64); ds_node(U(b), U(b), U(t)); } else ds_node(U(b), U(s), U(t));
        for (int k = 0; k < 16; k++) { n++; if (nan_(a[k]) && nan_(b[k])) nans++; else if (a[k] != b[k] && bad++ < 8) printf("node %d [%d] %08lx %08lx\n", i, k, a[k], b[k]); }
        mul_c((float *)a, (float *)s, (float *)b); dc_ds_mul(U(c), U(s), U(b));
        for (int k = 0; k < 16; k++) { n++; if (nan_(a[k]) && nan_(c[k])) nans++; else if (a[k] != c[k] && bad++ < 8) printf("mul %d [%d] %08lx %08lx\n", i, k, a[k], c[k]); }
    }
    uint64_t t0 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) {
        ds_copy(U(a), U(s));
        ds_trans(U(a), U(a), DS_F32(U(t)), DS_F32(U(t) + 4), DS_F32(U(t) + 8));
        ds_quat(U(a), U(a), U(t) + 16);
        ds_scale(U(a), U(a), DS_F32(U(t) + 32), DS_F32(U(t) + 36), DS_F32(U(t) + 40));
    }
    uint64_t t1 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) ds_node(U(a), U(s), U(t));
    uint64_t t2 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) dc_ds_mul(U(c), U(s), U(b));
    uint64_t t3 = timer_us_gettime64();
    printf("DRAWSUB_SH4 %s: %ld words, %ld mismatches, %ld both NaN; ns a call: steps %lu, ds_node %lu, ds_mul %lu\n", bad ? "FAIL" : "PASS", n, bad, nans,
           (unsigned long)((t1 - t0) / 20), (unsigned long)((t2 - t1) / 20), (unsigned long)((t3 - t2) / 20));
    printf("DRAWSUB_SH4 DONE\n");
    return 0;
}
