/* On the SH-4 (Flycast): ds_node2 (dc_node_x) and dc_mat4_x against the products in C with the original's sums: every element within 4e-6 of the sum of
 * its terms' sizes (FTRV's last bits differ); ds_copy bit for bit; d == a, d == b, no palette; the registers and the bank the ABI keeps. Then the times.
 * A swapped product (control) must fail.
 *   sh tests/asm_c/drawsub_sh4.sh      (kos-cc + tools/run_flycast.sh; prints DRAWSUB_SH4 PASS / FAIL) */
#include <kos.h>
#include <stdio.h>
#include <math.h>
#include "../../src/platform/dc_mat4.c"
#include "../../src/platform/dc_drawsub.c"
uint32_t func_0051DE70(uint32_t a) { return a; }
uint32_t func_0051E0E0(uint32_t a) { return a; }
uint32_t func_00518AB0(uint32_t a, uint32_t b) { return a + b; }
uint32_t func_0051A470(uint32_t a, uint32_t b) { return a + b; }
float func_00516C70(uint32_t a) { return (float)a; }
uint32_t func_005165D0(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, float f) { return a + b + c + d + e + (uint32_t)f; }
uint32_t Matrix4_Multiply(uint32_t a, uint32_t b, uint32_t c) { return __wrap_Matrix4_Multiply(a, b, c); }
uint32_t dc_nncull_pic;
void dc_pose_read(uint32_t p) { (void)p; }
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float rf(float m) { return ((float)(int)(rnd() % 200001) - 100000.0f) * (m / 100000.0f); }
#define U(p) ((uint32_t)(uintptr_t)(p))
typedef float M[16] __attribute__((aligned(32)));
static long bad;
static float worst;
static void ref(float *d, const float *a, const float *b, float *z) {
    for (int j = 0; j < 4; j++) for (int i = 0; i < 4; i++) {
        float s = 0, t = 0;
        for (int k = 0; k < 4; k++) { const float p = a[4 * k + i] * b[4 * j + k]; s += p; t += fabsf(p); }
        d[4 * j + i] = s; z[4 * j + i] = t;
    }
}
static int near_(const char *n, int i, const float *g, const float *w, const float *z, int say) {
    int b = 0;
    for (int k = 0; k < 16; k++) {
        const float e = fabsf(g[k] - w[k]) / (z[k] + 1e-20f);
        if (say && e > worst) worst = e;
        if (!(e <= 4e-6f)) { b++; if (say && bad++ < 8) printf("%s %d [%d] %f %f\n", n, i, k, (double)g[k], (double)w[k]); }
    }
    return b;
}
int main(void) {
    static M a, b, c, w, z, l, p, m, w2, z2, t;
    long ctl = 0, n = 0;
    for (int i = 0; i < 20000; i++) {
        for (int k = 0; k < 16; k++) { a[k] = rf(2.0f); m[k] = rf(3.0f); b[k] = rf(4.0f); }
        a[3] = a[7] = a[11] = 0; a[15] = 1; a[12] *= 500; a[13] *= 500; a[14] *= 500;
        ref(w, a, b, z);
        dc_mat4_x(U(c), U(a), U(b)); near_("mul", i, c, w, z, 1);
        if (i < 200) { dc_mat4_x(U(c), U(b), U(a)); ctl += near_("ctl", i, c, w, z, 0); }
        memcpy(c, a, 64); dc_mat4_x(U(c), U(c), U(b)); near_("d=a", i, c, w, z, 1);
        memcpy(c, b, 64); dc_mat4_x(U(c), U(a), U(c)); near_("d=b", i, c, w, z, 1);
        float q = 0; for (int k = 4; k < 8; k++) { t[k] = rf(1.0f); q += t[k] * t[k]; }
        q = 1.0f / sqrtf(q); for (int k = 4; k < 8; k++) t[k] *= q;
        for (int k = 0; k < 3; k++) { t[k] = rf(50.0f); t[8 + k] = rf(2.0f); }
        ds_node(U(w), U(a), U(t));   /* the C form with the original's sums (test_drawsub.sh) */
        for (int j = 0; j < 4; j++) for (int k = 0; k < 4; k++) z[4 * j + k] = 8.0f + (k < 3 && j == 3 ? 1200.0f : 0);
        register float k0 __asm__("fr12"), k1 __asm__("fr15"); __asm__ __volatile__("fmov.s @%2,%0\n fmov.s @%3,%1" : "=f"(k0), "=f"(k1) : "r"(&b[0]), "r"(&b[1]));
        ds_node2(U(c), U(a), U(t), i & 1 ? U(p) : 0, U(m));
        __asm__ __volatile__("" : "+f"(k0), "+f"(k1)); { const float x = k0, y = k1; if (x != b[0] || y != b[1]) if (bad++ < 8) printf("fr12 / fr15 lost\n"); }
        near_("node", i, c, w, z, 1);
        if (i & 1) { ref(w2, w, m, z2); for (int k = 0; k < 16; k++) z2[k] = z2[k] * 4 + 8; near_("palette", i, p, w2, z2, 1); }
        ds_copy(U(l), U(a)); if (memcmp(l, a, 64)) bad++;
        uint32_t f; __asm__("sts fpscr,%0" : "=r"(f)); if (f & 0x380000u) bad++;
        n++;
    }
    if (!ctl) { bad++; printf("control passed\n"); }
    const uint64_t t0 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) __wrap_Matrix4_Multiply(U(c), U(a), U(b));
    const uint64_t t1 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) dc_mat4_x(U(c), U(a), U(b));
    const uint64_t t2 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) { ds_node(U(c), U(a), U(t)); __wrap_Matrix4_Multiply(U(p), U(c), U(m)); }
    const uint64_t t3 = timer_us_gettime64();
    for (int i = 0; i < 20000; i++) ds_node2(U(c), U(a), U(t), U(p), U(m));
    const uint64_t t4 = timer_us_gettime64();
    printf("DRAWSUB_SH4 %s: %ld runs, %ld bad, worst %g of the terms, control %ld; ns a call: product %lu -> %lu, node with palette %lu -> %lu\n", bad ? "FAIL" : "PASS", n, bad, (double)worst, ctl,
           (unsigned long)((t1 - t0) / 20), (unsigned long)((t2 - t1) / 20), (unsigned long)((t3 - t2) / 20), (unsigned long)((t4 - t3) / 20));
    printf("DRAWSUB_SH4 DONE\n");
    return 0;
}
