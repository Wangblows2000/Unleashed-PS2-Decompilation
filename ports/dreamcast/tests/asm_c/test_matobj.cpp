/* The matrix object wrappers of src/platform/dc_matobj.c == the translated originals (tests/asm_c/test_matobj.sh): the same matrices, matrix
 * stack and VU0 vf10 (the one register that is kept, dc_mat4.c) for random matrices, angles and quaternions (zero ones too), targets that are
 * also a source, unaligned ones. Both sides call the translated 0x5182E0 / 0x5184C0 / 0x520C60 / 0x520D60 / 0x51CD20. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef uint8_t u8; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define SCR 0x00900000u
#define STK 0x00900800u
#define SBUF 0x00901000u
#define SZ 0x2000u
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
#define FNS X(001FA490) X(001FA500) X(001FA2C0) X(001F9F50) X(001FA1B0) X(001F8A30) X(001F9E80) X(000FEE10) X(000FEE50) X(000FEE90) X(000FF060) \
            X(000FF040) X(0051CD10)
#define X(n) u32 func_##n(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32); u32 __wrap_func_##n(u32, u32, u32);
FNS
#undef X
u32 Matrix4_Multiply(u32, u32, u32);
u32 func_005184C0(u32 a, u32 b, u32 c) { return Matrix4_Multiply(a, b, c); }
}
typedef u32 (*ofn)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32); typedef u32 (*nfn)(u32, u32, u32);
static const struct { const char *name; ofn o; nfn n; } F[] = {
#define X(n) { #n, func_##n, __wrap_func_##n },
FNS
#undef X
};
enum { NF = sizeof F / sizeof *F };
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rflt(void) { switch (rnd() % 24) { case 0: return 0.0f; case 1: return -0.0f; case 2: return 1.0f; case 3: return 1e-23f; case 4: return 1e15f;
    default: return ((f32)(int)(rnd() % 20001) - 10000.0f) / (f32)(1 + rnd() % 997); } }
int main(void) {
    if (mmap((void *)0x00700000ul, 0x00A00000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)0x00700000ul) return 2;
    static u8 s0[SZ], s1[SZ], s2[SZ]; f32 v0[32][4], v1[4];
    long bad = 0, unit = 0; const long N = 260000;
    rs = 77; for (u32 a = 0x00816000u; a < 0x00818000u; a += 4) MF(a) = rflt();
    for (u32 k = 0; k < 16; k++) { MF(0x007C2DE0u + 4 * k) = k % 5 ? 0.0f : 1.0f; MF(0x00759E40u + 4 * k) = k % 5 ? 0.0f : 1.0f; }
    for (long it = 1; it <= N; it++) {
        rs = (u64)it * 0x9E3779B97F4A7C15ull + 5;
        for (u32 k = 0; k < SZ; k += 4) MF(SCR + k) = rflt();
        const int f = it % NF; const u32 cnt = rnd() % 9;
        M32(0x00872D78u) = STK; M32(STK) = 8; M32(STK + 4) = cnt; M32(STK + 0xC) = SBUF + 0x40 * cnt;
        u32 a = SCR + 0x40 * (rnd() % 8) + (rnd() % 8 ? 0 : 4), b = SCR + 0x40 * (rnd() % 8), c = SCR + 0x40 * (rnd() % 8);
        if (f >= 7 && f <= 9 && rnd() % 8 == 0) a = M32(STK + 0xC);
        if (f == 2 || f == 3) b = rnd() % 3 ? rnd() & 0xFFFF : rnd();
        if (f >= 4 && f <= 6 && rnd() % 4 == 0) { for (u32 k = 0; k < 16; k += 4) MF(b + k) = rnd() % 2 ? 0.0f : -0.0f; unit++; }
        if (f == 12) a = STK;
        for (int k = 0; k < 32; k++) for (int l = 0; l < 4; l++) dc_vu0_vf[k][l] = k ? rflt() : l == 3;
        memcpy(v0, dc_vu0_vf, sizeof v0); memcpy(s0, (void *)(uintptr_t)SCR, SZ);
        h_sp = 0; F[f].o(a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        memcpy(s1, (void *)(uintptr_t)SCR, SZ); memcpy(v1, dc_vu0_vf[10], 16);
        memcpy((void *)(uintptr_t)SCR, s0, SZ); memcpy(dc_vu0_vf, v0, sizeof v0);
        h_sp = 0; F[f].n(a, b, c);
        memcpy(s2, (void *)(uintptr_t)SCR, SZ);
        const int d = memcmp(s1, s2, SZ) != 0, v = memcmp(v1, dc_vu0_vf[10], 16) != 0;
        if ((d || v) && bad++ < 8) printf("test_matobj: %s MISMATCH case %ld: memory %d, vf10 %d\n", F[f].name, it, d, v);
    }
    printf("test_matobj: %ld calls of %d functions, %ld with a zero quaternion, %s (%ld mismatches)\n", N, (int)NF, unit, bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
