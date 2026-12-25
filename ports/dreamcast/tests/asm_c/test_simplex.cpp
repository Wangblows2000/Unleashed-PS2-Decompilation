/* harness of test_simplex.sh: the whole solver on random and on nearly parallel planes, and the one-plane step alone */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
#define O8 u32, u32, u32, u32, u32, u32, u32, u32, FF
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
enum { H = 0x30000000, LEN = 0x1000, IN = H, OUT = H + 0x100, ST = H + 0x200, V = H + 0x300, SF = H + 0x400, IT = H + 0x800 };
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 m) { return ((f32)rnd() / 2147483648.0f - 1.0f) * m; }
extern "C" {
u32 dc_mips_argsp; u64 dc_rmemo[2048]; void mips_trap_insn(const char *, u32) { printf("trap\n"); exit(3); }
f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static unsigned char fr[0x40000] __attribute__((aligned(16))); static unsigned fp_;
unsigned char *h_frame(unsigned n) { n = (n + 15) & ~15u; if (fp_ + n > sizeof fr) fp_ = 0; fp_ += n; return fr + fp_ - n; }
u32 orig_005B1620(O8), orig_005B0D58(O8); void func_005B1620(u32, u32), func_005B0D58(u32, u32, u32, u32);
void *mips_resolve(u32 a) { printf("call of %x\n", a); exit(3); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static void unit(u32 a) { f32 l; do { l = 0; for (int k = 0; k < 3; k++) { MF(a + 4 * k) = rf(1); l += MF(a + 4 * k) * MF(a + 4 * k); } } while (l < 0.01f); l = sqrtf(l); for (int k = 0; k < 3; k++) MF(a + 4 * k) /= l; }
int main(int, char **argv) {
    const long N = atol(argv[1]); long bad = 0, moved = 0, w_ = 0, planes[8] = {}, touched[8] = {};
    if (mmap(PT(H), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    fesetround(FE_TOWARDZERO); static unsigned char before[LEN], after[LEN];
    for (long it = 0; it < N && bad < 4; it++) {
        const int one = it % 4 == 3, n = one ? 1 : rnd() % 8;
        for (u32 k = 0; k < LEN; k += 4) MF(H + k) = rf(2);
        for (int i = 0; i < 8; i++) {
            const u32 s = SF + 64 * i; unit(s);
            if (i && rnd() % 4 == 0) for (int k = 0; k < 3; k++) MF(s + 4 * k) = (rnd() % 3 ? 1.0f : -1.0f) * MF(s - 64 + 4 * k) + (rnd() % 2 ? rf(1e-3f) : 0.0f);
            if (rnd() % 5 == 0) { M32(s) = M32(s + 8) = 0; MF(s + 4) = 1; }
            MF(s + 12) = rnd() % 3 ? fabsf(rf(0.5f)) : rf(0.02f);
            const f32 v = rnd() % 2 ? 0.0f : rf(1); for (int k = 0; k < 4; k++) MF(s + 0x10 + 4 * k) = k < 3 ? rf(1) * v : 0.0f;
            MF(s + 0x20) = rnd() % 2 ? 0.0f : fabsf(rf(1)); MF(s + 0x24) = rnd() % 2 ? 0.0f : fabsf(rf(1)); MF(s + 0x28) = rnd() % 2 ? 0.0f : fabsf(rf(1));
            MF(s + 0x2C) = rnd() % 2 ? 1.0f : fabsf(rf(1)); for (int k = 0x30; k < 0x40; k += 4) M32(s + k) = rnd() % 3;
        }
        M32(IN + 12) = 0; M32(IN + 0x1C) = 0; for (int k = 0; k < 3; k++) MF(IN + 4 * k) = rf(0.1f);
        if (rnd() % 8 == 0) for (int k = 0; k < 3; k++) MF(IN + 0x10 + 4 * k) = MF(SF + 0x10 + 4 * k);
        unit(IN + 0x30); M32(IN + 0x3C) = 0; if (rnd() % 2) { M32(IN + 0x30) = M32(IN + 0x38) = 0; MF(IN + 0x34) = 1; }
        MF(IN + 0x40) = rnd() % 2 ? 0.0333f : fabsf(rf(1)); MF(IN + 0x44) = rnd() % 2 ? MF(IN + 0x40) : MF(IN + 0x40) * 0.3f; M32(IN + 0x48) = SF; M32(IN + 0x4C) = n; M32(OUT + 0x24) = IT;
        M32(ST + 0x30) = 1; M32(ST + 0x38) = IN; M32(ST + 0x3C) = OUT; for (int k = 0; k < 4; k++) { M32(ST + 12 * k) = 0; M32(ST + 12 * k + 4) = SF; M32(ST + 12 * k + 8) = IT; }
        memcpy(before, PT(H), LEN); fp_ = 0; memset(dc_vu0_vf, 0, sizeof dc_vu0_vf); dc_vu0_vf[0][3] = 1;
        if (one) orig_005B0D58(ST, SF, IN + 0x10, V, 0, 0, 0, 0, Z8); else orig_005B1620(IN, OUT, 0, 0, 0, 0, 0, 0, Z8);
        memcpy(after, PT(H), LEN); memcpy(PT(H), before, LEN); fp_ = 0; memset(dc_vu0_vf, 0, sizeof dc_vu0_vf); dc_vu0_vf[0][3] = 1;
        if (one) func_005B0D58(ST, SF, IN + 0x10, V); else func_005B1620(IN, OUT);
        /* w of the results: the originals leave what an earlier callee had in a VU0 register there (vopmsub writes xyz only), nobody's value */
        if (!one) for (u32 k = 0x10C; k <= 0x11C; k += 16) { w_ += memcmp(after + k, PT(H + k), 4) != 0; memcpy(after + k, PT(H + k), 4); }
        if (memcmp(after, PT(H), LEN)) {
            bad++; for (u32 k = 0, m = 0; k < LEN && m < 6; k += 4) if (memcmp(after + k, PT(H + k), 4)) { m++; printf("call %ld one %d n %d +%x: %08x here %08x\n", it, one, n, k, *(u32 *)(after + k), M32(H + k)); }
        }
        if (!one) { int t = 0; for (int i = 0; i < n; i++) t += MF(IT + 16 * i + 8) != 0; planes[n]++; touched[t]++; moved += memcmp(PT(OUT), before + 0x100, 16) != 0; }
    }
    printf("simplex: %ld calls, %ld differ (w alone: %ld), %ld moved; planes met 0..7:", N, bad, w_, moved); for (long t : touched) printf(" %ld", t); printf("\n"); return bad != 0;
}
