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
void orig_0059AC20(u32, u32, u32), func_0059AC20(u32, u32, u32);
u32 orig_006220A0(u32, u32, u32, u32, u32, u32, u32, u32, FF), func_006220A0(u32, u32, u32, u32);
u32 func_00622470(u32 a, u32 b, u32 c, u32 d) { lg[nl++] = a; lg[nl++] = b; lg[nl++] = c; lg[nl++] = d; return ans; }
/* the shape's virtual functions, recorded: a vertex, the support vertex, the number of vertices */
static u32 vs[8];
static u32 v3c(u32 b, u32 i, u32 n, u32 o) { lg[nl++] = b; lg[nl++] = i; lg[nl++] = n; for (int k = 0; k < 4; k++) M32(o + 4 * k) = vs[k]; return 5; }
static u32 v38(u32 b, u32 n, u32 o, u32) { lg[nl++] = b; for (int k = 0; k < 4; k++) lg[nl++] = M32(n + 4 * k); for (int k = 0; k < 4; k++) M32(o + 4 * k) = vs[4 + k]; return 6; }
static u32 v2c(u32 b, u32, u32, u32) { lg[nl++] = b; return ans; }
void *mips_resolve(u32 a) { return a == 0x3C ? (void *)v3c : a == 0x38 ? (void *)v38 : a == 0x2C ? (void *)v2c : 0; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
/* the walk, recorded: arguments and what of them it uses, from the original's call and from the native's */
static u32 walk(u32 q, u32 pc, u32 c, const u32 *off, u32 f, u32 prim, const u32 *a, const u32 *b) {
    lg[nl++] = q; lg[nl++] = pc; lg[nl++] = c; lg[nl++] = f; lg[nl++] = prim; for (int i = 0; i < 3; i++) { lg[nl++] = off[i]; lg[nl++] = a[i]; lg[nl++] = b[i]; }
    return ans;
}
u32 func_0062F5E0(u32 q, u32 o, u32 pc, u32 r, u32 c) { const u32 *s = (u32 *)PT(o), *l = (u32 *)PT(r); return walk(q, pc, c, s, s[5], s[6], l, l + 4); }
u32 mopp_ray(u32 q, const u32 *s, u32 pc, u32 *l) { return walk(q, pc, l[6], s, s[3], s[4], l, l + 3); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
int main() {
    if (mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x772000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    M32(0x772348) = 0x402BFE8Du; M32(0x772350) = 0x3EBE8495u;   /* the binary's constants at these places */
    fesetround(FE_TOWARDZERO);
    long bad[5] = {0, 0, 0, 0, 0}, null = 0, ends = 0; for (u32 k = 0; k < 0x80; k += 4) M32(HEAP + 0x3100 + k) = k;
    for (int i = 0; i < 1500000; i++) {
        const u32 A = HEAP + 0x1000, B = A + 0x100, C = A + 0x200, D = A + 0x300; const int k = i % 5; u32 q[3][0x100], r[2] = {0, 0}, l[2][32], n[2];
        for (int j = 0; j < 0x400; j += 4) M32(A + j) = rnd() % 32 ? fw(((int)(rnd() % 2000001) - 1000000) * 1e-4f) : (rnd() & 1) << 31;
        const f32 mg = (rnd() % 1000) * 1e-3f; static const u32 at[4] = {D, D, A, B}; const u32 d = at[rnd() % 4]; ans = rnd();
        if (k == 1) {   /* a rotation as games have it, else the root of 1.01 - n^2 has a real argument all the same: n is a unit vector's part */
            if (rnd() % 8 == 0) { for (int j = 0; j < 12; j += 4) M32(A + 0x30 + j) = M32(A + 0x20 + j); null++; }
            else if (rnd() % 4 == 0) for (int j = 0; j < 12; j += 4) if (rnd() % 2) M32(A + 0x30 + j) = M32(A + 0x20 + j);
        }
        if (k == 2) { M32(C + 0x1C) = fw(1.0f + rnd() % 100000); M32(C + 0x20) = HEAP + 0x3000; *(unsigned char *)PT(HEAP + 0x3000) = rnd() % 2 ? 0xD : rnd(); }
        if (k == 3) {   /* two axes across the capsule: unit ones as in the game, or any */
            if (rnd() % 4) for (int j = 0; j < 8; j++) M32(A + 0x40 + 4 * j) = fw(j == 0 || j == 5 ? 1.0f : 0.0f);
            if (rnd() % 16 == 0) for (int j = 0; j < 12; j += 4) M32(B + j) = 0;
        }
        if (k == 4) {
            for (u32 &x : vs) x = fw(((int)(rnd() % 2000001) - 1000000) * 1e-4f); vs[7] = rnd(); ans = (int)(rnd() % 8) - 1;
            M32(B) = HEAP + 0x3100; *(unsigned char *)PT(C + 0x17) = rnd() % 8 == 0;
        }
        if (k == 3) M32(0x772358) = rnd() % 4 ? 0xBC23D300u : 0xBF800000u;   /* a variable: as the first capsule's constructor leaves it (every RAM dump), or the file's start value */
        memcpy(q[0], PT(A), 0x400);
        for (int p = 0; p < 2; p++) {
            memcpy(PT(A), q[0], 0x400); nl = 0; memset(lg, 0, sizeof lg);
            if (k == 0) (p ? func_0054D210 : orig_0054D210)(d, A, B);
            else if (k == 1) (p ? func_0059B4A0 : orig_0059B4A0)(A, B, D, mg);
            else if (k == 3) (p ? func_0059AC20 : orig_0059AC20)(A, B, D);
            else if (k == 4) r[p] = p ? func_006220A0(D, B, C, A) : orig_006220A0(D, B, C, A, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            else r[p] = p ? func_00630DD0(A, i, C, B, i * 3, D) : orig_00630DD0(A, i, C, B, i * 3, D, 0, 0, 0, 0, 0, 0, 0, 0);
            memcpy(q[1 + p], PT(A), 0x400); memcpy(l[p], lg, sizeof lg); n[p] = nl;
        }
        ends += k == 3 && M32(D + 12) & 0x80; bad[k] += r[0] != r[1] || n[0] != n[1] || memcmp(l[0], l[1], sizeof lg) || memcmp(q[1], q[2], 0x400);
    }
    printf("test_phys: 300000 checks each (%ld capsules of length 0), mismatches: matrix %ld, capsule box %ld, tree query %ld, capsule vertex %ld (%ld of the second end), triangle %ld\n", null, bad[0], bad[1], bad[2], bad[3], ends, bad[4]);
    return bad[0] || bad[1] || bad[2] || bad[3] || bad[4];
}
