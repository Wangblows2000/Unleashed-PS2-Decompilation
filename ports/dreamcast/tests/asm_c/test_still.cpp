/* harness of test_still.sh: the physics step (dc_island.c with the real motions, boxes and broadphase update) on a world of up to 300 bodies, most of them keyframed and
 * at rest, that "the game" pushes, places, turns, re-shapes, marks stale and takes away between the steps. Prints a sum of the whole memory after each half step:
 * the build with the short ways (ki_quiet, ki_placed) and the one without must print the same. */
#include <algorithm>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <vector>
typedef uint32_t u32; typedef float f32; typedef uint8_t u8; typedef uint16_t u16;
#define PT(a) ((void *)(uintptr_t)(a))
#define W(a) (*(volatile u32 *)(uintptr_t)(a))
#define F(a) (*(volatile f32 *)(uintptr_t)(a))
#define B(a) (*(volatile u8 *)(uintptr_t)(a))
#define H(a) (*(volatile u16 *)(uintptr_t)(a))
#define FF f32, f32, f32, f32, f32, f32, f32, f32
#define G16 u32, u32, u32, u32, u32, u32, u32, u32, FF
#define A(p) ((u32)(uintptr_t)(p))
static u32 seed = 1; static u32 rnd() { seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5; return seed; }
static f32 u1() { return (f32)(int)rnd() / 2147483648.0f; }
static u32 sum = 1; static void L(u32 v) { sum = (sum ^ v) * 16777619u; sum ^= sum >> 15; }
extern "C" {
long t_skip, t_placed; u32 dc_px_on; volatile u32 dc_mips_argsp;
static u8 stk[1 << 16] __attribute__((aligned(16))); u8 *h_frame(unsigned) { return stk + 4096; }
void mips_trap_insn(const char *, const char *f) { printf("trap %s\n", f); exit(1); }
void *mips_resolve(u32 a) { printf("resolve %x\n", a); exit(1); }
void *mips_resolve_w(u32 a, u32, u32, u32) { return (int32_t)(a << 1 | a) < 0 ? PT(a) : mips_resolve(a); }
u32 __wrap_func_005DE980(u32, u32), __wrap_func_00636540(u32, u32), __wrap_func_005CABB0(G16), __wrap_func_00636AB0(G16), __wrap_func_0060A860(G16);
void __wrap_func_005999E0(u32, u32, u32, f32);
u32 func_005CABB0(u32 a, u32 b, u32 c) { return __wrap_func_005CABB0(a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 func_00636AB0(u32 a, u32 b, u32 c, u32 d, u32 e) { return __wrap_func_00636AB0(a, b, c, d, e, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 func_005B6DC0() { return 0; } u32 func_005EA590(u32) { return 0; } u32 func_005DF060(u32) { return 0; } u32 func_005F3800(u32) { return 0; }
u32 func_005EABE0(u32, u32 is) { L(is); return 0; } u32 func_005E34F0(u32, u32, u32) { return 0; } u32 func_005E3170(u32, u32) { return 0; }
u32 func_006372C0(u32, u32 is, u32) { L(is); return 0; } u32 func_005E36B0(u32, u32, u32) { return 0; }
u32 func_006091A0(G16), func_00609290(G16), func_006090A0(G16), func_00609120(G16);
#define PAIR(f, k, x) u32 f(u32 a, u32 b, u32 c, u32 d, u32, u32, u32, u32, FF) { L(k); L(a); L(b); L(x); return 0; }   /* (the last argument is the list: a host address) */
PAIR(func_006091A0, 1, d) PAIR(func_00609290, 2, d) PAIR(func_006090A0, 3, 0) PAIR(func_00609120, 4, 0)
void dc_px_moved(u32 s, u32 ids, u32 n) { L(s); L(W(ids)); L(n); if (W(ids) % 7 == 0) dc_px_on = 0; }
void dc_px_tie(u32 s, const u32 *k) { L(s); for (int i = 0; i < 6; i++) L(k[i]); }
}
#define BASE 0x30000000u
#define SIZE 0x60000u
enum : u32 { WD = BASE, SIM = BASE + 0x400, INP = BASE + 0x500, BP = BASE + 0x600, ST = BASE + 0x700, AL = BASE + 0x740, MON = BASE + 0x780, TK = BASE + 0x7C0, SV = BASE + 0x800, SH = BASE + 0x900, IL = BASE + 0x1000,
             IS = BASE + 0x2000, LI = BASE + 0xA000, HB = BASE + 0xB000, E0 = BASE + 0xD000, STK = BASE + 0x10000, BO = BASE + 0x20000 };
static void turn(u32 b, const f32 *q) {   /* rotation q, the matrix and place that go with it */
    f32 l = sqrtf(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]); if (l == 0) l = 1; const f32 x = q[0] / l, y = q[1] / l, z = q[2] / l, w = q[3] / l;
    const f32 m[12] = { 1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 0, 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 0, 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y), 0 };
    for (int i = 0; i < 12; i++) F(b + 0xE0 + 4 * i) = m[i];
    for (int i = 0; i < 2; i++) { F(b + 0x140 + 16 * i) = x; F(b + 0x144 + 16 * i) = y; F(b + 0x148 + 16 * i) = z; F(b + 0x14C + 16 * i) = w; }
}
static void place(u32 b) { for (int i = 0; i < 3; i++) { const f32 v = u1() * 200.0f; F(b + 0x110 + 4 * i) = F(b + 0x120 + 4 * i) = F(b + 0x130 + 4 * i) = v; } }
static void out(char c) { const u32 *p = (const u32 *)PT(BASE); u32 s = sum; for (u32 i = 0; i < SIZE / 4; i++) if (i - (SV - BASE) / 4 >= 64 /* host addresses */) s = (s ^ p[i]) * 16777619u, s ^= s >> 15; printf("%c %08x\n", c, s); }
int main(int argc, char **argv) {
    FILE *f = fopen(argv[1], "rb"); if (!f) { perror(argv[1]); return 2; }
    if (mmap(PT(0xD0000), 0xF30000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    u32 eh[13]; fread(eh, 4, 13, f); const u32 po = eh[7], pn = eh[11] & 0xFFFF;
    for (u32 i = 0; i < pn; i++) { u32 ph[8]; fseek(f, po + 32 * i, SEEK_SET); fread(ph, 4, 8, f); if (ph[0] == 1 && ph[2] >= 0xD0000 && ph[2] + ph[4] < 0x1000000) { fseek(f, ph[1], SEEK_SET); fread(PT(ph[2]), 1, ph[4], f); } }
    if (F(0x76D750) < 2e9f) { printf("the binary is not loaded\n"); return 2; }
    mmap(PT(BASE), SIZE, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    const int worlds = atoi(argv[2]), steps = 40;
    for (int wo = 0; wo < worlds; wo++) {
        seed = 77 + 1000003u * wo; memset(PT(BASE), 0, SIZE); dc_px_on = 0;
        const int n = wo % 5 == 4 ? 257 + rnd() % 44 : 1 + rnd() % 60;
        W(0x872F58) = AL; W(AL + 12) = W(AL + 0x14) = STK; W(AL + 0x18) = STK + 0x10000; W(AL) = SV + 0x80; W(0x872F68) = MON; W(MON + 4) = 1; W(0x872F64) = TK; W(TK) = SV + 0x80;
        extern u32 back(u32, u32); W(SV + 0x80 + 0x20) = A(back);
        W(SIM + 8) = WD; W(WD + 0x28) = IL; W(WD + 0x2C) = n; W(WD + 0x54) = BP; W(WD + 0x6C) = INP; W(WD + 0x2FC) = 64; W(WD + 0x88) = 1;
        F(WD + 0x14) = -9.8f; F(WD + 0x2C0) = 1; W(WD + 0x2B4) = 1; F(ST + 8) = 1 / 60.0f; F(ST + 12) = 60.0f;
        for (int i = 0; i < 4; i++) { W(WD + 0x1A0 + 292) = 0; }
        for (int c = 0; c < 8; c++) { F(WD + 0x1A0 + 28 * c + 100 + 0x10) = 0.01f; F(WD + 0x1A0 + 28 * c + 100 + 0x14) = 0.01f; H(WD + 0x1A0 + 28 * c + 100 + 0x18) = H(WD + 0x1A0 + 28 * c + 100 + 0x1A) = 0x3C00; }
        F(INP + 4) = 0.1f; for (int i = 0; i < 3; i++) F(INP + 0x20 + 4 * i) = F(INP + 0x30 + 4 * i) = 512.0f, F(INP + 0x40 + 4 * i) = 2097152.0f;
        W(SV + 0x24) = A(__wrap_func_005999E0);
        for (int i = 0; i < 6; i++) { const u32 s = SH + 0x40 * i; W(s) = SV; F(s + 16) = 0.05f; for (int k = 0; k < 3; k++) F(s + 32 + 4 * k) = 0.5f + (rnd() % 100) * 0.05f, F(s + 48 + 4 * k) = rnd() % 2 ? u1() : 0.0f; }
        W(BP) = 0x861130; extern u32 upd(G16); W(0x861130 + 0x34) = A(__wrap_func_0060A860); W(BP + 0xA0) = HB; for (int k = 0; k < 3; k++) W(BP + 0xAC + 12 * k) = E0 + 0x1000 * k;
        for (int i = 0; i < n; i++) {
            const u32 b = BO + 0x200 * i, is = IS + 0x60 * i; W(IL + 4 * i) = is; W(is + 0x18) = WD; W(is + 0x4C) = LI + 4 * i; W(is + 0x50) = 1; W(LI + 4 * i) = b;
            W(b + 0x10) = SH + 0x40 * (rnd() % 6); W(b + 0x24) = i; W(b + 0x28) = 1; B(b + 0xD8) = rnd() % 10 ? 6 : rnd() % 2 ? 3 : 7; if (i == 5 && rnd() % 2) W(is + 0x18) = WD, B(is + 0x28) = 4;
            const f32 q[4] = { u1(), u1(), u1(), u1() }, q0[4] = { 0, 0, 0, 1 }; turn(b, rnd() % 2 ? q : q0); place(b); F(b + 0x180) = 4.0f; F(b + 0x184) = 0.05f; F(b + 0x188) = 0.05f; B(b + 0x18C) = B(b + 0x18D) = 0x80 | rnd() % 64;
            for (int k = 0; k < 3; k++) F(b + 0x160 + 4 * k) = rnd() % 4 ? 0.0f : u1();
        }
        for (int t = 0; t < steps; t++) {
            F(ST) = t / 60.0f; F(ST + 4) = (t + 1) / 60.0f;
            for (int i = 0; t && i < n; i++) if (rnd() % 24 == 0) {   /* the game */
                const u32 b = BO + 0x200 * i;
                switch (rnd() % 13) {
                case 0: for (int k = 0; k < 3; k++) F(b + 0x1A0 + 4 * k) = u1() * 5; break;
                case 1: for (int k = 0; k < 3; k++) F(b + 0x1B0 + 4 * k) = u1() * 2; break;
                case 2: case 3: case 4: for (int k = 0; k < 8; k++) W(b + 0x1A0 + 4 * k) = rnd() % 9 ? 0 : 0x80000000u; break;
                case 5: place(b); break;
                case 6: { const f32 q[4] = { u1(), u1(), u1(), u1() }; turn(b, q); } break;
                case 7: { const int r = rnd() % 3, a = (r + 1) % 3, c = (r + 2) % 3; for (int k = 0; k < 3; k++) W(b + 0xE0 + 16 * a + 4 * k) ^= 1u << 31, W(b + 0xE0 + 16 * c + 4 * k) ^= 1u << 31; } break;   /* half a turn: signs only */
                case 8: W(b + 0x40) = W(b + 0x30) - 1; break;
                case 9: F(W(b + 0x10) + 32 + 4 * (rnd() % 3)) = 0.5f + (rnd() % 100) * 0.05f; break;
                case 10: W(b + 0x10) = SH + 0x40 * (rnd() % 6); break;
                case 11: B(b + 0xD8) = rnd() % 4 ? 6 : 3; break;
                case 12: W(b + 0x30 + 4 * (rnd() % 8)) ^= 1u << rnd() % 32; if (W(b + 0x40) < W(b + 0x30)) W(b + 0x40) = W(b + 0x30) - 1; break;
                }
            }
            if (t && rnd() % 9 == 0) F(INP + 4) = 0.1f + (rnd() % 4) * 0.01f;
            if (t && rnd() % 9 == 0) F(ST + 12) = rnd() % 2 ? 60.0f : 30.0f;
            if (t && rnd() % 4 == 0) { const int i = rnd() % n, j = rnd() % n; const u32 x = W(IL + 4 * i); W(IL + 4 * i) = W(IL + 4 * j); W(IL + 4 * j) = x; }
            if (t && rnd() % 3 == 0) dc_px_on = 1;
            __wrap_func_005DE980(SIM, ST); out('m');
            if (!t && W(BO + 0x40) <= W(BO + 0x30)) { printf("no box\n"); return 2; }
            if (!t) for (int k = 0; k < 3; k++) {   /* the edge lists, from the first boxes */
                std::vector<std::pair<u32, u32>> v;
                for (int i = 0; i < n; i++) for (int e = 0; e < 2; e++) v.push_back({ e ? (W(BO + 0x200 * i + 0x40 + 4 * k) >> 15 & 0xFFFF) | 1 : W(BO + 0x200 * i + 0x30 + 4 * k) >> 15 & 0xFFFE, (u32)(i << 1 | e) });
                std::stable_sort(v.begin(), v.end(), [](const std::pair<u32, u32> &x, const std::pair<u32, u32> &y) { return x.first < y.first; });
                const u32 l = E0 + 0x1000 * k; static const int at[3][2] = { { 8, 10 }, { 0, 4 }, { 2, 6 } }; H(l + 2) = 0xFFFF; W(l + 4 * (v.size() + 1)) = 0xFFFFFFFFu;
                for (u32 i = 0; i < v.size(); i++) { H(l + 4 * i + 4) = v[i].first; H(l + 4 * i + 6) = v[i].second >> 1; H(HB + 16 * (v[i].second >> 1) + at[k][v[i].second & 1]) = i + 1; }
            }
            if (rnd() % 5 == 0) { const u32 b = BO + 0x200 * (rnd() % n), id = STK + 0x8000, bx = STK + 0x8010; W(id) = b + 0x24; for (int k = 0; k < 8; k++) W(bx + 4 * k) = W(b + 0x30 + 4 * k); W(bx) -= (rnd() % 9) << 16; if (W(bx) < W(b + 0x40)) __wrap_func_0060A860(BP, id, bx, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }   /* another update of one handle */
            __wrap_func_00636540(SIM, ST); memset(PT(STK), 0, 0x10000); memset(PT(HB - 0x100), 0, 0x40); out('c');
            dc_px_on = 0;
        }
    }
    fprintf(stderr, "%ld bodies stood still, %ld were in place\n", t_skip, t_placed);
}
u32 back(u32, u32) { return 0; }
