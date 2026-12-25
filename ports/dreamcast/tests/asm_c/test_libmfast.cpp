/* Host part of test_libmfast.sh: src/platform/dc_libmfast.c against the translated originals, constants from the original file. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define FA (u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32)
#define Z 0, 0, 0, 0, 0, 0, 0
#define ZF 0, 0, 0, 0, 0, 0
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u8 h_frame[4096] __attribute__((aligned(64)));
f32 func_00679C78 FA; f32 func_00679308 FA; f32 func_00679D70 FA; f32 func_0067B2A0 FA; f32 func_0067B358 FA; u32 func_00680488 FA;
f32 __wrap_func_00679C78(u32, f32, f32), __wrap_func_00679308(f32, f32), __wrap_func_00679D70(u32, f32, f32), __wrap_func_0067B2A0(f32), __wrap_func_0067B358(f32);
u32 __wrap_func_00680488(void);
static long real;
f32 __real_func_00679D70(u32 a, f32 x, f32 y) { real++; return func_00679D70(a, Z, x, y, ZF); }
f32 __real_func_0067B2A0(f32) { return 77.0f; }
f32 __real_func_0067B358(f32) { return 77.0f; }
}
static u64 rs = 88172645463325252ull;
static u32 rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 bf(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static long bad[8];
static void eq(int k, u32 a, u32 b, f32 x, f32 y) { if (a != b && bad[k]++ < 4) printf("case %d x %08x y %08x: %08x / %08x\n", k, fb(x), fb(y), a, b); }
int main(int argc, char **argv) {
    u8 *w = (u8 *)mmap((void *)0x770000, 0xC0000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0);
    if (w != (u8 *)0x770000) return 2;
    FILE *f = fopen(argv[1], "rb"); u8 h[64]; u32 ph[8]; if (!f || fread(h, 1, 64, f) != 64) return 2;
    fseek(f, *(u32 *)(h + 28), SEEK_SET); if (fread(ph, 1, 32, f) != 32) return 2;
    fseek(f, ph[1] + (0x82D000 - ph[2]), SEEK_SET); if (fread((void *)0x82D000, 1, 0x1000, f) != 0x1000) return 2;
    if (*(f32 *)(0x830000 - 0x277C) != 1.0f || *(f32 *)(0x830000 - 0x2674) != 1.0f) return 3;
    const long N = 4000000;
    for (long i = 0; i < N; i++) {
        const u32 e = rnd() % 8 ? 127 - rnd() % 12 : 127 - rnd() % 60;            /* up to 2, more near 1 */
        f32 x = bf((rnd() & 0x807FFFFFu) | e << 23), y = rnd() % 4 ? bf((fb(x) - ((24 + rnd() % 6) << 23)) ^ (rnd() & 0x807FFFFFu)) : 0.0f;
        if (e < 40) y = 0;
        if (!(rnd() % 64)) { static const u32 ed[] = { 0x31FFFFFF, 0x32000000, 0x317FFFFF, 0x31800000, 0x3E999999, 0x3E99999A, 0x3F480000, 0x3F480001, 0x3F2CA13F, 0x3F2CA140, 0x3F490FD8, 0x3F490FD9, 0x3F490FDA, 0x3F490FDB, 0, 0x3F800000 }; x = bf(ed[rnd() % 16] | (rnd() & 0x80000000u)); }
        const u32 iy = rnd() & 1, ty = rnd() & 1 ? 1u : 0xFFFFFFFFu;
        eq(0, fb(func_00679C78(iy, Z, x, y, ZF)), fb(__wrap_func_00679C78(iy, x, y)), x, y);
        eq(1, fb(func_00679308(0, Z, x, y, ZF)), fb(__wrap_func_00679308(x, y)), x, y);
        eq(2, fb(func_00679D70(ty, Z, x, y, ZF)), fb(__wrap_func_00679D70(ty, x, y)), x, y);
        const u32 ax = fb(x) & 0x7FFFFFFF;
        if (ax <= 0x3F490FD8) eq(3, fb(func_0067B2A0(0, Z, x, 0, ZF)), fb(__wrap_func_0067B2A0(x)), x, y); else eq(3, fb(77.0f), fb(__wrap_func_0067B2A0(x)), x, y);
        if (ax <= 0x3F490FDA) eq(4, fb(func_0067B358(0, Z, x, 0, ZF)), fb(__wrap_func_0067B358(x)), x, y); else eq(4, fb(77.0f), fb(__wrap_func_0067B358(x)), x, y);
    }
    *(u32 *)0x77F760 = 0x780000; u64 *s = (u64 *)0x7800A8; *s = 1;
    for (int i = 0; i < 1000000; i++) {
        const u64 b = i % 100 ? *s : (u64)rnd() << 32 | rnd();
        *s = b; const u32 r0 = func_00680488(0, Z, 0, 0, ZF); const u64 s0 = *s;
        *s = b; const u32 r1 = __wrap_func_00680488(); if (r0 != r1 || s0 != *s) bad[5]++;
    }
    long t = 0; for (int k = 0; k < 6; k++) t += bad[k];
    printf("test_libmfast: %ld arguments, %ld left to the original, mismatches sin %ld cos %ld tan %ld sinf %ld tanf %ld rand %ld: %s\n", N, real, bad[0], bad[1], bad[2], bad[3], bad[4], bad[5], t ? "FAIL" : "PASS");
    return t != 0;
}
