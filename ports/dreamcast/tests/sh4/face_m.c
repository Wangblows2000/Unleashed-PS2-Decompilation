/* dc_strip_sh4.c dc_face_m against dc_face.h's C: sh tests/sh4/face_m.sh.  The same answers but where the two sides are within 2^-16 of each other; no byte written past the last batch */
#include <stdint.h>
#include <math.h>
#include "dc_face.h"
static void ch(int c) { register int r4 __asm__("r4") = c; __asm__ __volatile__("trapa #0" : : "r"(r4) : "memory"); }
static void str(const char *s) { while (*s) ch(*s++); }
static void dec(uint32_t v) { if (v > 9) dec(v / 10); ch('0' + v % 10); }
static uint32_t rs = 0x12345678u;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
static float fr(float a, float b) { return a + (b - a) * (float)(rnd() >> 8) * 0x1p-24f; }
static dc_nnmesh_pk_t P[70] __attribute__((aligned(32)));
static int8_t N[5 * 70 + 8];
static dc_face_t A __attribute__((aligned(32))), C __attribute__((aligned(32)));
int main(void) {
    uint32_t bad = 0, all = 0, yes = 0, close = 0;
    __builtin_sh_set_fpscr((__builtin_sh_get_fpscr() & ~3u) | 1u | 1u << 18);
    for (uint32_t k = 0; k < 2000; k++) {
        const uint32_t nb = 1 + rnd() % 64; const float far = rnd() & 1 ? 1.0e5f : rnd() & 1 ? 2.0e6f : 3.0e4f;
        C.x = A.x = fr(-far, far); C.y = A.y = fr(-far, far); C.z = A.z = fr(-far, far); C.e = A.e = fr(0, 100);
        for (uint32_t i = 0; i < 70; i++) {
            P[i].ns = rnd(); P[i].r = (uint16_t)(rnd() >> (16 + rnd() % 10)); P[i].rs = rnd(); P[i].z = rnd();
            for (int j = 0; j < 3; j++) P[i].q[j] = (uint16_t)rnd(), N[5 * i + j] = (int8_t)(rnd() % 255 - 127);
            N[5 * i + 3] = (int8_t)(rnd() % 7 ? rnd() % 60 : 127); N[5 * i + 4] = (int8_t)(rnd() % 7 ? rnd() % 40 : 127);
        }
        for (uint32_t i = 0; i < DC_FACE_MAX; i++) A.m[i] = C.m[i] = 0x55;
        dc_face_m(&A, N, P->q, nb); dc_face_c(&C, N, P->q, nb);
        for (uint32_t i = 0; i < DC_FACE_MAX; i++) {
            if (i < nb) { all++; yes += C.m[i]; }
            if (A.m[i] == C.m[i]) continue;
            const float x = (float)P[i].q[0] - A.x, y = (float)P[i].q[1] - A.y, z = (float)P[i].q[2] - A.z, l = sqrtf((x * x + y * y) + z * z), K = ((float)N[5 * i + 3] + 0.125f) * l;
            const float a = (((float)N[5 * i] * x + (float)N[5 * i + 1] * y) + ((float)N[5 * i + 2] * z - (float)N[5 * i + 4] * (float)P[i].r)) - A.e;
            if (i < nb && A.m[i] < 2 && fabsf(a - K) < 127.0f * l * 0x1p-16f) { close++; continue; }
            if (bad++ < 5) { str("FACE_M case "); dec(k); str(" batch "); dec(i); str(" of "); dec(nb); str("\n"); }
        }
    }
    str("FACE_M "); str(bad ? "FAIL " : "PASS "); dec(all); str(" batches, turned away "); dec(yes); str(", rounded another way "); dec(close); ch('\n');
    { register int r4 __asm__("r4") = bad != 0; __asm__ __volatile__("trapa #1" : : "r"(r4)); }
    return 0;
}
