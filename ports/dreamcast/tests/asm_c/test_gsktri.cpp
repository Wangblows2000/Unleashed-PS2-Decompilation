/* harness of test_gsktri.sh: the callees are recorded with what they are given */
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
enum { H = 0x30000000, LEN = 0x1000, G = H, A = H + 0x200, B = H + 0x300, NA = H + 0x400, NB = H + 0x404, OUT = H + 0x500, SH = H + 0x600, COL = H + 0x610, BODY = H + 0x620, MAT = H + 0x640, VT = H + 0x700, RAY = H + 0x800 };
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 m) { return ((f32)rnd() / 2147483648.0f - 1.0f) * m; }
static u32 lg[256], nl, seed_;
static void L(u32 v) { if (nl >= 256) exit(3); lg[nl++] = v; }
static u32 mix(void) { seed_ = seed_ * 1664525u + 1013904223u; return seed_ >> 12; }
extern "C" {
f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
u32 dc_mips_argsp; u64 dc_rmemo[2048]; void mips_trap_insn(const char *, u32) { printf("trap\n"); exit(3); }
static unsigned char fr[0x4000] __attribute__((aligned(16))); static unsigned fp_;
unsigned char *h_frame(unsigned n) { n = (n + 15) & ~15u; if (fp_ + n > sizeof fr) exit(3); fp_ += n; return fr + fp_ - n; }
u32 orig_0061E8A0(O8), orig_00620900(O8), orig_0059FF00(O8), func_0061E8A0(u32, u32, u32, u32, u32, u32, u32); void func_00620900(u32, u32, u32), func_0059FF00(u32, u32, u32, u32);
u32 func_0061E250(u32 g, u32 p, u32 t, u32 k) {
    static const u32 res[8] = { 14, 14, 6, 10, 12, 8, 4, 2 }; L(1); L(g); L(t); L(k); for (int i = 0; i < 16; i += 4) L(M32(p + i));
    if (g == G) for (int i = 0; i < 12; i += 4) MF(G + 0x160 + i) = (f32)(int)(mix() % 2001) * 1e-3f - 1.0f;
    return mix() % 40 == 0 ? 0 : res[mix() % 8];
}
u32 func_00634760(u32 a, u32 d, u32 b, u32 e, u32 r) { L(2); L(a); L(b); for (int i = 0; i < 16; i += 4) { L(M32(d + i)); L(M32(e + i)); } for (int i = 0; i < 48; i += 4) MF(r + i) = (f32)(mix() % 5); return 0; }
}
static u32 shape_ray(u32 r, u32 s, u32 ray, u32 o) { L(3); L(s); L(ray); L(M32(o + 16)); L(M32(o + 20)); L(M32(o + 32)); L(M32(o + 64)); for (int i = 0; i < 0x5C; i += 4) MF(o + i) = (f32)(int)(mix() % 2001) * 1e-3f - 1.0f; *(unsigned char *)PT(r) = mix() % 3 != 0; return 0; }
static u32 collect(u32 c, u32 b, u32 o) { L(4); L(c); L(b); for (int i = 0; i < 0x5C; i += 4) L(M32(o + i)); return 0; }
extern "C" void *mips_resolve(u32 a) { if (a == 0x28) return (void *)shape_ray; if (a == 8) return (void *)collect; printf("call of %x\n", a); exit(3); }
extern "C" void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
int main(int, char **argv) {
    const long N = atol(argv[1]); long bad = 0, ret[3] = {};
    if (mmap(PT(H), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 3;
    fesetround(FE_TOWARDZERO); static unsigned char before[LEN], after[LEN]; static u32 l0[256];
    for (long it = 0; it < N && bad < 4; it++) {
        const int w = it % 4 > 1 ? it % 4 - 1 : 0; u32 v[2] = {}, n0 = 0; const u32 flat = rnd() % 2, sd = rnd(), last = rnd();
        for (u32 k = 0; k < LEN; k += 4) MF(H + k) = rf(2);
        M32(NA) = 2; M32(NB) = 3; M32(SH) = M32(COL) = VT; M32(VT + 0x28) = 0x28; M32(VT + 8) = 8; M32(BODY + 8) = MAT;
        if (w == 1) { M32(G) = 1 + rnd() % 3; M32(G + 4) = 1 + rnd() % 3; }
        if (rnd() % 8 == 0) for (int k = 0; k < 16; k += 4) M32(A + k) = M32(B + k);
        memcpy(before, PT(H), LEN);
        for (int p = 0; p < 2; p++) {
            memcpy(PT(H), before, LEN); fp_ = nl = 0; seed_ = sd;
            if (w == 0) v[p] = p ? func_0061E8A0(G, A, B, NA, NB, flat, last) : orig_0061E8A0(G, A, B, NA, NB, flat, last, 0, Z8);
            else if (w == 1) { if (p) func_00620900(G, RAY, OUT); else orig_00620900(G, RAY, OUT, 0, 0, 0, 0, 0, Z8); }
            else { if (p) func_0059FF00(SH, RAY, BODY, COL); else orig_0059FF00(SH, RAY, BODY, COL, 0, 0, 0, 0, Z8); }
            if (!p) { memcpy(after, PT(H), LEN); memcpy(l0, lg, sizeof lg); n0 = nl; }
        }
        if (!w && v[0] < 3) ret[v[0]]++;
        if (v[0] != v[1] || n0 != nl || memcmp(l0, lg, 4 * nl) || memcmp(after, PT(H), LEN)) {
            bad++; printf("call %ld part %d flat %u: returns %u here %u, records %u / %u\n", it, w, flat, v[0], v[1], n0, nl);
            for (u32 k = 0, m = 0; k < LEN && m < 6; k += 4) if (memcmp(after + k, PT(H + k), 4)) { m++; printf("  +%x: %08x here %08x\n", k, *(u32 *)(after + k), M32(H + k)); }
        }
    }
    printf("gsktri: %ld calls, %ld differ; 0x61E8A0 returned 0: %ld, 1: %ld, 2: %ld\n", N, bad, ret[0], ret[1], ret[2]); return bad != 0;
}
