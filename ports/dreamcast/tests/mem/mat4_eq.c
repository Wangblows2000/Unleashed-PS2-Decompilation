/* Matrix4_Multiply in SH-4 assembly (src/platform/dc_mat4.c) against its C form (tests/asm_c/mat4_ref.c, which
 * th-gamefast (m4) compares with the translated original), on the SH-4: random matrices (mixed magnitudes, +-0, inf, NaN,
 * denormals), unaligned addresses, dst = a, = b, overlapping either; compared: 1 KiB of memory around the matrices,
 * vf10 (the one VU0 register that is kept, dc_mat4.c), v0, and that FPSCR, fr12-15 and the XF bank come back (memfast_probe.s). FPSCR 0x00040001 (game threads)
 * and 0. Every NaN equals every NaN (Flycast passes the host's payload on; the SH-4 has one). Three wrong versions of
 * the inputs must be seen (the harness' own check). Then the cycles of both, hot.
 * Run: OUT=build-mem/run_mat4 tools/run_flycast.sh build-mem/mat4_eq.elf 3000 "MAT4_EQ DONE" */
#include <kos.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <dc/perfctr.h>
float dc_vu0_vf[32][4] __attribute__((aligned(32))), dc_vu0_acc[4] __attribute__((aligned(16)));
#include "../asm_c/mat4_ref.c"
uint32_t __wrap_Matrix4_Multiply(uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_005184C0(uint32_t, uint32_t, uint32_t);
void memfast_probe(void *fn, const uint32_t *in, uint32_t *out);
static uint32_t seed = 1;
static uint32_t rnd(void) { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed * 0x9E3779B1u; }
static uint32_t val(void) {
    static const uint32_t sp[] = {0, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7F800001u, 1u, 0x807FFFFFu, 0x7F7FFFFFu};
    const uint32_t h = rnd(), k = rnd() >> 24;
    if (k < 6) return sp[k & 7];
    if (k < 90) return (h & 0x807FFFFFu) | ((0x60u + ((h >> 8) & 0x3F)) << 23);
    return (h & 0x807FFFFFu) | ((0x70u + ((h >> 8) & 0x1F)) << 23);
}
#define N 256
static uint32_t mem[3][N] __attribute__((aligned(32))), vf[3][128], ac[3][4], in[36], out[2][34];
static int same(const uint32_t *a, const uint32_t *b, int n) {
    for (int i = 0; i < n; i++)
        if (a[i] != b[i] && !((a[i] & 0x7FFFFFFFu) > 0x7F800000u && (b[i] & 0x7FFFFFFFu) > 0x7F800000u)) return 0;
    return 1;
}
static uint32_t work[N] __attribute__((aligned(32)));
static int one(int bad) {   /* bad: 1-3 = a wrong input for the second run */
    const uint32_t m = rnd(), w = (uint32_t)work;
    uint32_t a = w + 64 + 64 * (m & 3) + ((m >> 2) & 15), b = w + 64 + 64 * ((m >> 6) & 3) + ((m >> 8) & 15), d;
    switch ((m >> 12) & 7) {
    case 0: d = a; break;
    case 1: d = b; break;
    case 2: d = a + 16 * ((m >> 15) & 3); break;
    case 3: d = b + 16 * ((m >> 15) & 3); break;
    case 4: d = b - 16 * ((m >> 15) & 3); break;
    default: d = w + 512 + 64 * ((m >> 15) & 3) + ((m >> 17) & 15);
    }
    for (int i = 0; i < N; i++) mem[2][i] = val();
    for (int i = 0; i < 128; i++) vf[2][i] = rnd();
    for (int i = 0; i < 4; i++) ac[2][i] = rnd();
    for (int i = 4; i < 36; i++) in[i] = rnd() & 0x7F7FFFFFu;
    in[3] = m >> 31 ? 0x00040001u : 0;
    for (int v = 0; v < 2; v++) {
        memcpy(work, mem[2], sizeof work); memcpy(dc_vu0_vf, vf[2], sizeof vf[2]); memcpy(dc_vu0_acc, ac[2], 16);
        in[0] = d; in[1] = a; in[2] = b;
        if (v && bad == 1) in[2] = b + 16;
        if (v && bad == 2) work[(b - w) / 4 / 4 * 4 + 7] ^= 0x00000100u;
        if (v && bad == 3) in[0] = d + 16;
        memfast_probe(v ? (m & 0x100000 ? (void *)__wrap_Matrix4_Multiply : (void *)__wrap_func_005184C0) : (void *)mat4_ref, in, out[v]);
        memcpy(mem[v], work, sizeof work); memcpy(vf[v], dc_vu0_vf, sizeof vf[v]); memcpy(ac[v], dc_vu0_acc, 16);
    }
    return same(mem[0], mem[1], N) && same(vf[0] + 40, vf[1] + 40, 4) && out[0][1] == out[1][1] &&
           out[1][0] == in[3] && !memcmp(out[1] + 14, in + 16, 16) && !memcmp(out[1] + 18, in + 20, 64);
}
int main(void) {
    long bad = 0, seen[4] = {0};
    for (long i = 0; i < 200000; i++)
        if (!one(0) && bad++ < 5) printf("MAT4 mismatch, case %ld\n", i);
    for (int k = 1; k < 4; k++) for (int i = 0; i < 200; i++) seen[k] += !one(k);
    for (int i = 0; i < N; i++) ((float *)work)[i] = 1.0f + i * 0.01f;
    uint32_t w = (uint32_t)work; uint64_t t[3];
    for (int v = 0; v < 2; v++) {
        t[0] = perf_cntr_timer_ns();
        for (int i = 0; i < 100000; i++) (v ? __wrap_Matrix4_Multiply : mat4_ref)(w + 128, w, w + 64);
        t[1 + v] = perf_cntr_timer_ns() - t[0];
    }
    printf("MAT4 200000 products, %ld mismatches; wrong inputs seen %ld %ld %ld of 200; C %lu, asm %lu cycles a call\n", bad,
           seen[1], seen[2], seen[3], (unsigned long)(t[1] / 500000), (unsigned long)(t[2] / 500000));
    printf("MAT4_EQ DONE %ld\n", bad + (seen[1] < 190) + (seen[2] < 100) + (seen[3] < 190));
    return 0;
}
