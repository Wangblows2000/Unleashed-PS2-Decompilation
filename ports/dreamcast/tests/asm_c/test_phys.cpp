/* harness of test_phys.sh */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
static u32 lg[32], nl, ans;
extern "C" {
u32 dc_mips_argsp;
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x10000) at = 0; unsigned char *p = (unsigned char *)PT(HEAP + 0x80000 + at); at += n; return p; }
void orig_0054D210(u32, u32, u32), func_0054D210(u32, u32, u32), orig_0059B4A0(u32, u32, u32, f32), func_0059B4A0(u32, u32, u32, f32);
u32 orig_00630DD0(u32, u32, u32, u32, u32, u32, FF), func_00630DD0(u32, u32, u32, u32, u32, u32);
u32 func_0062F5E0(u32 q, u32 o, u32 pc, u32 r, u32 c) {   /* the walk, recorded: arguments and what they point to */
    lg[nl++] = q; lg[nl++] = pc; lg[nl++] = c;
    for (int i = 0; i < 8; i++) lg[nl++] = M32(o + 4 * i);
    for (int i = 0; i < 8; i++) lg[nl++] = M32(r + 4 * i);
    return ans;
}
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
int main() {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    long bad[3] = {0, 0, 0}, null = 0;
    for (int i = 0; i < 900000; i++) {
        const u32 A = HEAP + 0x1000, B = A + 0x100, C = A + 0x200, D = A + 0x300; const int k = i % 3; u32 q[3][0x100], r[2] = {0, 0}, l[2][32], n[2];
        for (int j = 0; j < 0x400; j += 4) M32(A + j) = rnd() % 32 ? fw(((int)(rnd() % 2000001) - 1000000) * 1e-4f) : (rnd() & 1) << 31;
        const f32 mg = (rnd() % 1000) * 1e-3f; static const u32 at[4] = {D, D, A, B}; const u32 d = at[rnd() % 4]; ans = rnd();
        if (k == 1) {   /* a rotation as games have it, else the root of 1.01 - n^2 has a real argument all the same: n is a unit vector's part */
            if (rnd() % 8 == 0) { for (int j = 0; j < 12; j += 4) M32(A + 0x30 + j) = M32(A + 0x20 + j); null++; }
            else if (rnd() % 4 == 0) for (int j = 0; j < 12; j += 4) if (rnd() % 2) M32(A + 0x30 + j) = M32(A + 0x20 + j);
        }
        if (k == 2) { M32(C + 0x1C) = fw(1.0f + rnd() % 100000); M32(C + 0x20) = HEAP + 0x3000; *(unsigned char *)PT(HEAP + 0x3000) = rnd() % 2 ? 0xD : rnd(); }
        memcpy(q[0], PT(A), 0x400);
        for (int p = 0; p < 2; p++) {
            memcpy(PT(A), q[0], 0x400); nl = 0; memset(lg, 0, sizeof lg);
            if (k == 0) (p ? func_0054D210 : orig_0054D210)(d, A, B);
            else if (k == 1) (p ? func_0059B4A0 : orig_0059B4A0)(A, B, D, mg);
            else r[p] = p ? func_00630DD0(A, i, C, B, i * 3, D) : orig_00630DD0(A, i, C, B, i * 3, D, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(q[1 + p], PT(A), 0x400); memcpy(l[p], lg, sizeof lg); n[p] = nl;
        }
        bad[k] += r[0] != r[1] || n[0] != n[1] || memcmp(l[0], l[1], sizeof lg) || memcmp(q[1], q[2], 0x400);
    }
    printf("test_phys: 300000 checks each (%ld capsules of length 0), mismatches: matrix %ld, capsule box %ld, tree query %ld\n", null, bad[0], bad[1], bad[2]);
    return bad[0] || bad[1] || bad[2];
}
