/* harness of test_state.sh: random priority trees and lists of shared pointers; the virtual calls are recorded (object, slot,
 * argument, use counts) and now and then take a state out of its list */
#include <fenv.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
#define HEAP 0x30000000u
#define SIZE 0x2000u
#define OBJ (HEAP + 0x1000)
#define REF (HEAP + 0x1400)
#define VT (HEAP + 0x1C00)
static u32 lg[2][4096], nl[2], sd, brk_, which, sawdel; static u64 cs;
static u32 cr(void) { cs = cs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(cs >> 33); }
static void L(u32 x) { if (nl[sd] < 4096) lg[sd][nl[sd]++] = x; }
static void counts(void) { u32 h = 0; for (int i = 0; i < 24; i++) h = h * 31 + M(REF + 32 * i) + 7 * M(REF + 32 * i + 8); L(h); }
static void unlink_one(void) {   /* takes a random list node out and gives its use back */
    const u32 k = cr() % 24, n = HEAP + 0x800 + 32 * k; if (!M(n) || which) return;
    M(M(n) + 4) = M(n + 4); M(M(n + 4)) = M(n); M(n) = 0; if (M(n + 12)) M(M(n + 12))--;
}
template <int S> static u32 vf(u32 a0, u32 a1) { L(S); L(a0); if (S == 3 && a0 < REF && which == 0) L(a1); counts(); if (cr() % 4 == 0) unlink_one(); return a0 >= REF ? 0 : S == 3 ? cr() % 9 == 0 : cr() % 3 != 0; }
static void *slot(u32 a) { switch (a) { case 0x111003: return (void *)vf<3>; case 0x111004: return (void *)vf<4>; case 0x111007: return (void *)vf<7>; } printf("target %x\n", a); return 0; }
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void *mips_resolve(u32 a) { return slot(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return slot(a); }
void *dc_ic_miss(void *, u32 a) { return slot(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return slot(a); }
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
u32 func_000D6BD0(u32 n) { u32 r = HEAP + 0x4000 + brk_; brk_ += (n + 15) & ~15; return r; }
u32 func_000D6BF0(u32) { sawdel++; return 0; }
u32 func_0067D008(u32, u32) { puts("abort"); return 0; } u32 func_0067B560(void) { puts("abort"); return 0; }
u32 func_00164CD0(u32 a, u32 s, f32 t) { L(20); L(a); L((u32)(t * 1000)); const u32 k = REF + 32 * (cr() % 24); if (cr() & 1) { M(s + 4) = k; M(k)++; } return cr() & 1; }
u32 func_00164F90(u32 a, u32 s) { L(21); L(a); L(M(s)); counts(); return 0; }
u32 func_001661C0(u32 a, u32 s) { L(22); L(a); L(M(s)); return 0; }
u32 func_001690E0(u32, u32 l, u32 s) { L(23); L(l); L(M(s)); counts(); return 0; }
u32 func_00169360(u32 l, u32 s) { L(24); L(l); L(M(s)); counts(); return 0; }
u32 orig_00163B90(u32, u32), func_00163B90(u32, u32), orig_00161D50(u32, u32), func_00161D50(u32, u32), orig_001688A0(u32, u32, u32), func_001688A0(u32, u32, u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
/* a random binary tree over nodes a[0..n) in order; returns the root */
static u32 tree(const u32 *a, int n, u32 up) { if (n <= 0) return 0; const int k = rnd() % n; const u32 r = a[k]; M(r + 8) = up | (rnd() & 1); M(r) = tree(a, k, r); M(r + 4) = tree(a + k + 1, n - k - 1, r); return r; }
static u32 used;
static void list(u32 end, u32 cnt, int n) {   /* end { prev, next }; nodes at HEAP + 0x800 */
    u32 p = end; M(cnt) = n;
    for (int i = 0; i < n && used < 24; i++, used++) { const u32 e = HEAP + 0x800 + 32 * used; M(p + 4) = e; M(e) = p; const u32 o = OBJ + 0x28 * used; M(e + 8) = which == 0 && rnd() % 12 == 0 ? 0 : o; const u32 r = rnd() % 12 ? REF + 32 * used : 0; M(e + 12) = r; if (r) M(r)++; p = e; }
    M(p + 4) = end; M(end) = p;
}
static uint8_t q[3][SIZE];
static void *run(void *) {
    const u32 S = HEAP; long bad[3] = {}, one = 0; const int N = 60000; fesetround(FE_TOWARDZERO);
    for (int i = 0; i < 3 * N; i++) {
        which = i % 3; memset(PT(HEAP), 0, 0x6000); used = 0;
        for (u32 a = S; a < S + 0x60; a += 4) M(a) = rnd();
        for (int k = 0; k < 24; k++) { const u32 o = OBJ + 0x28 * k; M(o) = VT; FA(o + 12) = (rnd() % 1000) * 0.01f; M(o + 16) = rnd() % 5 ? 0 : 1; M(o + 32) = rnd() % 5 ? 0 : 1; M(REF + 32 * k + 8) = 1 + (rnd() % 8 != 0); M(REF + 32 * k + 16) = VT + 0x40; }
        M(VT + 12) = 0x111003; M(VT + 16) = 0x111004; M(VT + 0x1C) = 0x111007; M(VT + 0x4C) = 0x111003; M(VT + 0x50) = 0x111004;
        const u32 hd = which == 2 ? S + 0x20 : S + 0x24; u32 nd[6]; const int n = rnd() % 6;
        for (int k = 0; k < n; k++) { nd[k] = HEAP + 0x200 + 0x40 * k; if (which < 2) list(nd[k] + 0x14, nd[k] + 0x10, rnd() % 5); else { const u32 o = OBJ + 0x28 * used, r = rnd() % 8 ? REF + 32 * used : 0; used++; M(nd[k] + 0x18) = o; M(nd[k] + 0x1C) = r; if (r) M(r)++; } }
        M(hd + 4) = 0; M(hd + 8) = n ? nd[0] : hd; M(hd) = tree(nd, n, hd); if (n) M(hd + 8) = nd[0];
        if (which == 1) { list(S + 0x48, S + 0x44, rnd() % 3); if (rnd() % 3) M(S + 0x50) = 0; else { const u32 r = rnd() % 4 ? REF + 32 * (rnd() % 24) : 0; M(S + 0x54) = r; if (r) M(r)++; } }
        if (which == 2) list(S + 0x30, S + 0x2C, rnd() % 6);
        const u32 st = HEAP + 0x700; FA(st) = 0.016f + (rnd() % 100) * 0.001f; M(st + 4) = rnd(); const u64 sv = *(u64 *)PT(st);
        memcpy(q[0], PT(HEAP), SIZE); const u64 seed = ((u64)rnd() << 32) | rnd(); const u32 msg = rnd(); u32 r[2] = {};
        for (sd = 0; sd < 2; sd++) {
            memcpy(PT(HEAP), q[0], SIZE); nl[sd] = 0; brk_ = 0; cs = seed;
            if (which == 0) r[sd] = sd ? func_00163B90(S, msg) : orig_00163B90(S, msg);
            if (which == 1) sd ? func_00161D50(S, st) : orig_00161D50(S, st);
            if (which == 2) sd ? func_001688A0(S, (u32)sv, (u32)(sv >> 32)) : orig_001688A0(S, (u32)sv, (u32)(sv >> 32));
            memcpy(q[1 + sd], PT(HEAP), SIZE);
        }
        one += r[0];
        if (r[0] != r[1] || nl[0] != nl[1] || memcmp(lg[0], lg[1], 4 * nl[0]) || memcmp(q[1], q[2], SIZE)) if (!bad[which]++) {
            printf("function %u run %d: result %u %u log %u %u\n", which, i, r[0], r[1], nl[0], nl[1]);
            for (u32 j = 0, c = 0; j < nl[0] && c < 6; j++) if (lg[0][j] != lg[1][j]) { printf("  log %u: %08x %08x\n", j, lg[0][j], lg[1][j]); c++; }
            for (u32 j = 0, c = 0; j < SIZE && c < 8; j += 4) if (memcmp(q[1] + j, q[2] + j, 4)) { printf("  %x (before %08x): %08x %08x\n", j, *(u32 *)(q[0] + j), *(u32 *)(q[1] + j), *(u32 *)(q[2] + j)); c++; }
        }
    }
    printf("message 163B90: mismatches %ld of %d (answered %ld)\nupdate 161D50: mismatches %ld of %d\ntasks 1688A0: mismatches %ld of %d\nnodes deleted %u\n", bad[0], N, one, bad[1], N, bad[2], N, sawdel);
    return (void *)(bad[0] + bad[1] + bad[2]);
}
int main() {
    if (mmap(PT(HEAP), 0x6000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    void *stk = mmap(PT(0x38000000), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0), *r;
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, stk, 0x100000); pthread_t t;
    if (pthread_create(&t, &at, run, 0)) return 2;
    pthread_join(t, &r); return r != 0;
}
