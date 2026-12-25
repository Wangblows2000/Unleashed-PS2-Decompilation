/* harness of test_hot.sh */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
extern "C" {
u32 orig_00520C60(u32, u32), func_00520C60(u32, u32); f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q; u32 orig_001788D0(u32, u32); int32_t func_001788D0(u32, u32);
static u32 fw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static void view(u32 o, u32 a1, f32 a, f32 b, f32 c) {
    u32 h = 2166136261u; const u32 k[4] = {(u32)((int32_t)a1 >> 1), fw(a), fw(b), fw(c)};
    for (int i = 0; i < 4; i++) h = (h ^ k[i]) * 16777619u ^ h >> 15;
    for (int i = 0; i < 16; i++) M32(o + 4 * i) = h = h * 2654435761u + i;
}
u32 __wrap_func_00521160(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32);
static long reals;
u32 __real_func_00521160(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32 a, f32 b, f32 c) { reals++; view(a0, a1, a, b, c); return 7; }
u32 dc_mips_argsp;
static u32 sp = HEAP + 0x80000;
unsigned char *h_frame(unsigned n) { static unsigned at; at = (at + n + 31) & ~15u; if (at + n > 0x40000) at = 0; unsigned char *p = (unsigned char *)(uintptr_t)(sp + at); at += n; return p; }
}
extern "C" {
/* 0x00521B10: the calls that go out, recorded */
#define RA u32, u32, u32, u32, u32, u32, u32, u32
u32 func_00521B10(RA), __wrap_func_00521B10(RA), func_00528C40(void), __wrap_func_00528C40(void);
static int nat; static long cr;
u32 __real_func_00528C40(void) { cr++; return func_00528C40(); }
static u32 lg[128], nl; static void lo(u32 v) { if (nl < 128) lg[nl++] = v; }
u32 func_00536A40(u32 d) { for (int i = 0; i < 8; i++) M32(d + 4 * i) = M32(HEAP + 0x9000 + 4 * i); lo(1); return 0; }
u32 func_00536A10(u32 m) { lo(2); for (int i = 0; i < 8; i++) { lo(M32(m + 4 * i)); M32(HEAP + 0x9000 + 4 * i) = M32(m + 4 * i); } return 0; }
u32 func_00536460(f32 f) { lo(3); lo(fw(f)); return 0; }
u32 func_005395E0(u32 a, u32 b, u32 c, u32 d) { lo(4); return b < d; }
u32 func_006887A0(u32, u32) { abort(); } u64 func_006886C8(u32) { abort(); } u32 func_00688EB8(u32, u32) { abort(); }
u32 func_00688830(u32, u32, u32) { abort(); } u32 func_00688B70(u32, u32, u32) { abort(); } u32 func_00688DC0(u32, u32, u32) { abort(); }
}
extern "C" {
/* 0x00392320: its callees recorded; the vectors go in by value */
#define FA8 f32, f32, f32, f32, f32, f32, f32, f32
u32 orig_001F9600(u32, u32, u32), func_001F9600(u32, u32, u32), orig_001F9590(u32, u32, u32), func_001F9590(u32, u32, u32), orig_001F9670(u32, u32, f32), func_001F9670(u32, u32, f32);
void orig_00523180(u32, u32, u32), func_00523180(u32, u32, u32), orig_0058E2B0(u32, u32, u32, f32), func_0058E2B0(u32, u32, u32, f32);
u32 orig_00517F30(u32, u32), func_00517F30(u32, u32);
u32 orig_001FA590(u32, u32, u32), func_001FA590(u32, u32, u32), orig_001FA620(u32, u32, u32), func_001FA620(u32, u32, u32);
u32 orig_00392320(RA, FA8), func_00392320(RA, FA8);
static u32 qans[2], qs; static void lv(u32 a) { for (int i = 0; i < 4; i++) lo(M32(a + 4 * i)); }
u32 func_00392A00(u32 o, u32 m) { lo(10); lo(o); for (int i = 0; i < 16; i++) M32(m + 4 * i) = qs * (i + 3) >> 9 | 0x3F000000u; return 0; }
u32 func_001DA790(u32 d, u32 m, u32 v) { lo(11); lv(v); lv(m + 32); for (int i = 0; i < 3; i++) M32(d + 4 * i) = M32(v + 4 * i) * 7 + M32(m + 4 * i); M32(d + 12) = 0x0084A2C0u; return 0; }
u32 func_003D5460(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) { lo(12); lv(a); lv(b); lv(c); lv(d); lv(e); lv(f); lv(g); return qans[0]; }
u32 func_00392730(u32 o, u32, u32, u32, u32, u32, u32, u32, FA8) { lo(13); lo(o); return 0; }
u32 func_00392B20(u32 o, u32 b) { lo(14); lo(o); lo(b); return qans[1]; }
u32 func_003929D0(u32 o, u32, u32, u32, u32, u32, u32, u32, FA8) { lo(15); lo(o); return 0; }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
int main() {
    if (mmap((void *)(uintptr_t)HEAP, 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    static const u32 pg[3] = {0x00873000u, 0x0089C000u, 0x00872000u}; for (u32 a : pg) if (mmap((void *)(uintptr_t)a, 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    long bad = 0, n = 0, set = 0;
    for (u32 k = 0; k < 0x2000; k += 4) M32(HEAP + 0x1000 + k) = rnd();
    M32(HEAP + 4) = HEAP + 0x5000; M32(HEAP + 8) = HEAP + 0x1000;
    for (u32 i = 0; i < 0x10000; i++, n++) { const u32 a = orig_001788D0(HEAP, i), b = func_001788D0(HEAP, i); bad += a != b; set += b; }
    if (set < 20000 || set > 45000) bad++;
    printf("test_hot: bit set %ld checks, %ld set, %ld mismatches\n", n, set, bad);
    /* views as the game asks for them: a few that come back, single parameters changed, new ones between */
    struct V { u32 a; f32 p[3]; } v[6]; long pb = 0, pn = 0;
    const u32 O = HEAP + 0x8000, R = HEAP + 0x8100;
    for (int i = 0; i < 6; i++) { v[i].a = 4000 + rnd() % 12000; v[i].p[0] = 1.0f + (rnd() % 1000) / 1000.0f; v[i].p[1] = 0.5f + rnd() % 8; v[i].p[2] = 100.0f + rnd() % 6000; }
    for (int i = 0; i < 200000; i++) {
        V &w = v[rnd() % 6];
        if (rnd() % 8 == 0) switch (rnd() % 4) { case 0: w.a = 2000 + rnd() % 20000; break; case 1: w.p[0] = 1.0f + (rnd() % 1000) / 1000.0f; break; case 2: w.p[1] = 0.5f + rnd() % 8; break; default: w.p[2] = 100.0f + rnd() % 6000; }
        for (int k = 0; k < 64; k += 4) M32(O + k) = M32(R + k) = 0xDEADBEEF;
        view(R, w.a, w.p[0], w.p[1], w.p[2] * 0.6f);
        __wrap_func_00521160(O, w.a, 0, 0, 0, 0, 0, 0, w.p[0], w.p[1], w.p[2]);
        pn++; pb += memcmp((void *)(uintptr_t)O, (void *)(uintptr_t)R, 64) != 0;
    }
    if (reals > pn / 2) { printf("test_hot: the memo hardly ever answers\n"); pb++; }
    printf("test_hot: projection %ld checks, %ld computed, %ld mismatches\n", pn, reals, pb);
    /* the projection setter: matrices and clip rectangles that come back, with single words changed */
    struct W { u32 m[16], c[6], k[2], mode; } w[5]; long wb = 0, wn = 0; const u32 G = 0x0089C000u; static const u32 CR[6] = {0x748, 0x74C, 0x798, 0x79C, 0x7A0, 0x7A4};
    auto fr = [&](int kind) { f32 f = kind == 0 ? 0.5f + (rnd() % 4000) / 1000.0f : kind == 1 ? -1.0f - (1 + rnd() % 1000) / 9999.0f : kind == 2 ? -1.5f - rnd() % 40 : 40.0f + rnd() % 600; return fw(f); };
    auto one = [&](W &x, int j) {
        if (j == 0) x.m[0] = fr(0); else if (j == 1) x.m[5] = fr(0); else if (j == 2) x.m[10] = fr(1); else if (j == 3) x.m[14] = fr(2);
        else if (j == 4) x.m[12] = fr(0); else if (j == 5) x.m[13] = fr(0); else if (j < 12) x.c[j - 6] = fr(3); else if (j == 12) x.k[0] = rnd(); else if (j == 13) x.k[1] = 0x40000000u + rnd() % 0x01000000u; else x.mode = rnd() % 4 == 0;
    };
    for (W &x : w) { for (int j = 0; j < 16; j++) x.m[j] = j == 11 ? fw(-1.0f) : fr(0); for (int j = 0; j < 15; j++) one(x, j); }
    for (int i = 0; i < 300000; i++) {
        W &x = w[rnd() % 5]; if (rnd() % 8 == 0) one(x, rnd() % 15);
        static unsigned char s[2][0x1000]; u32 ln[2][128], ll[2]; u32 seed[8]; for (u32 &q : seed) q = fr(3);
        for (int p = 0; p < 2; p++) {
            for (int j = 0; j < 0x1000; j += 4) M32(G + j) = 0x5A5A0000u + j;
            for (int j = 0; j < 6; j++) M32(G + CR[j]) = x.c[j]; M32(0x00873CD0u) = 9; M32(0x00873CD8u) = x.k[0]; M32(0x00873CDCu) = x.k[1];
            for (int j = 0; j < 16; j++) M32(HEAP + 0xA000 + 4 * j) = x.m[j]; for (int j = 0; j < 8; j++) M32(HEAP + 0x9000 + 4 * j) = seed[j];
            nl = 0; if (p) __wrap_func_00521B10(HEAP + 0xA000, x.mode, 0, 0, 0, 0, 0, 0); else func_00521B10(HEAP + 0xA000, x.mode, 0, 0, 0, 0, 0, 0);
            memcpy(s[p], (void *)(uintptr_t)G, 0x1000); memcpy(ln[p], lg, sizeof lg); ll[p] = nl; if (M32(0x00873CD0u) != x.mode) wb++;
        }
        wn++; wb += memcmp(s[0], s[1], 0x1000) || ll[0] != ll[1] || memcmp(ln[0], ln[1], 4 * ll[0]);
    }
    if (!cr || cr > wn * 3 / 4) wb++;
    printf("test_hot: projection setter %ld checks, clip planes computed %ld, %ld mismatches\n", wn, cr, wb);
    long qb = 0; dc_vu0_vf[0][3] = 1.0f;
    for (int i = 0; i < 2000000; i++) {
        const u32 q = HEAP + 0xB004, A = HEAP + 0xB100, C = HEAP + 0xB200;
        for (int k = 0; k < 4; k++) { const u32 c = rnd() % 16; M32(q + 4 * k) = c == 0 ? 0 : c == 1 ? 0x80000000u : c == 2 ? 0x3F800000u : c == 3 ? 0xBF800000u : fw(((int)(rnd() % 2000001) - 1000000) * 1e-6f); }
        orig_00520C60(A, q); func_00520C60(C, q);
        qb += memcmp((void *)(uintptr_t)A, (void *)(uintptr_t)C, 64) != 0;
    }
    printf("test_hot: quaternion 2000000 checks, %ld mismatches\n", qb);
    long vb = 0, vh = 0;
    for (int i = 0; i < 200000; i++) {
        const u32 o = HEAP + 0xC000, g = HEAP + 0xC400; u32 ln[2][128], ll[2];
        for (int k = 0; k < 0x200; k += 4) M32(o + k) = rnd(), M32(g + k) = rnd();
        for (int k = 0x19C; k < 0x1A4; k += 4) M32(o + k) = k == 0x19C || rnd() % 16 ? fw(((int)(rnd() % 200001) - 50000) * 1e-3f + 1e-4f) : (rnd() & 1) << 31;
        M32(o + 0x1B8) = rnd() % 3; M32(0x00872F48u) = g; qans[0] = rnd() % 2; qans[1] = rnd() % 3; qs = rnd();
        for (int p = 0; p < 2; p++) { nl = 0; (p ? func_00392320 : orig_00392320)(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); memcpy(ln[p], lg, sizeof lg); ll[p] = nl; }
        vb += ll[0] != ll[1] || ll[0] >= 128 || memcmp(ln[0], ln[1], 4 * ll[0]); vh += ll[0] > 60;
    }
    printf("test_hot: quad 200000 checks (%ld with corners), %ld mismatches\n", vh, vb);
    long eb = 0;
    for (int i = 0; i < 1000000; i++) {
        const u32 A = HEAP + 0xD000, B = HEAP + 0xD100, m = HEAP + 0xD200, D = HEAP + 0xD300; static const u32 at[4] = {D, D, A, B};
        const u32 d = at[rnd() % 4]; const int k = i % 5; const f32 f = ((int)(rnd() % 20001) - 10000) * 1e-3f; u32 s[3][0x100], r[2];
        for (int j = 0; j < 0x400; j += 4) M32(A + j) = rnd() % 32 ? fw(((int)(rnd() % 2000001) - 1000000) * 1e-3f) : (rnd() & 1) << 31;
        memcpy(s[0], (void *)(uintptr_t)A, 0x400);
        for (int p = 0; p < 2; p++) {
            memcpy((void *)(uintptr_t)A, s[0], 0x400);
            r[p] = k == 0 ? (p ? func_001F9600 : orig_001F9600)(d, A, B) : k == 1 ? (p ? func_001F9590 : orig_001F9590)(d, A, B) : k == 2 ? (p ? func_001F9670 : orig_001F9670)(d, A, f)
                 : k == 3 ? (p ? func_001FA590 : orig_001FA590)(d, m, B) : (p ? func_001FA620 : orig_001FA620)(d, m, B);
            memcpy(s[1 + p], (void *)(uintptr_t)A, 0x400);
        }
        eb += r[0] != r[1] || memcmp(s[1], s[2], 0x400);
    }
    printf("test_hot: vectors 1000000 checks, %ld mismatches\n", eb);
    long gb = 0, nul = 0;
    for (int i = 0; i < 600000; i++) {
        const u32 A = HEAP + 0xE000, m = A + 0x100, s = A + 0x200, D = A + 0x300, pt = A + 0x400; const int k = i % 3; u32 q[3][0x180], r[2] = {0, 0};
        const f32 mg = (rnd() % 1000) * 1e-3f;
        for (int j = 0; j < 0x600; j += 4) M32(A + j) = rnd() % 32 ? fw(((int)(rnd() % 2000001) - 1000000) * 1e-4f) : (rnd() & 1) << 31;
        if (rnd() % 16 == 0) for (int j = 0; j < 12; j += 4) M32(A + j) = 0;   /* a null vector / row */
        M32(s + 0x18) = pt; M32(s + 0x1C) = (int)(rnd() % 24) - 1;
        memcpy(q[0], (void *)(uintptr_t)A, 0x600);
        for (int p = 0; p < 2; p++) {
            memcpy((void *)(uintptr_t)A, q[0], 0x600);
            if (k == 0) (p ? func_00523180 : orig_00523180)(D, A, m);
            else if (k == 1) { const u32 d = i & 4 ? D : A; r[p] = (p ? func_00517F30 : orig_00517F30)(d, A); }
            else (p ? func_0058E2B0 : orig_0058E2B0)(s, m, D, mg);
            memcpy(q[1 + p], (void *)(uintptr_t)A, 0x600);
        }
        nul += k == 1 && !r[0]; gb += r[0] != r[1] || memcmp(q[1], q[2], 0x600);
    }
    printf("test_hot: normal matrix, normalize, box 600000 checks (%ld null), %ld mismatches\n", nul, gb);
    return bad || pb || wb || qb || vb || eb || gb;
}
