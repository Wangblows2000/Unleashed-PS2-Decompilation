/* harness of test_hkcontact.sh: random contact manifolds to the translated 0x5AFA40 with the translated VU0 program and to the native,
 * same memory before, all of it compared after */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <xmmintrin.h>
extern "C" {
#include "dc_vu1.h"
}
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define M16(a) (*(uint16_t *)(uintptr_t)(a))
#define M8(a) (*(uint8_t *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
enum { IN = HEAP + 0x1000, MAN = HEAP + 0x2000, BOD = HEAP + 0x3000, OUT = HEAP + 0x4000, CUR = HEAP + 0x7000, LEN = 0x8000 };
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
dc_vq_t dc_vu0_data[256]; extern const dc_vu1_prog_t dc_vu0_progs[]; extern const unsigned dc_vu0_nprogs;
void dc_vu1_xgkick(dc_vu1_t *, uint32_t) {}
unsigned char *h_frame(unsigned) { return (unsigned char *)PT(HEAP + 0x80000); }
u32 orig_005AFA40(u32, u32, u32, u32); void func_005AFA40(u32, u32, u32, u32);
void dc_vu0_callms(u32 b) {
    static dc_vu1_t d; u32 pc = b >> 3; int rc = 0;
    memcpy(d.vf, dc_vu0_vf, sizeof d.vf); d.vf[0][0] = d.vf[0][1] = d.vf[0][2] = 0; d.vf[0][3] = 1; memcpy(d.acc, dc_vu0_acc, 16); d.q = dc_vu0_q;
    for (int g = 0; g < 50 && rc >= 0; g++) {
        unsigned k = 0; while (k < dc_vu0_nprogs && !(pc >= dc_vu0_progs[k].addr && pc < dc_vu0_progs[k].addr + dc_vu0_progs[k].num)) k++;
        if (k == dc_vu0_nprogs) break;
        rc = dc_vu0_progs[k].fn(&d, pc); pc = rc;
    }
    if (rc != -1) { printf("test_hkcontact: micro program at %x ended with %d\n", b, rc); exit(3); }
    memcpy(dc_vu0_vf[1], d.vf[1], 31 * 16); memcpy(dc_vu0_acc, d.acc, 16); dc_vu0_q = d.q;
}
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static int wild;   /* every how many numbers one is the largest, tiny, denormal, a zero or at a limit; 0: none */
static f32 rf(f32 m) { if (wild && rnd() % wild == 0) { static const f32 W[] = {3.4028235e38f, -3.4028235e38f, 1e19f, -1e19f, 3e19f, 1e-19f, -1e-19f, 1.17549435e-38f, 1e-40f, -1e-40f, 0.0f, -0.0f, 1e30f, 1e-30f, 1e6f, 999999.94f, 1000000.06f}; return W[rnd() % 17]; } const u32 r = rnd() % 64; return r == 0 ? 0.0f : r == 1 ? -0.0f : r == 2 ? m : r == 3 ? 1e-20f * m : ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static f32 rp(f32 m) { return fabsf(rf(m)); }
static void fill(u32 a, int n, f32 m) { for (int i = 0; i < n; i++) MF(a + 4 * i) = rf(m); }
static void axis(u32 a) { f32 v[3], l; do { l = 0; for (int i = 0; i < 3; i++) { v[i] = (int)(rnd() % 2001 - 1000) * 1e-3f; l += v[i] * v[i]; } } while (l < 0.01f); for (int i = 0; i < 3; i++) MF(a + 4 * i) = v[i] / sqrtf(l); MF(a + 12) = rf(1); }
int main(int, char **v) {
    mmap(PT(HEAP), 0x100000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    mmap(PT(0xd0000), 0x7a3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    { FILE *f = fopen(v[1], "rb"); static unsigned char b[52]; fread(b, 1, 52, f); u32 p[8]; fseek(f, *(u32 *)(b + 28), 0); fread(p, 4, 8, f); fseek(f, p[1], 0);
      if (fread(PT(p[2]), 1, p[4], f) != p[4]) { puts("test_hkcontact: cannot load the ELF"); return 2; } fclose(f); }
    static unsigned char m0[LEN], m1[LEN]; long bad = 0, n = atol(v[2]), kind[6] = {0}; dc_vu0_vf[0][3] = 1;
    for (long it = 0; it < n; it++) {
        { static const int W[] = {0, 0, 0, 30}; wild = W[(it >> 4) % 4]; }
        memset(PT(HEAP), 0x5A, LEN); fill(IN, 24, 2); MF(IN + 32) = rp(1); M32(IN + 0x48) = rnd(); M32(IN + 0x50) = rnd(); M32(IN + 0x54) = rnd();
        M32(IN + 0x30) = BOD; M32(IN + 0x34) = BOD + 0x80;
        for (int b = 0; b < 2; b++) { const u32 a = BOD + 0x80 * b; fill(a, 32, 3); MF(a + 0x30) = rp(2); MF(a + 0x34) = rp(2); MF(a + 0x38) = rp(2); MF(a + 0x3C) = rnd() % 4 ? rp(1) : 0; for (int k = 0; k < 3; k++) axis(a + 0x50 + 16 * k); }
        const int c = 1 + rnd() % 6, stride = rnd() % 2 ? 0x20 : 0x14, shared = rnd() % 4; const u32 pr = MAN + 0x30 + 32 * c;
        fill(MAN + 0x10, 8, 1); M16(MAN + 4) = c; M16(MAN + 6) = c; M8(MAN + 0xA) = stride; M16(MAN + 0x10) = rnd() % 2 ? 4 : rnd() & 0xFFFB; M16(MAN + 0x12) = rnd() % 3;
        for (int i = 0; i < c; i++) {
            const u32 p = MAN + 0x30 + 32 * i, q = pr + stride * i; for (int k = 0; k < 4; k++) MF(p + 4 * k) = rnd() % 9 == 0 && i ? MF(p + 4 * k - 32) : rf(3);
            if (shared && i) memcpy(PT(p + 16), PT(MAN + 0x40), 12); else axis(p + 16); if (rnd() % 40 == 0) fill(p + 16, 3, 0.2f);
            MF(p + 28) = rf(0.2f); fill(q, stride / 4, 0.3f); MF(q) = rnd() % 5 ? rp(3) : rf(3); MF(q + 16) = -rp(0.2f); M8(q + 12) = rnd(); M8(q + 14) = rnd() % 2 ? 0 : rnd(); M8(q + 15) = i && rnd() % 2 ? 2 : rnd() & 0xFD;
        }
        M32(CUR) = OUT; const u32 head = rnd() % 2 ? rnd() | 1 : rnd() << 8;
        _mm_setcsr((_mm_getcsr() & ~0x8040u) | (it & 1 ? 0x8040 : 0)); memcpy(m0, PT(HEAP), LEN);
        fesetround(FE_TOWARDZERO); orig_005AFA40(MAN, IN, head, CUR); fesetround(FE_TONEAREST); memcpy(m1, PT(HEAP), LEN); memcpy(PT(HEAP), m0, LEN);
        fesetround(FE_TOWARDZERO); func_005AFA40(MAN, IN, head, CUR); fesetround(FE_TONEAREST);
        { const u32 e = *(u32 *)(m1 + 0x7000), l = e - OUT; kind[l < 64u * c + 32 ? 0 : M8(e - 144) == 0x16 ? 2 : 1]++; }
        for (u32 i = 0; i < LEN; i += 4) if (M32(HEAP + i) != *(u32 *)(m1 + i)) {
            if (bad++ < 5) printf("test_hkcontact: call %ld (%d points): word %x is %08x, original %08x\n", it, c, i, M32(HEAP + i), *(u32 *)(m1 + i));
            break;
        }
    }
    printf("test_hkcontact: %ld calls, %ld differ; without friction %ld, friction %ld, with turning %ld\n", n, bad, kind[0], kind[1], kind[2]);
    return bad ? 1 : 0;
}
