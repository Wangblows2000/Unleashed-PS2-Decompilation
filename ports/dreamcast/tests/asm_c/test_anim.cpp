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
static u32 lg[256], nl; static u64 cs;
static u32 cr(void) { cs = cs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(cs >> 33); }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static void L(u32 x) { if (nl < 256) lg[nl++] = x; }
extern "C" {
u32 dc_mips_argsp;
int h_ftrc(f32 q) { return q >= 2147483648.0f ? 0x7FFFFFFF : q < -2147483648.0f ? -0x7FFFFFFF - 1 : (int)q; }
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
u32 orig_00542890(u32, u32, u32, u32, u32, u32, u32, u32, FF); void func_00542890(u32, f32);
u32 orig_00545270(u32, u32, u32, u32), func_00545270(u32, u32);
void orig_0054F640(u32, u32, u32), func_0054F640(u32, u32, u32);
/* a listener, recorded: it may move the time, the state and its own list */
static u32 step(u32 l, u32 c, u32 n, u32, u32, u32, u32, u32, f32 dt) { L(l); L(c); L(n); L(fw(dt)); for (u32 k = 8; k < 0x40; k += 4) L(M32(c + k)); if (cr() % 4 == 0) M32(c + 8) = fw(cr() % 100 * 0.1f); return cr(); }
static u32 done(u32 l, u32 c, u32, u32, u32, u32, u32, u32, f32 dt) { L(l); L(c); L(fw(dt)); L(M32(c + 0x78)); if (cr() % 4 == 0) M32(c + 0x78) = cr() % 4; if (cr() % 8 == 0) M32(c + 0x88) = cr() % 4; return cr(); }
void *mips_resolve(u32 a) { L(a); return a < 0x200 ? (void *)step : (void *)done; }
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
    if (mmap(PT(0x819000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    for (u32 a = 0x8198B0; a < 0x8198C0; a += 4) FA(a) = -0.5f;   /* the binary's constants */
    fesetround(FE_TOWARDZERO);
    const u32 A = HEAP + 0x1000, B = A + 0x200, C = A + 0x400, D = A + 0x800, N = atoi(av[1]);
    long bad[3] = {0, 0, 0}, words = 0; static u32 q[3][0x400], l[2][256]; u32 n[2];
    for (u32 i = 0; i < 3 * N; i++) {
        const int k = i % 3; u32 r[2] = {0, 0}, bone = 0; f32 dt = 0;
        for (int j = 0; j < 0x1000; j += 4) M32(A + j) = rnd() % 32 ? fw(rf(2)) : (rnd() & 1) << 31;
        if (k == 0) {   /* control A, binding B, animation C, listeners D */
            M32(A + 0x1C) = rnd() % 16 ? B : 0; M32(B) = rnd() % 16 ? C : 0; FA(C + 0xC) = (rnd() % 64) * 0.125f; FA(A + 8) = rnd() % 4 ? (rnd() % 64) * 0.125f : rf(20);
            FA(A + 0x7C) = rnd() % 2 ? 0.0f : (rnd() % 8) * 0.125f; FA(A + 0x80) = rnd() % 2 ? 0.0f : (rnd() % 8) * 0.125f; FA(A + 0x34) = rnd() % 4 ? 1.0f : rf(4);
            M32(A + 0x38) = rnd() % 5; M32(A + 0x3C) = rnd() % 5; M32(A + 0x40) = rnd() % 2 ? rnd() % 6 : ~0u; M32(A + 0x78) = rnd() % 4; FA(A + 0x74) = rnd() % 4 ? 1.0f : (rnd() % 16) * 0.0625f;
            FA(A + 0x70) = (rnd() % 16) * 0.25f; M32(A + 0x84) = D; M32(A + 0x88) = rnd() % 4;
            for (int j = 0; j < 4; j++) { M32(D + 4 * j) = D + 0x40 + 8 * j; M32(D + 0x40 + 8 * j) = D + 0x80; } M32(D + 0x88) = 0x108; M32(D + 0x8C) = 0x10C; M32(D + 0x90) = 0x210; M32(D + 0x94) = 0x214;
            dt = rnd() % 8 == 0 ? rf(20) : rnd() % 2 ? (rnd() % 16) * 0.125f : rf(1);
        } else if (k == 1) {   /* pose A, skeleton B, parents B + 0x10, flags B + 0x40, local C, model D */
            M32(A) = B; M32(B + 4) = B + 0x10; M32(A + 0x1C) = B + 0x40; M32(A + 4) = C; M32(A + 0x10) = D; bone = rnd() % 16;
            for (int j = 0; j < 16; j++) { ((int16_t *)PT(B + 0x10))[j] = j ? rnd() % j : -1; ((unsigned char *)PT(B + 0x40))[j] = rnd() % 4 ? (rnd() & 0xF5) | 2 : rnd() & 0xF5; }
            if (rnd() % 4 == 0) for (int j = 0; j < 16; j++) { M32(C + 48 * j + 12) = (rnd() & 1) << 31; M32(D + 48 * j + 12) = (rnd() & 1) << 31; }
        }
        static const u32 at[4] = {D, D, C, B}; const u32 d = at[rnd() % 3];
        memcpy(q[0], PT(A), 0x1000); const u64 seed = ((u64)rnd() << 32) | rnd();
        for (int s = 0; s < 2; s++) {
            memcpy(PT(A), q[0], 0x1000); nl = 0; cs = seed;
            if (k == 0) { if (s) func_00542890(A, dt); else orig_00542890(A, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0); }
            else if (k == 1) r[s] = s ? func_00545270(A, bone) : orig_00545270(A, bone, 0, 0);
            else (s ? func_0054F640 : orig_0054F640)(d, B, C);
            memcpy(q[1 + s], PT(A), 0x1000); memcpy(l[s], lg, 4 * nl); n[s] = nl;
        }
        words += n[0];
        if (r[0] != r[1] || n[0] != n[1] || memcmp(l[0], l[1], 4 * n[0]) || memcmp(q[1], q[2], 0x1000)) {
            if (!bad[k]++) { printf("case %d run %u: ret %x %x log %u %u\n", k, i, r[0], r[1], n[0], n[1]);
                for (u32 j = 0; j < n[0] && j < n[1]; j++) if (l[0][j] != l[1][j]) { printf("  log %u: %08x %08x\n", j, l[0][j], l[1][j]); break; }
                for (int j = 0, c = 0; j < 0x400 && c < 6; j++) if (q[1][j] != q[2][j]) { printf("  +%x: %08x %08x\n", 4 * j, q[1][j], q[2][j]); c++; } }
        }
    }
    printf("test_anim: %u each; mismatches 542890 %ld (%ld log words), 545270 %ld, 54F640 %ld\n", N, bad[0], words, bad[1], bad[2]);
    return bad[0] || bad[1] || bad[2];
}
