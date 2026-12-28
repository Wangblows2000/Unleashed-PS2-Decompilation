/* harness of test_emitpos.sh: random parameters, directions (with null and axis-parallel ones) and top matrices; compared bit by bit: the matrix
 * stack up to its top, the generator, the parameters. */
#include <fenv.h>
#include <initializer_list>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef float f32;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define H 0x30000000u
static f32 f_cos(u32 a) { return cosf((a & 0xFFFF) * 9.58738e-05f); }
static f32 f_sin(u32 a) { return sinf((a & 0xFFFF) * 9.58738e-05f); }
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4] = {{0, 0, 0, 1}}, dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
f32 func_0067B4B8(f32 y, f32 x) { return atan2f(y, x); }
u32 func_00680488(void) { u64 *s = (u64 *)PT(W(0x77F760) + 0xA8); *s = *s * 0x5851F42D4C957F2Dull + 1; return (u32)(*s >> 32) & 0x7FFFFFFFu; }
u32 func_00680FD0(u32, u32) { abort(); }
f32 func_00518920(u32 a) { return f_sin(a); }
static void *trg(u32 a) { if (a != 0x5189C0 && a != 0x518920) { printf("target %x\n", a); abort(); } return a == 0x5189C0 ? (void *)f_cos : (void *)f_sin; }
void *mips_resolve(u32 a) { return trg(a); } void *mips_resolve_w(u32 a, u32, u32, u32) { return trg(a); }
void *dc_ic_miss(void *, u32 a) { return trg(a); } void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return trg(a); }
void mips_trap_insn(const char *, const char *) { abort(); } void mips_bad_jump(const char *, u32) { abort(); }
static u32 room;
u32 func_00108500(u32 n) { W(H + 0x2F00) = n; return room; }   /* the size is compared */
u32 func_0067ECC8(u32 d, u32 v, u32 n) { if (n > 0x400) abort(); memset(PT(d), v, n); return d; }
u32 orig_00104E30(u32, u32), func_00104E30(u32, u32);
u32 orig_001025C0(u32, u32, u32, u32), func_001025C0(u32, u32, u32, u32);
u32 orig_005186D0(u32, u32, u32), orig_00518650(u32, u32, u32), orig_00518750(u32, u32, u32);
u32 func_005186D0(u32 d, u32 m, s32 a) { return orig_005186D0(d, m, a); }
u32 func_00518650(u32 d, u32 m, s32 a) { return orig_00518650(d, m, a); }
u32 func_00518750(u32 d, u32 m, s32 a) { return orig_00518750(d, m, a); }
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 20001) - 10000) * 1e-4f * s; }
int main(int c, char **v) {
    if (mmap(PT(H), 0x3000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 a : {0x759000u, 0x768000u, 0x77F000u, 0x816000u, 0x817000u, 0x870000u, 0x872000u}) if (mmap(PT(a), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    for (int i = 0; i <= 0x400; i++) F(0x816C10 + 4 * i) = sinf(i * (float)M_PI / 2048);   /* the sine table and the 16 steps between */
    for (int i = 0; i < 16; i++) { F(0x768BB0 + 4 * i) = i / 16.0f; W(0x759E40 + 4 * i) = i % 5 ? 0 : 0x3F800000; }
    fesetround(FE_TOWARDZERO);
    W(0x870078) = 0x3DCCCCCD; W(0x8700B4) = 0x4622F983; W(0x870A1C) = 0x5189C0; W(0x870A20) = 0x518920; W(0x77F760) = H; 
    const u32 K = H + 0x200, M = H + 0x1000, P = H + 0x400, A = H + 0x300, B = H + 0x310; W(0x872D78) = K;
    const long N = c > 1 ? atol(v[1]) : 20000; long bad = 0, nan = 0; static uint8_t m0[0x3000], m1[0x3000];
    for (long i = 0; i < N && bad < 5; i++) {
        for (u32 a = H; a < H + 0x1100; a += 4) W(a) = 0;
        for (int k = 0; k < 16; k++) F(M + 0x80 + 4 * k) = k % 4 == 3 ? (k == 15 ? 1.0f : 0.0f) : rf(k < 12 ? 1.0f : 300.0f);
        W(K) = 16; W(K + 4) = 2; W(K + 8) = M; W(K + 12) = M + 0x80;
        W(H + 0xA8) = rnd(); W(H + 0xAC) = rnd();
        for (int k = 0; k < 3; k++) { F(A + 4 * k) = rnd() % 4 ? rf(2) : 0; F(B + 4 * k) = rnd() % 4 ? rf(2) : 0; }
        for (u32 o : {0x178u, 0x188u, 0x18Cu, 0x190u, 0x194u}) W(P + o) = rnd() % 5 ? rnd() % 361 : 0;
        F(P + 0x17C) = rnd() % 4 ? rf(8) : 0; F(P + 0x180) = rnd() % 4 ? rf(8) : 0; W(P + 0x170) = rnd() % 2; W(P + 0x174) = rnd() % 3; W(P + 0x184) = rnd() % 3;
        for (u32 o : {0x198u, 0x19Cu, 0x1A0u, 0x1A4u}) F(P + o) = 1 + rf(1);
        const u32 a2 = W(P + 0x174) == 1 || W(P + 0x184) || rnd() % 9 ? A : A, a3 = B;
        memcpy(m0, PT(H), 0x3000);
        for (int s = 0; s < 2; s++) { memcpy(PT(H), m0, 0x3000); s ? func_001025C0(H, P, a2, a3) : orig_001025C0(H, P, a2, a3); if (!s) memcpy(m1, PT(H), 0x3000); }
        if (F(M + 0x80) != F(M + 0x80)) nan++;
        if (memcmp(m1, PT(H), 0x10C0)) {   /* above the top: what the original's pushes left */
            bad++; printf("FAIL %ld (round %u, axis %u, way %u)\n", i, W(P + 0x170), W(P + 0x174), W(P + 0x184));
            for (u32 j = 0, n = 0; j < 0x10C0 && n < 17; j += 4) if (*(u32 *)(m1 + j) != W(H + j)) { printf("  %x: %g %g (before %g)\n", j, *(f32 *)(m1 + j), F(H + j), *(f32 *)(m0 + j)); n++; }
        }
    }
    W(0x759EA0 + 0x10) = 0; for (int i = 0; i < 12; i++) W(0x759EB0 + 4 * i) = i != 7; long most = 0;
    for (long i = 0; i < N && bad < 5; i++) {   /* the memory: 1 .. 3 stages, 0 .. 10 keys a channel */
        for (u32 a = H; a < H + 0x3000; a += 4) W(a) = a < H + 0x200 || a >= H + 0x1000 ? 0x11111111u : 0;
        W(P + 0x278) = 1 + rnd() % 2; W(P + 0x338) = rnd() % 4; W(P + 0xBD8) = rnd() % 11; room = rnd() % 20 ? H + 0x1000 : 0;
        struct { u32 time, count, n; } C[3] = {{0x568, 0x608, 4}, {0x810, 0x8B0, 4}, {0x9C4, 0xA3C, 3}};
        for (auto &c : C) for (u32 j = 0; j < c.n; j++) { W(P + c.count + 4 * j) = rnd() % 11; f32 t = 0; for (int k = 0; k < 10; k++) { F(P + c.time + 40 * j + 4 * k) = t; t += rnd() % 4 ? (rnd() % 16) * (1 / 64.0f) : (rnd() % 100) * 0.003f; } }
        memcpy(m0, PT(H), 0x3000);
        for (int s = 0; s < 2; s++) { memcpy(PT(H), m0, 0x3000); s ? func_00104E30(H, P) : orig_00104E30(H, P); if (!s) memcpy(m1, PT(H), 0x3000); }
        if (room && W(H + 0x110) - W(H + 0xB4) == 20 * 64) most++;
        if (memcmp(m1, PT(H), 0x3000)) { bad++; printf("FAIL memory %ld\n", i); for (u32 j = 0, n = 0; j < 0x3000 && n < 12; j += 4) if (*(u32 *)(m1 + j) != W(H + j)) { printf("  %x: %x %x\n", j, *(u32 *)(m1 + j), W(H + j)); n++; } }
    }
    printf("test_emitpos: %ld emissions, %ld with 20 keys\n", N, most);
    printf("test_emitpos: %ld cases, %ld wrong, %ld not a number\n", N, bad, nan);
    return bad != 0;
}
