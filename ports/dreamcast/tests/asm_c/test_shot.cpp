/* Host check of the short way for stored shots (src/platform/dc_island.c __wrap_func_001FBDD0; tests/asm_c/test_shot.sh): poses sent through 0x1FBDD0 to
 * switched-off, fixed and moving bodies on the translated originals of SLUS_218.46, with everything the call asks changed now and then. After every call all
 * memory of the world must be what it is when every call goes the whole way. World as tests/asm_c/test_setpose.cpp. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <algorithm>
#include <vector>
#include <sys/mman.h>
typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef uint8_t u8; typedef uint16_t u16;
#define W32(a) (*(u32 *)(uintptr_t)(a))
#define W16(a) (*(u16 *)(uintptr_t)(a))
#define W8(a) (*(u8 *)(uintptr_t)(a))
#define FL(a) (*(f32 *)(uintptr_t)(a))
typedef u32 (*fn_t)(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
#define ARGS u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define F8 0, 0, 0, 0, 0, 0, 0, 0
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
typedef struct { volatile u32 key; void *volatile fn; } dc_ic_t;
dc_ic_t dc_rmemo[1024];
#define X(n) u32 func_##n(ARGS);
#include "shot_fns.h"
#undef X
}
static u32 rs;
static u32 rnd(void) { rs = rs * 1664525u + 1013904223u; return (rs >> 8) ^ (rs >> 20); }
static f32 frnd(f32 a, f32 b) { return a + (b - a) * (f32)(rnd() & 0xFFFF) / 65535.0f; }
/* ---- memory: the PS2 data window, and an arena for the world ---- */
#define LO 0x00700000u
#define HI 0x01100000u
static u32 heap;
static u32 al(u32 n) { u32 p = heap; heap += (n + 15) & ~15u; if (heap > 0x00D00000u) { fprintf(stderr, "arena\n"); exit(3); } memset((void *)(uintptr_t)p, 0, n); return p; }
extern "C" {
static u32 theap = 0x00E00000u;   /* Havok allocator: what a call takes it gives back (the hash map of func_005DF450) */
u32 func_00552A30(ARGS) { const u32 p = theap; theap += (a1 + 15) & ~15u; if (theap > 0x00F00000u) exit(3); memset((void *)(uintptr_t)p, 0, a1); return p; }
u32 func_00552AF0(ARGS) { return 0; }
u32 func_00552630(ARGS) { return 0; }
u32 func_0067EB10(ARGS) { memcpy((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2); return a0; }
static u32 trap(const char *w) { printf("TRAP %s\n", w); fflush(stdout); exit(4); }
u32 func_005F3820(ARGS) { return trap("queued"); }
u32 func_005F3800(ARGS) { return trap("run queue"); }
u32 func_006153C0(ARGS) { return trap("lock"); }
u32 func_006153D0(ARGS) { return trap("unlock"); }
u32 func_0067D008(ARGS) { return trap("fprintf"); }
u32 func_0067B560(ARGS) { return trap("abort"); }
void mips_bad_jump(const char *f, u32) { trap(f); }
void mips_trap_insn(const char *, const char *f) { trap(f); }
}

#define V_SHAPE 0x01000000u
#define C_AABB 0x01001000u
#define V_LIS 0x01000080u
#define C_LIS 0x01001010u
#define V_MEM 0x01000140u
#define C_MEM 0x01001030u
#define V_EV 0x010000C0u
#define C_EV 0x01001020u
static u32 W, SAP, SIM, CFG;
static u32 heard;
static u32 f_aabb(ARGS) {   /* (shape, transform, out; f12 tolerance) */
    for (int k = 0; k < 3; k++) {
        f32 r = f12; for (int j = 0; j < 3; j++) r += FL(a0 + 0x20 + 4 * j) * fabsf(FL(a1 + 16 * j + 4 * k));
        const f32 c = FL(a1 + 0x30 + 4 * k); FL(a2 + 4 * k) = c - r; FL(a2 + 0x10 + 4 * k) = c + r;
    }
    FL(a2 + 0xC) = 0; FL(a2 + 0x1C) = 0;
    return 0;
}
static u32 f_lis(ARGS) { heard++; W32(a0 + 4)++; return 0; }
static u32 f_mem(ARGS) { W8(a0) = 1; return 0; }   /* room for the pairs: yes */
static u32 f_ev(ARGS) { heard++; W32(a0 + 4)++; return 0; }
extern "C" {   /* pair calls: what they are given; activation of a moving body: counted */
u32 func_005838C0(ARGS) { return 0; }
static u32 pairs(u32 p, u32 n) { for (u32 i = 0; i < 2 * n; i++) heard = (heard ^ W32(p + 4 * i)) * 16777619u; return 0; }
u32 func_00583840(ARGS) { return pairs(a1, a2); }
u32 func_00583770(ARGS) { return pairs(a1, a2); }
u32 func_005EAC80(ARGS) { heard++; return 0; }
u32 func_006379E0(ARGS) { return trap("several bodies"); }
u32 func_005CD2A0(ARGS) { return trap("contact"); }
u32 func_005FF680(ARGS) { return trap("contact"); }
u32 func_0067B4A0(ARGS) { return trap("0067B4A0"); }
}
extern "C" { u32 func_0055A1D0(ARGS) { return 7; } uint32_t dc_px_on, dc_sw_key; }
extern "C" void *mips_resolve(u32 a) {
    switch (a) {
#define X(n) case 0x##n##u: return (void *)func_##n;
#include "shot_fns.h"
#undef X
    case C_AABB: return (void *)f_aabb; case C_LIS: return (void *)f_lis; case C_EV: return (void *)f_ev; case C_MEM: return (void *)f_mem;
    }
    fprintf(stderr, "no function for %08x\n", a); exit(3);
}
extern "C" {
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(dc_ic_t *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(dc_ic_t *, u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static u32 quant(f32 v, u32 i, bool hi) {   /* func_006093C0's key */
    v = (v + FL(SAP + (hi ? 0x50 : 0x40) + 4 * i)) * FL(SAP + 0x60 + 4 * i);
    v = std::min(v, FL(0x007792A0u + 4 * i)); v = std::max(v, FL(0x0081CB90u + 4 * i));
    v += FL(0x00826ED0u + 4 * i);
    u32 u; memcpy(&u, &v, 4); u = (u >> 7) & 0xFFFF;
    return hi ? u | 1 : u & ~1u;
}
struct Han { u32 h; f32 lo[3], hi[3]; };
static void build(std::vector<Han> &H) {   /* the broadphase of these handles: ids 1.., object 0 = both list ends */
    static const u32 fl[3] = { 8, 0, 2 }, fh[3] = { 0xA, 4, 6 };
    const u32 n = (u32)H.size() + 1, hb = al(16 * 1024);
    W32(SAP + 0xA0) = hb; W32(SAP + 0xA4) = n; W32(SAP + 0xA8) = 1024;
    for (u32 i = 1; i < n; i++) { W32(H[i - 1].h) = i; W32(hb + 16 * i + 0xC) = H[i - 1].h; }
    for (u32 a = 0; a < 3; a++) {
        std::vector<std::pair<u32, u32>> e;
        for (u32 i = 1; i < n; i++) { e.push_back({ quant(H[i - 1].lo[a], a, false), i }); e.push_back({ quant(H[i - 1].hi[a], a, true), i }); }
        std::stable_sort(e.begin(), e.end(), [](const std::pair<u32, u32> &x, const std::pair<u32, u32> &y) { return x.first < y.first; });
        const u32 d = al(4 * 4096), L = SAP + 0xAC + 12 * a;
        W32(L) = d; W32(L + 4) = (u32)e.size() + 2; W32(L + 8) = 4096;
        W16(d) = 0; W16(d + 2) = 0;
        for (u32 k = 0; k < e.size(); k++) {
            W16(d + 4 * k + 4) = (u16)e[k].first; W16(d + 4 * k + 6) = (u16)e[k].second;
            W16(hb + 16 * e[k].second + ((e[k].first & 1) ? fh : fl)[a]) = (u16)(k + 1);
        }
        W16(d + 4 * (u32)e.size() + 4) = 0xFFFF; W16(d + 4 * (u32)e.size() + 6) = 0;
        W16(hb + fl[a]) = 0; W16(hb + fh[a]) = (u16)(e.size() + 1);
    }
}

static void pose(u32 m, bool big) {   /* a rigid transform */
    f32 q[4], n = 0; for (int i = 0; i < 4; i++) { q[i] = frnd(-1, 1); n += q[i] * q[i]; }
    n = sqrtf(n); if (n < 0.1f) { q[0] = q[1] = q[2] = 0; q[3] = n = 1; } for (int i = 0; i < 4; i++) q[i] /= n;
    const f32 x = q[0], y = q[1], z = q[2], w = q[3];
    const f32 r[12] = { 1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 0, 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 0,
                        2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y), 0 };
    for (int i = 0; i < 12; i++) FL(m + 4 * i) = r[i];
    for (int i = 0; i < 3; i++) FL(m + 0x30 + 4 * i) = big ? frnd(-900, 900) : FL(m + 0x30 + 4 * i) + frnd(-1, 1);
    FL(m + 0x3C) = 1.0f;
}
static void flat(u32 m) {   /* unturned, somewhere */
    for (int i = 0; i < 16; i++) FL(m + 4 * i) = i % 5 ? 0.0f : 1.0f;
    for (int i = 0; i < 3; i++) FL(m + 0x30 + 4 * i) = frnd(-900, 900);
}
static u32 frame_lo, frame_hi;
static u32 sum(void) {
    u32 x = 2166136261u;
    for (u32 p = 0x00A00000u; p < heap; p += 4) if (p < frame_lo || p >= frame_hi) x = (x ^ W32(p)) * 16777619u;
    return x;
}
static void world(u32 seed, int steps) {
    rs = seed * 2654435761u + 12345; heap = 0x00A00000u; heard = 0;
    memset((void *)0x00A00000u, 0, 0x00300000u);
    W32(0x00872F58u) = al(32); W32(0x00872F68u) = al(32); W32(0x00872F64u) = al(32);
    { const u32 a = W32(0x00872F58u), b = al(1 << 19); frame_lo = a; frame_hi = b + (1 << 19); W32(a + 0xC) = b; W32(a + 0x14) = b - 16; W32(a + 0x18) = b + (1 << 19); }
    W = al(0x400); SAP = al(0x100); SIM = al(0x60); CFG = al(0x100);
    W32(W + 8) = SIM; W32(W + 0x54) = SAP; W32(W + 0x6C) = CFG; W32(W + 0x2FC) = 64; W32(SAP) = 0x00861130u; W32(SIM) = 0x00861480u;
    FL(CFG + 4) = 0.1f;
    { const f32 e = seed % 2 ? 40000.0f : 1000.0f, sc = 65528.0f / (2 * e);
      for (int k = 0; k < 3; k++) { FL(SAP + 0x40 + 4 * k) = e; FL(SAP + 0x50 + 4 * k) = e + 1.0f / sc; FL(SAP + 0x60 + 4 * k) = sc; } 
      /* the integer boxes: func_005CABB0's constants */
      for (int k = 0; k < 4; k++) { FL(CFG + 0x20 + 4 * k) = e; FL(CFG + 0x30 + 4 * k) = e + 1.0f / sc; FL(CFG + 0x40 + 4 * k) = sc * 32768.0f; } }
    W32(V_SHAPE + 0x24) = C_AABB; W32(V_LIS + 0x10) = C_LIS; W32(V_EV + 0x28) = C_EV; W32(V_MEM + 0x68) = C_MEM; W32(W32(0x00872F64u)) = V_MEM;
    const u32 n = 1 + rnd() % 6, lis = al(16), ev = al(16), M = al(64 * 8), one = al(64);
    W32(lis) = V_LIS; W32(ev) = V_EV; W32(W + 0x134) = al(16); W32(W32(W + 0x134)) = lis; W32(SIM + 0x30) = al(0x70 * 4);
    u32 E[6], S[6], T[6]; const u32 fil = al(16), fv = al(32); W32(W + 0x70) = fil; W32(fil + 8) = fv; W32(fv + 0xC) = 0x001F32E0u; W32(W + 0x98) = -15u; W32(SAP + 8) = -15u;
    std::vector<Han> H;
    for (u32 i = 0; i < n; i++) {
        const u32 e = E[i] = al(0x200), s = S[i] = al(0x40), c = e + 0x10; const u32 kind = rnd() % 4;   /* 7 fixed, 6 keyframed, 2 moving */
        W32(s) = V_SHAPE; for (int k = 0; k < 3; k++) FL(s + 0x20 + 4 * k) = frnd(1, 20);
        W32(e + 8) = W; W32(c) = s; W32(c + 8) = e + 0xE0; W8(c + 0x10) = 0xF0; W8(c + 0x18) = 1; W8(c + 0x19) = 0xEC;
        W32(e + 0xD0) = kind == 1 ? 0x00860AD0u : 0x00860BB0u; W8(e + 0xD8) = kind > 1 ? 7 : kind ? 6 : 2; W32(e + 0xB8) = al(0x40);
        if (kind == 1) W8(W32(e + 0xB8) + 0x28) = 4u << rnd() % 2;   /* its island is awake */ FL(e + 0x17C) = 0; FL(e + 0x180) = frnd(1, 5);
        T[i] = al(0x40); W32(T[i] + 0x20) = e;
        if (i < 3) { W8(e + 0xD8) = 7; W32(e + 0xD0) = 0x00860BB0u; W32(e + 0x28) = 1; W32(e + 0x2C) = 1; }   /* a stored shot */
        pose(M + 64 * i, true); memcpy((void *)(uintptr_t)(e + 0xE0), (void *)(uintptr_t)(M + 64 * i), 64);
        Han h; h.h = e + 0x24; for (int k = 0; k < 3; k++) { h.lo[k] = 900 + i; h.hi[k] = 901 + i; } H.push_back(h);
    }
    build(H);
    for (int st = 0; st < steps; st++) {
        const u32 i = rnd() % n, k = rnd() % 40, e = E[i];
        if (k == 0) pose(M + 64 * i, true); else if (k == 1) pose(M + 64 * i, false);
        else if (k == 2) FL(M + 64 * i + 4 * (rnd() % 16)) += 0.001f;
        else if (k == 3) W32(e + 0xE0 + 4 * (rnd() % 28)) ^= 1u << (rnd() % 20);   /* the body's pose written by someone else */
        else if (k == 4 && W32(e + 0x10)) FL(W32(e + 0x10) + 0x20 + 4 * (rnd() % 3 ? 0 : 1)) += 0.5f, W32(W32(e + 0x10) + 0x10)++;   /* its shape */
        else if (k == 5) { const u32 b = al(32), v = al(64); for (int q = 0; q < 3; q++) { FL(b + 4 * q) = frnd(-500, 500); FL(b + 0x10 + 4 * q) = FL(b + 4 * q) + 20; }   /* moved in the broadphase */
            W32(one) = e + 0x24; W32(v) = al(8 * 256); W32(v + 8) = 256; W32(v + 16) = al(8 * 256); W32(v + 24) = 256; h_sp = 0; func_006093C0(SAP, one, b, 1, v, v + 16, 0, 0, F8); }
        else if (k == 6) W32(W + 0x138) = rnd() % 2;   /* a world listener */
        else if (k == 7) { const u32 p = W32(SIM + 0x30); W32(SIM + 0x34) = 1; W32(p + 4) = e; W32(p + 8) = E[rnd() % n]; W32(p + 0x10) = ev; }   /* a contact event */
        else if (k == 8) W32(e + 0x30) = 1, W32(e + 0x40) = 0;
        else if (k == 9 && W32(e + 0xB8)) W8(W32(e + 0xB8) + 0x28) = rnd(), W8(W + 0xC6) = rnd() % 2;   /* the island's state; are bodies woken */
        else if (k == 10) W32(e + 0x10) = W32(e + 0x10) ? 0 : S[i];   /* no shape */
        else if (k == 11) W32(e + 0xB8) = W32(e + 0xB8) ? 0 : al(0x40);
        if (W8(e + 0xD8) == 6 && rnd() % 4) {   /* the world's step in between: the time, 1 / the step's time, the counts for falling asleep */
            FL(e + 0x12C) = frnd(0, 100); FL(e + 0x11C) = FL(e + 0x13C) = rnd() % 4 ? 30.0005f : frnd(20, 60); W8(e + 0xD9) = rnd(); W16(e + 0xDA) = rnd(); W16(e + 0xDC) = rnd();
        }
        if (rnd() % 3) flat(M + 64 * i);
        if (k == 12) FL(M + 64 * i + 4 * (rnd() % 12)) = rnd() % 2 ? -0.0f : 0.5f;     /* not quite unturned */
        if (k == 13) W32(e + 0x2C) = W32(e + 0x2C) == 1 ? 2 : 1;                         /* another layer: on, off */
        if (k == 14) W32(T[i] + 0x28) = rnd() % 2;
        for (int q = 0; q < 3; q++) if (rnd() % 8 == 0) FL(e + 0x160 + 4 * q) = frnd(-3, 3);   /* its centre of mass */
        if (rnd() % 8 == 0) W32(e + 0x170 + 4 * (rnd() % 4)) = rnd();
        if (W32(T[i] + 0x28) && W8(e + 0xD8) != 7) continue;
        h_sp = 0; theap = 0x00E00000u; func_001FBDD0(T[i], M + 64 * i, 0, 0, 0, 0, 0, 0, F8);
        printf("%u %08x %u\n", i, sum(), heard);
    }
}
int main(int argc, char **argv) {
    const int seeds = argc > 2 ? atoi(argv[2]) : 200, steps = argc > 3 ? atoi(argv[3]) : 200, first = argc > 4 ? atoi(argv[4]) : 1;
    if (mmap((void *)(uintptr_t)LO, HI - LO, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) return 2;
    FILE *f = fopen(argv[1], "rb"); if (!f) return 2;
    static u8 elf[16 << 20]; const size_t n = fread(elf, 1, sizeof elf, f); fclose(f);
    const u32 ph = *(u32 *)(elf + 0x1C); const u16 pn = *(u16 *)(elf + 0x2C);
    for (u16 i = 0; i < pn; i++) {
        const u32 *p = (const u32 *)(elf + ph + 32 * i);
        if (p[0] != 1) continue;
        for (u32 k = 0; k < p[4] && p[1] + k < n; k++) if (p[2] + k >= LO && p[2] + k < 0x00A00000u) W8(p[2] + k) = elf[p[1] + k];
    }
    for (int s = first; s < first + seeds; s++) world((u32)s, steps);
}
