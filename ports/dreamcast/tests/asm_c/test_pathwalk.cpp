/* harness of test_pathwalk.sh: random paths (closed, open, without nodes, other class), cursors and walkers with and without a matrix */
#include <fenv.h>
#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
#define HEAP 0x30000000u
#define SIZE 0x1000u
#define WK HEAP
#define CU (HEAP + 0x100)
#define HO (HEAP + 0x180)
#define PA (HEAP + 0x1C0)
#define CN (HEAP + 0x200)
#define V (HEAP + 0x240)
#define ND (HEAP + 0x400)
#define VT2 (HEAP + 0xF00)
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
f32 func_0067B4D0(f32 a, f32 b) { return fmodf(a, b); } f32 func_00516E00(f32 a) { return __builtin_sqrtf(fabsf(a)); }
void func_006887A0(void) { puts("nan"); } void func_00688EB8(void) { puts("nan"); }   /* odd doubles: not reached */
u32 func_00227A70(u32);
#define TWO(r, n, ...) r orig_##n(__VA_ARGS__), func_##n(__VA_ARGS__);
TWO(f32, 002276F0, u32, f32) TWO(u32, 002277B0, u32, u32, u32, u32, f32) TWO(u32, 00229A20, u32, f32) TWO(u32, 00238F60, u32, u32) TWO(u32, 00238F00, u32, u32)
TWO(f32, 00238770, u32, u32, u32, u32) TWO(u32, 002385B0, u32, u32, u32, f32) TWO(f32, 00238880, u32, u32, f32, f32)
}
static u32 other;   /* calls of the other class */
static f32 f2(u32 p, f32 t) { other++; return orig_002276F0(p, t); }
static u32 s2(u32 p, u32 a, u32 b, u32 c, f32 t) { other++; return orig_002277B0(p, a, b, c, t); }
static void *slot(u32 a) { switch (a) { case 0x2277B0: return (void *)orig_002277B0; case 0x227A70: return (void *)func_00227A70; case 0x2276F0: return (void *)orig_002276F0; case 0x111010: return (void *)s2; case 0x111018: return (void *)f2; } printf("target %x\n", a); return 0; }
extern "C" { void *mips_resolve(u32 a) { return slot(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return slot(a); }
void *dc_ic_miss(void *, u32 a) { return slot(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return slot(a); } }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 lo, f32 hi) { return lo + (hi - lo) * (rnd() & 0xFFFFF) / 1048576.0f; }
static void vec(u32 a, f32 r) { FA(a) = rf(-r, r); FA(a + 4) = rf(-r, r); FA(a + 8) = rf(-r, r); M(a + 12) = 0x84A2C0; }
static uint8_t q[3][SIZE + 0x410];
static void get(int k) { memcpy(q[k], PT(HEAP), SIZE); memcpy(q[k] + SIZE, PT(0x885630), 0x400); memcpy(q[k] + SIZE + 0x400, PT(0x87325C), 4); }
static void put(void) { memcpy(PT(HEAP), q[0], SIZE); memcpy(PT(0x885630), q[0] + SIZE, 0x400); memcpy(PT(0x87325C), q[0] + SIZE + 0x400, 4); }
static void *run(void *) {
    static const char *nm[8] = { "fold 2276F0", "sample 2277B0", "move 229A20", "out 238F60", "dir 238F00", "foot 238770", "step 2385B0", "nearest 238880" };
    long bad[8] = {}, inside = 0; const int N = getenv("CASES") ? atoi(getenv("CASES")) : 40000; fesetround(FE_TOWARDZERO);
    M(0x850570) = 0x2277B0; M(0x850574) = 0x227A70; M(0x850578) = 0x2276F0; FA(0x870450) = 0.001f; M(0x870064) = 0x7F7FFFFF; FA(0x87008C) = 0.01f; FA(0x87013C) = -0.01f; M(0x8700A4) = 0x358637BD;
    M(0x86FF98) = 0x88E368F1; M(0x86FF9C) = 0x3EE4F8B5; memset(PT(0x7C2DD0), 0, 16);
    for (int i = 0; i < N; i++) {
        memset(PT(HEAP), 0, SIZE); for (u32 a = 0x885630; a < 0x885A30; a += 4) M(a) = rnd(); M(0x87325C) = rnd() % 2 ? rnd() % 64 : 62 + rnd() % 6;
        const int n = rnd() % 25 ? 2 + rnd() % 20 : 0; f32 d = 0; M(VT2 + 0x10) = 0x111010; M(VT2 + 0x14) = 0x227A70; M(VT2 + 0x18) = 0x111018;
        for (int k = 0; k < 24; k++) { const u32 a = ND + 44 * k; FA(a) = d; if (rnd() % 12) d += rf(0.5f, 8); vec(a + 8, 40); vec(a + 0x14, 1); vec(a + 0x20, 1); }
        if (rnd() % 2) {   /* a path as in the stages: a bend of even speed, far from the origin; the foot of q near it */
            f32 g = rf(0, 6), x = rf(-3000, 3000), y = rf(-200, 200), z = rf(-3000, 3000); const f32 bend = rf(-0.1f, 0.1f), up = rf(-0.3f, 0.3f);
            for (int k = 0; k < 24; k++) { const u32 a = ND + 44 * k; FA(a + 8) = x; FA(a + 12) = y; FA(a + 16) = z; const f32 l = FA(a + 44) - FA(a); if (k < 23 && l > 0) { x += l * cosf(g); z += l * sinf(g); y += l * up; g += bend * l; } }
        }
        for (int k = 0; k < 24; k++) M(ND + 44 * k) = M(ND + 44 * k);
        M(PA) = rnd() % 8 ? 0x850560 : VT2; M(PA + 4) = ND; M(PA + 8) = rnd() % 9 ? rnd() % 2 : 2; M(PA + 12) = n; const f32 len = n ? FA(ND + 44 * (n - 1)) : 5; FA(PA + 16) = len;
        M(HO + 16) = PA; M(HO + 20) = CN; M(CN) = 1 + rnd() % 3; M(CN + 8) = 1;
        M(CU + 4) = rnd() % 30 ? HO : 0; FA(CU + 0x14) = rf(0, len); vec(CU + 0x20, 40); vec(CU + 0x30, 1); vec(CU + 0x40, 1); if (M(CU + 4) && n) orig_002277B0(PA, CU + 0x20, CU + 0x30, CU + 0x40, FA(CU + 0x14));
        M(WK + 8) = CU; M(WK + 0x50) = rnd() % 3 != 0; for (int k = 0; k < 16; k++) FA(WK + 0x10 + 4 * k) = k == 15 ? 1 : k > 11 ? rf(-50, 50) : k % 4 == 3 ? 0 : rf(-1, 1);
        for (int k = 0; k < 4; k++) vec(V + 16 * k, k == 3 ? 60 : 40); if (rnd() % 20 == 0) memcpy(PT(V + 16), PT(V), 12); if (rnd() % 20 == 0) memset(PT(V + 32), 0, 12);
        if (rnd() % 2) { memcpy(PT(V + 48), PT(ND + 44 * (n ? rnd() % n : 0) + 8), 12); if (M(WK + 0x50)) func_00238F60(WK, V + 48); FA(V + 48) += rf(-2, 2); }
        const f32 t = rf(-0.6f * len - 1, 1.6f * len + 1), st = rnd() % 6 ? rf(-6, 6) : rf(-0.02f, 0.02f), rg = rf(0, 30), sp = rf(0.4f, 5); const u32 keep = rnd() % 2;
        get(0);
        for (int f = 0; f < 8; f++) {
            put(); if (f == 7 && M(CU + 4) && M(PA + 8) != 1 && (M(PA + 8) == 2 || FA(CU + 0x14) + rg > len - sp - 0.1f)) continue;   /* the original goes round for ever */
            u32 r[2] = {};
            for (int s = 0; s < 2; s++) {
                put(); f32 x = 0;
#define DO(n, ...) (s ? func_##n(__VA_ARGS__) : orig_##n(__VA_ARGS__))
                switch (f) { case 0: x = DO(002276F0, PA, t); break; case 1: r[s] = DO(002277B0, PA, V, V + 16, V + 32, t); break; case 2: r[s] = DO(00229A20, CU, t); break;
                case 3: DO(00238F60, WK, V + 32); break; case 4: DO(00238F00, WK, V + 32); break; case 5: x = DO(00238770, WK, V, V + 16, V + 48); break;
                case 6: if (M(CU + 4)) r[s] = DO(002385B0, WK, V + 48, keep, st); break; case 7: x = DO(00238880, WK, V + 48, rg, sp); break; }
                if (f == 0 || f == 5 || f == 7) memcpy(&r[s], &x, 4); if (f == 5) inside += x > 0 && x < 1;
                get(1 + s);
            }
            if (r[0] != r[1] || memcmp(q[1], q[2], sizeof q[1])) if (bad[f]++ < 2) { printf("%s case %d: %x / %x nodes %d mode %d matrix %d:", nm[f], i, r[0], r[1], n, M(PA + 8), M(WK + 0x50)); for (u32 a = 0; a < sizeof q[1]; a += 4) if (memcmp(q[1] + a, q[2] + a, 4)) printf(" +%x %08x/%08x", a, *(u32 *)(q[1] + a), *(u32 *)(q[2] + a)); puts(""); }
        }
    }
    long all = 0; for (int f = 0; f < 8; f++) { printf("%s: %ld%s", nm[f], bad[f], f < 7 ? ", " : ""); all += bad[f]; }
    printf(" mismatches of %d each (feet inside %ld, other class asked %u)\n", N, inside / 2, other);
    return (void *)all;
}
int main(void) {
    static const u32 low[][2] = { { 0x7C2000, 0x1000 }, { 0x850000, 0x1000 }, { 0x86F000, 0x5000 }, { 0x885000, 0x1000 }, { HEAP, 0x4000 } };
    for (auto &l : low) if (mmap(PT(l[0]), l[1], PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    void *st = mmap(PT(0x20000000), 0x400000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0), *r = 0;
    pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setstack(&a, st, 0x400000); pthread_t t;
    if (pthread_create(&t, &a, run, 0)) return 2;
    pthread_join(t, &r); return r != 0;
}
