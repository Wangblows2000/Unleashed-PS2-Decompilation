/* harness of test_other.sh */
#include <fenv.h>
#include <initializer_list>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)PT(a))
#define M8(a) (*(uint8_t *)PT(a))
#define FA(a) (*(f32 *)PT(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
#define F0 0, 0, 0, 0, 0, 0, 0, 0
#define A8 u32, u32, u32, u32, u32, u32, u32, u32, FF
static u32 lg[4096], nl; static u64 cs;
static u32 cr(void) { cs = cs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(cs >> 33); }
static void L(u32 x) { if (nl < 4096) lg[nl++] = x; }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 S;
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
u32 func_00681890(u32 a, u32 b) { return (u32)strcmp((char *)PT(a), (char *)PT(b)); }
u32 func_0054A410(u32 a) { if (M32(a) == 0xFFFFFFD1u) return 0; L(17); L(a); return cr(); }
u32 func_0054A4D0(u32 a) { if (M32(a) == 0xFFFFFFD1u) return 0; L(18); L(a); return cr(); }
u32 func_005F38B0(void) { return 0; }
u32 func_005F38C0(void) { return 0; }
u32 func_005F37A0(u32 w, u32 i, u32 h) {
    L(19); L(w); for (int j = 0; j < 8; j++) L(M32(i + 4 * j)); L(M8(i + 32)); L(M32(i + 36)); for (int j : {0, 1, 8, 9, 12, 20, 24}) L(M32(h + 4 * j));
    if (cr() % 4) { for (int j = 0; j < 3; j++) M32(h + 16 + 4 * j) = cr() & 0x3F7FFFFFu; FA(h + 32) = (cr() % 1000) * 1e-3f; M32(h + 0x60) = HEAP + 0x2000 + 4 * (cr() % 8); }
    return cr();
}
static u32 virt(u32 s) { L(16); L(s); return HEAP + 0x3000 + 4 * (cr() & 1); }
void *mips_resolve(u32) { return (void *)virt; }
void *mips_resolve_w(u32, u32, u32, u32) { return (void *)virt; }
void *dc_ic_miss(void *, u32) { return (void *)virt; }
void *dc_ic_miss_w(void *, u32, u32, u32, u32) { return (void *)virt; }
void mips_trap_insn(const char *, const char *) { puts("trap"); }
void mips_bad_jump(const char *, u32) { puts("jump"); }
u32 orig_0039B6B0(u32, u32), func_0039B6B0(u32, u32), orig_000DB420(u32, u32, u32), func_000DB420(u32, u32, u32), orig_001F93C0(u32, u32), func_001F93C0(u32, u32);
u32 orig_001F1180(u32, u32), func_001F1180(u32, u32), orig_003D4FD0(u32, u32, u32, u32, u32, u32), func_003D4FD0(u32, u32, u32, u32, u32, u32);
u32 orig_00167E80(A8), func_00167E80(u32);
u32 orig_0028BCD0(u32, u32, u32, u32, u32, u32, u32, u32), func_0028BCD0(u32, u32, u32, u32);
u32 orig_0028B990(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32), func_0028B990(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32);
u32 orig_001F2890(A8), func_001F2890(u32, u32, u32, u32, u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2001) - 1000) * 1e-3f * s; }
int main() {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 p : {0x7A6000u, 0x7AD000u, 0x815000u, 0x870000u, 0x871000u, 0x872000u, 0x873000u})
        if (mmap(PT(p), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    FA(0x8704E0) = 0.0f;
    const u32 A = HEAP + 0x1000, X = HEAP + 0x2000; S = A;
    static const char *nm[9] = {"key quaternion 39B6B0", "assign DB420", "unit 1F93C0", "to4 1F1180", "seg/tri 3D4FD0", "type 167E80", "2D scale 28BCD0", "2D place 28B990", "world ray 1F2890"};
    long bad[9] = {0}, tag[9][4] = {{0}}; static u32 q[3][0x800], gl[3][0x800]; static u32 l[2][4096]; u32 n[2], r[2];
    for (int i = 0; i < 270000; i++) {
        const int k = i % 9;
        for (int j = 0; j < 0x400; j += 4) M32(A + j) = k ? fw(rnd() % 8 ? rf(4) : 0) : rnd();
        u32 a[6] = {A, A + 0x40, A + 0x80, A + 0xC0, A + 0x100, A + 0x140};
        if (k == 0) { if ((M32(a[1]) & 0xF000u) == 0x4000u) M32(a[1]) ^= 0x8000u; if (rnd() & 1) M32(a[1]) = (M32(a[1]) & 0xFFFF0FFFu) | 0x4000u | (1 + rnd() % 3) << 12; if (rnd() % 4 == 0) M32(a[1] + 4) &= 0xFFFF83FFu; }
        else if (k == 1) { if (rnd() % 4 == 0) a[1] = a[2]; if (rnd() % 4 == 0) a[0] = a[1]; }
        else if (k < 4) { if (rnd() % 8 == 0) memset(PT(a[1]), 0, 12); if (rnd() % 3 == 0) a[0] = a[1]; }
        else if (k == 4) {
            if (rnd() % 16 == 0) memcpy(PT(a[1]), PT(a[0]), 12);
            FA(0x8704E0) = rnd() & 1 ? 0.0f : 0.99f;
            if (rnd() % 2) for (int j = 0; j < 3; j++) { f32 g = 0.3f * (FA(a[2] + 4 * j) + FA(a[3] + 4 * j)) + 0.4f * FA(a[4] + 4 * j), d = rf(3); FA(a[0] + 4 * j) = g + d; FA(a[1] + 4 * j) = g - d * (rnd() % 8 ? 1.0f : 0.0f); }
            if (rnd() % 8 == 0) memcpy(PT(a[4]), PT(a[3]), 12);
        } else if (k == 5) {
            M32(A) = rnd() % 4 ? X : 0; M32(X) = X + 0x40; M32(X + 0x4C) = 0x100; if (rnd() % 8 == 0) a[0] = 0;
            for (int j = 0; j < 2; j++) M32(HEAP + 0x3000 + 4 * j) = HEAP + 0x3100 + 16 * j; strcpy((char *)PT(HEAP + 0x3100), "f"); strcpy((char *)PT(HEAP + 0x3110), rnd() & 1 ? "f" : "g"); strcpy((char *)PT(HEAP + 0x3120), "f");
            M32(0x7A6000) = HEAP + 0x3100 + 16 * (rnd() % 3); M32(0x7AD688) = HEAP + 0x3100 + 16 * (rnd() % 3);
        } else if (k == 8) {   /* world pointer A, world A + 0x100 (0x98 on: locks), hit's body X + 0..28 */
            M32(A) = rnd() % 16 ? A + 0x100 : 0; M32(A + 0x154) = A + 0x240; M32(A + 0x198) = rnd() & 1 ? 0xFFFFFFD1u : 5; M32(A + 0x248) = rnd() & 1 ? 0xFFFFFFD1u : 6; a[4] = rnd();
            for (int j = 0; j < 0x60; j += 4) M32(X + j) = rnd() & 0x3F3F3F3Fu;
        } else if (k > 5) {   /* node A + 0x100, scene A + 0x200, the pair A + 0x80, place A + 0xC0 */
            const u32 N = A + 0x100; M32(N) = 1 + rnd() % 4; M32(N + 0x50) = rnd() % 700; M32(N + 0x54) = rnd() % 500; M32(N + 0x58) = rnd() % 8; M32(N + 0x5C) = rnd() % 5; M32(N + 0x70) = rnd() % 5;
            M32(a[2]) = A + 0x200; M32(a[2] + 4) = N; FA(0x871410) = 640; FA(0x871414) = 448; a[4] = 1 + rnd() % 3; a[5] = fw(rf(2)); M32(A + 0x3F0) = fw(rf(300));
        }
        memcpy(q[0], PT(A), 0x400); memcpy(gl[0], PT(0x872000), 0x2000); const u64 seed = ((u64)rnd() << 32) | rnd();
        for (int s = 0; s < 2; s++) {
            memcpy(PT(A), q[0], 0x400); memcpy(PT(0x872000), gl[0], 0x2000); nl = 0; cs = seed; u32 v = 0;
            switch (k) {
            case 0: v = s ? func_0039B6B0(a[0], a[1]) : orig_0039B6B0(a[0], a[1]); break;
            case 1: v = s ? func_000DB420(a[0], a[1], a[2]) : orig_000DB420(a[0], a[1], a[2]); break;
            case 2: v = s ? func_001F93C0(a[0], a[1]) : orig_001F93C0(a[0], a[1]); break;
            case 3: v = s ? func_001F1180(a[0], a[1]) : orig_001F1180(a[0], a[1]); break;
            case 4: v = s ? func_003D4FD0(a[0], a[1], a[2], a[3], a[4], a[5]) : orig_003D4FD0(a[0], a[1], a[2], a[3], a[4], a[5]); tag[4][(v + 1) & 3]++; break;
            case 5: v = s ? func_00167E80(a[0]) : orig_00167E80(a[0], 0, 0, 0, 0, 0, 0, 0, F0); tag[5][v != 0]++; break;
            case 6: if (s) func_0028BCD0(a[0], a[1], A + 0x200, A + 0x100); else orig_0028BCD0(a[0], a[1], A + 0x200, A + 0x100, 0, 0, 0, 0); break;
            case 7: { f32 g; memcpy(&g, &a[5], 4); if (s) func_0028B990(a[0], a[4], a[2], a[3], 0, 0, 0, 0, g, FA(A + 0x3F0)); else orig_0028B990(a[0], a[4], a[2], a[3], 0, 0, 0, 0, g, FA(A + 0x3F0)); break; }
            default: v = s ? func_001F2890(a[0], A + 0x280, a[2], a[3], a[4]) : orig_001F2890(a[0], A + 0x280, a[2], a[3], a[4], 0, 0, 0, F0); tag[8][v & 1]++; break;
            }
            memcpy(q[1 + s], PT(A), 0x400); memcpy(gl[1 + s], PT(0x872000), 0x2000); memcpy(l[s], lg, 4 * nl); n[s] = nl; r[s] = v;
        }
        if (n[0] != n[1] || r[0] != r[1] || memcmp(l[0], l[1], 4 * n[0]) || memcmp(q[1], q[2], 0x400) || memcmp(gl[1], gl[2], 0x2000)) {
            if (!bad[k]++) { printf("%s run %d: log %u %u result %x %x\n", nm[k], i, n[0], n[1], r[0], r[1]);
                for (u32 j = 0, c = 0; j < n[0] && j < n[1] && c < 6; j++) if (l[0][j] != l[1][j]) { printf("  log %u: %08x %08x\n", j, l[0][j], l[1][j]); c++; }
                for (u32 j = 0, c = 0; j < 0x100 && c < 6; j++) if (q[1][j] != q[2][j]) { printf("  +%x: %08x %08x\n", 4 * j, q[1][j], q[2][j]); c++; }
                for (u32 j = 0, c = 0; j < 0x800 && c < 6; j++) if (gl[1][j] != gl[2][j]) { printf("  %x: %08x %08x\n", 0x872000 + 4 * j, gl[1][j], gl[2][j]); c++; } }
        }
    }
    long b = 0; for (int k = 0; k < 9; k++) { printf("%-22s mismatches %ld of 30000 (%ld %ld %ld %ld)\n", nm[k], bad[k], tag[k][0], tag[k][1], tag[k][2], tag[k][3]); b += bad[k]; }
    return b != 0;
}
