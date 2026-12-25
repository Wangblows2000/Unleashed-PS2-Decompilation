/* harness of test_frustum.sh */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
f32 func_0067B358(f32 x) { return tanf(x); }
f32 func_00516E20(f32 x) { return 1.0f / sqrtf(fabsf(x)); }
f32 func_00518920(u32 a) { if (a != 0x8000) puts("angle"); return -0.0f; }   /* the game's table at 0x816C10: 0 ... 1 */
f32 func_005189C0(u32 a) { if (a != 0x8000) puts("angle"); return -1.0f; }
void *mips_resolve(u32) { puts("resolve"); return 0; }
void mips_trap_insn(const char *, const char *) { puts("trap"); }
void mips_bad_jump(const char *, u32) { puts("jump"); }
void orig_0029DA80(u32), func_0029DA80(u32);
}
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 20001) - 10000) * 1e-4f * s; }
int main() {
    const u32 C = 0x30000000u; static u32 q[3][0x60];
    if (mmap(PT(C), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    if (mmap(PT(0x870000), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO); M32(0x87009C) = 0x38C90FDB;
    long bad = 0, rigid = 0, sing = 0; const int N = 400000;
    for (int n = 0; n < N; n++) {
        for (u32 i = 0; i < 0x60; i++) M32(C + 4 * i) = rnd();
        f32 *m = (f32 *)PT(C + 0x100);
        if (n % 4) {   /* view matrix: a turn (some about one axis only: zeros) and a move */
            const f32 a = n % 8 < 3 ? 0 : rf(3.2f), b = n % 16 < 5 ? 0 : rf(3.2f), ca = cosf(a), sa = sinf(a), cb = cosf(b), sb = sinf(b);
            const f32 r[12] = { cb, sa * sb, ca * sb, 0, ca, -sa, -sb, sa * cb, ca * cb, rf(5000), rf(900), rf(5000) };
            for (int i = 0; i < 4; i++) for (int j = 0; j < 3; j++) m[4 * i + j] = r[3 * i + j];
            rigid++;
        } else for (int i = 0; i < 16; i++) m[i] = rnd() % 6 ? rf(i > 11 ? 4000 : 2) : 0;
        M32(C + 0x9C) = n % 9 ? 2000 + rnd() % 20000 : rnd() % 65536; FA(C + 0xA0) = 0.75f + rf(0.6f); FA(C + 0xA4) = rf(10); FA(C + 0xA8) = rf(20000);
        const f32 det = m[10] * (m[0] * m[5]) + m[2] * (m[4] * m[9]) + m[6] * (m[8] * m[1]) - m[6] * (m[0] * m[9]) - m[10] * (m[4] * m[1]) - m[2] * (m[8] * m[5]);
        if (det == 0) { sing++; continue; }   /* the original reads its unset stack */
        memcpy(q[0], PT(C), sizeof q[0]);
        for (int s = 0; s < 2; s++) { memcpy(PT(C), q[0], sizeof q[0]); if (s) func_0029DA80(C); else orig_0029DA80(C); memcpy(q[1 + s], PT(C), sizeof q[0]); }
        if (memcmp(q[1], q[2], sizeof q[1])) if (!bad++) for (u32 i = 0; i < 0x60; i++) if (q[1][i] != q[2][i]) printf("  run %d + %x: %08x %08x\n", n, 4 * i, q[1][i], q[2][i]);
    }
    printf("view planes 29DA80: mismatches %ld of %d (rigid %ld, singular left out %ld)\n", bad, N, rigid, sing);
    return bad != 0;
}
