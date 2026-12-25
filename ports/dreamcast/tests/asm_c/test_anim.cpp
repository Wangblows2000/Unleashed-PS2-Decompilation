/* harness of test_anim.sh */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define FA(a) (*(f32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
extern "C" {
u32 dc_mips_argsp;
int h_ftrc(f32 q) { return q >= 2147483648.0f ? 0x7FFFFFFF : q < -2147483648.0f ? -0x7FFFFFFF - 1 : (int)q; }
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
void orig_0054F640(u32, u32, u32), func_0054F640(u32, u32, u32);
void *mips_resolve(u32) { puts("computed call"); abort(); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
void mips_trap_insn(const char *, const char *) { puts("trap"); }
void mips_bad_jump(const char *, u32) { puts("jump"); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * s; }
int main(int, char **av) {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    const u32 A = HEAP + 0x1000, B = A + 0x200, C = A + 0x400, D = A + 0x800, N = atoi(av[1]);
    long bad = 0; static u32 q[3][0x400];
    for (u32 i = 0; i < N; i++) {
        for (int j = 0; j < 0x1000; j += 4) M32(A + j) = rnd() % 32 ? fw(rf(2)) : (rnd() & 1) << 31;
        static const u32 at[3] = {D, D, C}; const u32 d = at[rnd() % 3];
        memcpy(q[0], PT(A), 0x1000);
        for (int s = 0; s < 2; s++) {
            memcpy(PT(A), q[0], 0x1000);
            (s ? func_0054F640 : orig_0054F640)(d, B, C);
            memcpy(q[1 + s], PT(A), 0x1000);
        }
        if (memcmp(q[1], q[2], 0x1000) && !bad++) {
            printf("run %u:\n", i);
            for (int j = 0, c = 0; j < 0x400 && c < 6; j++) if (q[1][j] != q[2][j]) { printf("  +%x: %08x %08x\n", 4 * j, q[1][j], q[2][j]); c++; }
        }
    }
    printf("test_anim: 54F640 %u runs, %ld mismatches\n", N, bad);
    return bad != 0;
}
