/* harness of test_convexcast.sh: the agent's closest points are those of two spheres (so that the steps converge) with noise, misses and odd
 * numbers; every call's arguments and the objects behind them go into a trace, which has to be equal */
#include <fenv.h>
#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
#define H 0x30000000u
enum { AG = H, VA = H + 0x40, A = H + 0x80, MA = H + 0x100, B = H + 0x200, INP = H + 0x240, INFO = H + 0x2C0, COL = H + 0x300, VC = H + 0x340, ST = H + 0x380, VS = H + 0x3C0, SIZE = 0x400 };
extern "C" { u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
u32 orig_00582040(u32, u32, u32, u32, u32, u32), func_00582040(u32, u32, u32, u32, u32, u32); }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 lo, f32 hi) { return lo + (hi - lo) * (rnd() & 0xFFFFF) / 1048576.0f; }
static u32 tr[2][4096], nt, cur, calls, odd, seed; static long steps[34], crooked;
static void T(u32 w) { if (nt < 4096) tr[cur][nt++] = w; }
static void TT(u32 a, u32 n) { for (u32 i = 0; i < n; i += 4) T(M(a + i)); }
static u32 hsh(u32 k) { u64 x = ((u64)seed << 32 | k) * 0x9E3779B97F4A7C15ull; x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ull; return (u32)(x >> 24); }
static u32 closest(u32 ag, u32 a, u32 b, u32 in, u32 c) {
    if (cur && ((in | c | M(a + 8)) & 15)) crooked++;
    T(0xC1); T(ag); T(a == A ? a : 1); if (a != A) { T(M(a)); T(M(a + 4)); T(M(a + 12)); } T(b); TT(in, 20); TT(in + 0x20, 0x30);
    T(M(c)); T(M(c + 4)); T(M(c + 8) & 255); T(M(c + 0x2C));
    const u32 m = M(a + 8), h = hsh(++calls); TT(m, 0xAC); T(M(m + 0xAC) & 0xFFFFFF);
    if (h % 23 == 0) return 0;   /* no contact */
    f32 d[3], l = 0; for (int i = 0; i < 3; i++) { d[i] = FA(m + 0x30 + 4 * i) - FA(B + 16 + 4 * i); l += d[i] * d[i]; } l = sqrtf(l) + 1e-9f;
    M(c + 8) = (M(c + 8) & ~255u) | (h >> 6 & 1 ? 1 : 0x80); for (int i = 0; i < 4; i++) { FA(c + 0x10 + 4 * i) = FA(B + 16 + 4 * i) + i; if (i < 3) FA(c + 0x20 + 4 * i) = d[i] / l; }
    f32 x = l - FA(B); if (odd && h % 5 == 0) { static const u32 o[] = { 0, 0x80000000u, 0x7F7FFFFFu, 0xFF7FFFFFu, 0x7FC00000u, 0x00800000u, 0x3F800000u, 0xBF800000u }; M(c + (h >> 10 & 1 ? 0x2C : 0x20 + 4 * (h >> 11 & 3))) = o[h >> 14 & 7]; if (!(h >> 10 & 1)) FA(c + 0x2C) = x; return 0; }
    FA(c + 0x2C) = x; return 0;
}
static u32 add(u32 self, u32 r) {
    if (cur && (r & 15)) crooked++;
    T(0xADD); T(self); TT(r, 0x28); const u32 h = hsh(++calls); if (h % 9 == 0) FA(COL + 4) = 0.5f * FA(COL + 4); if (h % 11 == 0) M(r + 0x20) ^= 16; return 0;
}
static void *slot(u32 a) { if (a == 0x111018) return (void *)closest; if (a == 0x11100C) return (void *)add; printf("target %x\n", a); return 0; }
extern "C" { void *mips_resolve(u32 a) { return slot(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return slot(a); }
void *dc_ic_miss(void *, u32 a) { return slot(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return slot(a); } }
/* A step without any contact: the original reads the normal of a collector that it never set, which is what the stack held (with a distance of
 * 3.4e38 it goes on only for a leftover near the largest float); the native has zeros there. The stack is cleared so that both read the same. */
static __attribute__((noinline)) void clear_stack(void) { volatile u32 a[2048]; for (int i = 0; i < 2048; i++) a[i] = 0; }
static void *run(void *) {
    static uint8_t s0[SIZE], s1[SIZE]; long bad = 0, hits = 0, done = 0; const int N = 400000; fesetround(FE_TOWARDZERO);
    for (int i = 0; i < N; i++) {
        seed = i; odd = i % 4 == 0; for (u32 k = 0; k < SIZE; k += 4) FA(H + k) = rf(-1, 1);
        M(AG) = VA; M(VA + 0x18) = 0x111018; M(A + 8) = MA; M(COL) = VC; M(VC + 0xC) = 0x11100C; M(ST) = VS; M(VS + 0xC) = 0x11100C;
        FA(B) = rf(0.2f, 3);
        for (int k = 0; k < 3; k++) { const f32 to = rf(-3, 3); FA(MA + 0x30 + 4 * k) = rf(-8, 8); FA(INP + 0x50 + 4 * k) = to - FA(MA + 0x30 + 4 * k); FA(B + 16 + 4 * k) = rf(-3, 3); }
        if (rnd() % 8 == 0) for (int k = 0; k < 3; k++) FA(MA + 0x30 + 4 * k) = FA(B + 16 + 4 * k) + rf(-1, 1);
        M(INP + 0x68) = INFO; FA(INFO) = rnd() % 6 ? rf(0, 0.1f) : rf(-1, 2); M(INFO + 4) = rnd() % 5 ? 1 + rnd() % 32 : rnd() % 3 - 1; FA(INP + 4) = rf(0, 3); FA(INP + 0x60) = rnd() % 4 ? 0.01f : rf(-1, 3); FA(INP + 0x64) = rf(0, 9);
        FA(COL + 4) = rnd() % 4 ? 1.0f : rf(0, 1); const u32 st = rnd() % 3 ? 0 : (u32)ST;
        memcpy(s0, PT(H), SIZE); u32 n[2];
        for (cur = 0; cur < 2; cur++) { memcpy(PT(H), s0, SIZE); nt = calls = 0; clear_stack(); (cur ? func_00582040 : orig_00582040)(AG, A, B, INP, COL, st); n[cur] = nt; if (!cur) { memcpy(s1, PT(H), SIZE); steps[calls > 33 ? 33 : calls]++; hits += nt > 13 && tr[0][nt - 12] == 0xADD && tr[0][nt - 11] == COL; } }
        if (n[0] != n[1] || memcmp(tr[0], tr[1], 4 * n[0]) || memcmp(s1, PT(H), SIZE)) if (bad++ < 4) { u32 k = 0; while (k < n[0] && tr[0][k] == tr[1][k]) k++; printf("case %d: trace %u / %u words, first difference at %u: %x / %x\n", i, n[0], n[1], k, tr[0][k], tr[1][k]); }
    }
    printf("cast 582040: %ld mismatches of %d, %ld objects off 16 bytes; results %ld; callee calls per cast:", bad, N, crooked, hits); for (int k = 0; k < 34; k++) if (steps[k]) printf(" %d:%ld", k, steps[k]); puts("");
    return (void *)(bad + crooked);
}
int main(void) {
    if (mmap(PT(H), 0x4000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    void *st = mmap(PT(0x20000000), 0x400000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0), *r = 0;
    pthread_attr_t a; pthread_attr_init(&a); pthread_attr_setstack(&a, st, 0x400000); pthread_t t;
    if (pthread_create(&t, &a, run, 0)) return 2;
    pthread_join(t, &r); return r != 0;
}
