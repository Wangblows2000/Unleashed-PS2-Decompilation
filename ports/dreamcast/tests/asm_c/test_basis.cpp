/* harness of test_basis.sh */
#include <fenv.h>
#include <math.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <initializer_list>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
#define HEAP 0x30000000u
static u32 calls; static f32 qm[16];
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
void *mips_resolve(u32) { puts("resolve"); return 0; }
void mips_trap_insn(const char *, const char *) { puts("trap"); } void mips_bad_jump(const char *, u32) { puts("jump"); }
f32 func_00516E00(f32 x) { return sqrtf(fabsf(x)); }
f32 func_00516E20(f32 x) { return 1.0f / sqrtf(fabsf(x)); }
u32 func_001F94C0(u32 v) { return 0; }                                              /* an empty vector: written over */
u32 func_001F9760(u32 d, u32 s) { memmove(PT(d), PT(s), 12); return 0; }
u32 func_0016DF10(u32 q, u32 c) { calls++; for (int i = 0; i < 4; i++) FA(q + 4 * i) = 0.5f; return 0; }
u32 func_001FA1B0(u32 m, u32 q) { memcpy(PT(m), qm, 64); return 0; }
u32 orig_00183F10(u32), func_00183F10(u32), orig_002AFAE0(u32, u32, u32), func_002AFAE0(u32, u32, u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 20001) - 10000) * 1e-4f * s; }
static u32 tree(const u32 *a, int n) { if (n <= 0) return 0; const int k = rnd() % n; const u32 r = a[k]; M(r) = tree(a, k); M(r + 4) = tree(a + k + 1, n - k - 1); return r; }
static void rot(f32 *m) { const f32 a = rf(3), b = rnd() % 3 ? rf(3) : 0, ca = cosf(a), sa = sinf(a), cb = cosf(b), sb = sinf(b); const f32 r[16] = { cb, sa * sb, ca * sb, 0, 0, ca, -sa, 0, -sb, sa * cb, ca * cb, 0, 0, 0, 0, 1 }; memcpy(m, r, 64); }
static uint8_t q[3][0x1000];
static void *run(void *) {
    long bad[2] = {}; const int N = 200000; fesetround(FE_TOWARDZERO);
    for (int i = 0; i < 2 * N; i++) {
        const u32 S = HEAP, f = i & 1; u32 id = 0, on = rnd() & 1;
        if (!f) {
            for (u32 a = S; a < S + 0x480; a += 4) M(a) = rnd();
            const f32 s = rnd() % 4 ? 30.0f : 0.02f; for (int j = 0; j < 3; j++) FA(S + 0x130 + 4 * j) = rnd() % 5 ? rf(s) : 0;
            rot((f32 *)PT(S + 0x1B0)); rot((f32 *)PT(S + 0x1F0)); rot(qm); if (rnd() % 4 == 0) { qm[8] = qm[10] = 0; qm[9] = 1; if (rnd() & 1) for (int j = 4; j < 11; j++) FA(S + 0x1B0 + 4 * j) = j == 5 || j == 10; }
        } else {
            memset(PT(S), 0, 0x1000); const int n = rnd() % 16; u32 nd[16]; int k = (int)(rnd() % 20) - 10;
            for (int j = 0; j < n; j++) { nd[j] = S + 0x100 + 0x20 * j; M(nd[j] + 0xC) = k; k += 1 + rnd() % 4; const u32 h = S + 0x400 + 8 * j; M(nd[j] + 0x14) = rnd() % 6 ? h : 0; M(h) = rnd() % 6 ? 1 : 0x100; M(h + 4) = S + 0x600 + 0x40 * j; M(S + 0x620 + 0x40 * j) = rnd(); }
            M(S + 4) = tree(nd, n); id = n && rnd() % 3 ? M(nd[rnd() % n] + 0xC) : rnd() % 60 - 20;
        }
        memcpy(q[0], PT(HEAP), 0x1000);
        for (int s = 0; s < 2; s++) { memcpy(PT(HEAP), q[0], 0x1000); if (f) s ? func_002AFAE0(S, id, on) : orig_002AFAE0(S, id, on); else s ? func_00183F10(S) : orig_00183F10(S); memcpy(q[1 + s], PT(HEAP), 0x1000); }
        if (memcmp(q[1], q[2], 0x1000)) if (!bad[f]++) for (u32 j = 0, c = 0; j < 0x1000 && c < 8; j += 4) if (memcmp(q[1] + j, q[2] + j, 4)) { printf("  function %u run %d %x (before %08x): %08x %08x\n", f, i, j, *(u32 *)(q[0] + j), *(u32 *)(q[1] + j), *(u32 *)(q[2] + j)); c++; }
    }
    printf("velocity split 183F10: mismatches %ld of %d (standing %u)\neffect switch 2AFAE0: mismatches %ld of %d\n", bad[0], N, calls / 2, bad[1], N);
    return (void *)(bad[0] + bad[1]);
}
int main() {
    if (mmap(PT(HEAP), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 p : {0x7C2000u, 0x870000u}) if (mmap(PT(p), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    FA(0x8700A4) = 1e-6f; FA(0x87008C) = 0.01f; FA(0x7C2DD0) = 0.25f;   /* 1e-6, 0.01; the last to see it used */
    void *stk = mmap(PT(0x38000000), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0), *r;
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, stk, 0x100000); pthread_t t;
    if (pthread_create(&t, &at, run, 0)) return 2;
    pthread_join(t, &r); return r != 0;
}
