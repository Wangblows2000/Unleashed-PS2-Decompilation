/* harness of test_emit.sh */
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <initializer_list>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define HEAP 0x30000000u
#define PT(a) ((void *)(uintptr_t)(a))
#define M32(a) (*(u32 *)PT(a))
#define FA(a) (*(f32 *)PT(a))
static u32 lg[8192], nl; static u64 cs;
static u32 cr(void) { cs = cs * 6364136223846793005ull + 1442695040888963407ull; return (u32)(cs >> 33); }
static void L(u32 x) { if (nl < 8192) lg[nl++] = x; }
static f32 f_cos(u32 a) { return cosf((a & 0xFFFF) * 9.58738e-05f); }
static f32 f_sin(u32 a) { return sinf((a & 0xFFFF) * 9.58738e-05f); }
extern "C" {
u32 dc_mips_argsp; float dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
u32 func_00108500(u32 n) { L(1); L(n); return HEAP + 0x8000; }
u32 func_000FF060(void) { L(2); return 0; }
u32 func_000FF050(void) { L(3); return 0; }
u32 func_000FEE10(u32 m) { L(4); L(m); for (int j = 0; j < 16; j++) M32(m + 4 * j) = cr(); return 0; }
u32 func_001020D0(u32 a, u32 b, u32 c) { L(5); L(a); L(b); L(c); return cr() & 0xFFFF; }
u32 func_001025C0(u32 a, u32 b, u32 c, u32 d) { L(6); L(a); L(b); L(c); L(d); return cr(); }
f32 func_0067B358(f32 x) { return tanf(x); }
f32 func_0067B090(f32 x) { return floorf(x); }
u32 func_00680488(void) { u64 *s = (u64 *)PT(M32(0x77F760) + 0xA8); *s = *s * 0x5851F42D4C957F2Dull + 1; return (u32)(*s >> 32) & 0x7FFFFFFFu; }
static void *trig(u32 a) { if (a != 0x5189C0 && a != 0x518920) printf("target %x\n", a); return a == 0x5189C0 ? (void *)f_cos : (void *)f_sin; }
void *mips_resolve(u32 a) { return trig(a); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return trig(a); }
void *dc_ic_miss(void *, u32 a) { return trig(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return trig(a); }
void mips_trap_insn(const char *, const char *) { puts("trap"); }
void mips_bad_jump(const char *, u32) { puts("jump"); }
u32 orig_00102DC0(u32, u32, u32, u32), func_00102DC0(u32, u32, u32, u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 rf(f32 s) { return ((int)(rnd() % 2001) - 1000) * 1e-3f * s; }
#define SIZE 0xC000u
static uint8_t q[3][SIZE]; static u32 l[2][8192], n[2];
int main() {
    if (mmap(PT(HEAP), 0x10000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) return 2;
    for (u32 p : {0x77F000u, 0x870000u}) if (mmap(PT(p), 0x1000, 3, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) return 2;
    fesetround(FE_TOWARDZERO);
    M32(0x8700B8) = 0x38C90FDB; M32(0x870A2C) = 0x3D088880; M32(0x870A28) = 0x41F00000; M32(0x87008C) = 0x3C23D70A; M32(0x870A1C) = 0x5189C0; M32(0x870A20) = 0x518920;
    M32(0x77F760) = HEAP;
    const u32 S = HEAP + 0x200, P = HEAP + 0x400, T = HEAP + 0x1000; long bad = 0, tag[6] = {};
    const int N = 40000;
    for (int i = 0; i < N; i++) {
        for (u32 a = HEAP; a < HEAP + SIZE; a += 4) M32(a) = a < P ? rnd() : 0;
        for (u32 a = P; a < P + 0xC00; a += 4) FA(a) = rnd() % 8 ? rf(4) : 0;
        /* whole numbers: angles, percentages, ranges */
        for (u32 o : {0x210u, 0x214u, 0x26Cu, 0x270u, 0x364u, 0x36Cu, 0x2E0u, 0x2E4u, 0x2E8u, 0x2ECu, 0x2F0u, 0x2F4u, 0x2F8u, 0x2FCu, 0x300u, 0x304u, 0x308u, 0x30Cu}) M32(P + o) = rnd() % 721 - 360;
        auto angle = [] { return rnd() % 4 == 0 ? 0u : rnd() % 3 ? (rnd() % 40 - 20) * 91u : rnd() % 32000 - 16000; };   /* many come again: the native keeps their tangents */
        for (int j = 0; j < 40; j++) { M32(P + 0x428 + 4 * j) = angle(); M32(P + 0x6D0 + 4 * j) = angle(); if (j < 30) M32(P + 0x94C + 4 * j) = angle(); }
        M32(P + 0x168) = rnd() % 4; M32(P + 0x16C) = M32(P + 0x168) + rnd() % 8; M32(P + 0x164) = rnd() % 3; M32(P + 0x278) = 1 + rnd() % 2; M32(P + 0x338) = 1 + rnd() % 3;
        for (u32 o : {0x240u, 0x248u, 0x324u}) { M32(P + o) = rnd() % 8; M32(P + o + 4) = M32(P + o) + rnd() % 32; }
        M32(P + 0x2B0) = rnd(); M32(P + 0x35C) = rnd() & 0xFFFF; FA(P + 0x268) = (rnd() % 200) * 0.02f; if (rnd() % 3 == 0) M32(P + 0x8C0) = 0;
        M32(P + 0x310) = rnd() & 1; M32(P + 0x32C) = rnd() % 5; M32(P + 0x330) = rnd() % 5; M32(P + 0x334) = rnd() & 1; FA(P + 0xBDC) = rnd() % 4 ? (rnd() % 60) * 1.0f : 0.005f; M32(P + 0xBD8) = rnd() % 11;
        struct { u32 time, count, n; } C[3] = {{0x568, 0x608, 4}, {0x810, 0x8B0, 4}, {0x9C4, 0xA3C, 3}};
        for (auto &c : C) for (u32 j = 0; j < c.n; j++) { M32(P + c.count + 4 * j) = rnd() % 11; f32 t = 0; for (int k = 0; k < 10; k++) { FA(P + c.time + 40 * j + 4 * k) = t; t += rnd() % 4 ? (rnd() % 16) * (1 / 64.0f) : (rnd() % 100) * 0.003f; } }
        for (int k = 1; k < 10; k++) FA(P + 0xBB0 + 4 * k) = k * 0.1f + (rnd() % 100) * 0.0009f;
        /* the tables: 3 stages */
        u32 at = T; const u32 v = HEAP + 0x7000;
        M32(S + 0x64) = v; M32(S + 0x68) = v + 0x40; M32(S + 0x74) = v + 0x80; M32(S + 0x78) = v + 0xC0; M32(S + 0x6C) = v + 0x100; M32(S + 0x7C) = v + 0x110; M32(S + 0x70) = v + 0x120; M32(S + 0x80) = v + 0x130;
        for (int k = 0; k < 3; k++) { M32(v + 0x120 + 4 * k) = at; at += 0x540; M32(v + 0x130 + 4 * k) = at; at += 0x540; }
        M32(S + 0xB4) = at; at += 0x540; M32(S + 0x110) = at;
        memcpy(q[0], PT(HEAP), SIZE); const u64 seed = ((u64)rnd() << 32) | rnd(); const u32 a2 = rnd(), a3 = rnd();
        for (int s = 0; s < 2; s++) {
            memcpy(PT(HEAP), q[0], SIZE); nl = 0; cs = seed;
            if (s) func_00102DC0(S, P, a2, a3); else orig_00102DC0(S, P, a2, a3);
            memcpy(q[1 + s], PT(HEAP), SIZE); memcpy(l[s], lg, 4 * nl); n[s] = nl;
        }
        tag[M32(P + 0x164)]++; tag[3 + (M32(P + 0x310) != 0)]++; tag[5] += M32(S + 0x128);
        if (n[0] != n[1] || memcmp(l[0], l[1], 4 * n[0]) || memcmp(q[1], q[2], SIZE)) if (!bad++) {
            printf("run %d: log %u %u\n", i, n[0], n[1]);
            for (u32 j = 0, c = 0; j < n[0] && c < 8; j++) if (l[0][j] != l[1][j]) { printf("  log %u: %08x %08x\n", j, l[0][j], l[1][j]); c++; }
            for (u32 j = 0, c = 0; j < SIZE && c < 16; j += 4) if (memcmp(q[1] + j, q[2] + j, 4)) { printf("  %x (before %08x): %08x %08x\n", j, *(u32 *)(q[0] + j), *(u32 *)(q[1] + j), *(u32 *)(q[2] + j)); c++; }
        }
    }
    printf("emission 102DC0: mismatches %ld of %d (position %ld / %ld / %ld, scroll %ld grid %ld, particles %ld)\n", bad, N, tag[0], tag[1], tag[2], tag[3], tag[4], tag[5]);
    return bad != 0;
}
