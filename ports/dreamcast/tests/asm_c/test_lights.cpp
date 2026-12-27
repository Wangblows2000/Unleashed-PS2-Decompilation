/* harness of test_lights.sh: random lights (0x5202F0) and the reset (0x51F240), the game's data in place; the two callees that send are logged */
#include <fenv.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <xmmintrin.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(u32 *)(uintptr_t)(a))
#define MF(a) (*(f32 *)(uintptr_t)(a))
#define PT(a) ((void *)(uintptr_t)(a))
enum { FR = 0x30000000, A0 = 0x89C000, A1 = 0x8A5000, T0 = 0x768C00, T1 = 0x768D00, L = 0x89C190 };
static u64 rs = 0x9E3779B97F4A7C15ull; static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 m) { return ((int)(rnd() % 2000001) - 1000000) * 1e-6f * m; }
static u32 at_, lg[64], nl;
extern "C" {
u32 dc_mips_argsp; u64 dc_mips_qarg[2]; f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
unsigned char *h_frame(unsigned n) { at_ = (at_ + n + 31) & ~15u; if (at_ + n > 0x40000) at_ = 0; unsigned char *p = (unsigned char *)PT(FR + at_); at_ += n; memset(p, 0x77, n); return p; }
void mips_trap_insn(void) { puts("trap"); exit(4); }
void orig_005202F0(void); void orig_0051F240(void); void func_005202F0(void); void func_0051F240(void);
u32 func_00536940(void) { lg[nl++ & 63] = 1; return 0; } u32 func_00536840(u32 a, u32 b) { lg[nl++ & 63] = a; lg[nl++ & 63] = b; return 0; }
void *mips_resolve(u32 a) { printf("jump to %x\n", a); exit(3); } void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
}
int main(int, char **v) {
    mmap(PT(FR), 0x50000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0); mmap(PT(0xd0000), 0x7e0000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    { FILE *f = fopen(v[1], "rb"); static unsigned char b[52]; if (!f || fread(b, 1, 52, f) != 52) return 2; u32 p[8]; fseek(f, *(u32 *)(b + 28), 0); if (fread(p, 4, 8, f) != 8) return 2; fseek(f, p[1], 0); if (fread(PT(p[2]), 1, p[4], f) != p[4]) return 2; fclose(f); }
    static unsigned char a[A1 - A0], a2[A1 - A0], t[T1 - T0], t2[T1 - T0], game[T1 - T0]; memcpy(game, PT(T0), sizeof game); u32 l1[64]; long bad = 0, modes[3] = {}, ids[5] = {}, off = 0, dirs = 0; const long n = atol(v[2]);
    dc_vu0_vf[0][3] = 1;
    for (long it = 0; it < n; it++) {
        fesetround(FE_TONEAREST); memcpy(PT(T0), game, sizeof game); for (u32 k = A0; k < A1; k += 4) M32(k) = rnd();
        for (int i = 0; i < 8; i++) {
            const u32 l = L + 0x84 * i; static const u32 ty[6] = {1, 4, 8, 16, 32, 2}, o[3] = {0, 1, 4}; M32(l) = rnd() % 4 == 0 ? 1 : rnd() % 9 ? 0 : 2; M32(l + 4) = ty[rnd() % 6]; M32(l + 8) = rnd() % 3 ? 0 : rnd() % 4; M32(l + 0x6C) = o[rnd() % 3];
            for (u32 k = 0xC; k < 0x60; k += 4) MF(l + k) = rf(k < 0x30 ? 1 : 50); for (u32 k = 0x60; k < 0x6C; k += 4) M32(l + k) = rnd() % 4 ? (int)(rnd() % 200000) - 100000 : rnd() % 9 * 0x4000;
        }
        if (rnd() % 3 == 0) { for (int e = 0; e < 2; e++) for (int k = 1; k < 6; k++) M32(0x768C30 + 32 * e + 4 * k) = rnd() % 4; M32(0x768C70) = rnd() % 5; }
        const int one = rnd() % 5 == 0; memcpy(a, PT(A0), sizeof a); memcpy(t, PT(T0), sizeof t); _mm_setcsr(_mm_getcsr() | 0x8040); fesetround(FE_TOWARDZERO);
        nl = at_ = 0; if (one) orig_0051F240(); else orig_005202F0(); const u32 n1 = nl; memcpy(l1, lg, sizeof lg); memcpy(a2, PT(A0), sizeof a); memcpy(t2, PT(T0), sizeof t);
        memcpy(PT(A0), a, sizeof a); memcpy(PT(T0), t, sizeof t); nl = at_ = 0; if (one) func_0051F240(); else func_005202F0();
        off += one; modes[M32(0x89C684) % 3]++; ids[M32(0x89C6A0) & 3]++; for (int i = 0; i < 8; i++) dirs += M32(L + 0x84 * i) == 1;
        if (n1 != nl || memcmp(l1, lg, 4 * nl) || memcmp(a2, PT(A0), sizeof a) || memcmp(t2, PT(T0), sizeof t)) {
            u32 k = 0; while (k < sizeof a && a2[k] == *(unsigned char *)PT(A0 + k)) k++; u32 j = 0; while (j < sizeof t && t2[j] == *(unsigned char *)PT(T0 + j)) j++;
            if (bad++ < 5) printf("case %ld (%s): calls %u / %u, first other byte %x (%x / %x), table %x\n", it, one ? "reset" : "lights", nl, n1, A0 + k, k < sizeof a ? M32((A0 + k) & ~3u) : 0, k < sizeof a ? *(u32 *)(a2 + (k & ~3u)) : 0, T0 + j);
        }
    }
    printf("test_lights: %ld calls (%ld resets), %ld differ; lights on %ld, mode 0-2: %ld %ld %ld, program 0-3: %ld %ld %ld %ld\n", n, off, bad, dirs, modes[0], modes[1], modes[2], ids[0], ids[1], ids[2], ids[3]); return bad != 0;
}
