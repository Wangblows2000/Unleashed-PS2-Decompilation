/* Host part of tests/asm_c/test_csdscene.sh: whole CSD scenes over many updates, the native cast walk / scene update /
 * pattern setters (dc_gamefast.c, dc_csdfast.c) against the translated originals. The natives skip redraws that change
 * nothing (node words +0x7C / +0x140 differ from the original's by design), so what is compared after every update is what
 * is drawn and what decides it: per node the hide word, readiness, quad count, matrix and vertex buffer (positions,
 * colours, texture coordinates), texture ids, channel values; per entry / scene the done words and times.
 * Three scenes: 0 and 1 under their own pattern nodes, 2 under a cast of scene 0 (or its own pattern: re-linked at
 * random). Random trees, layout flags, constant and time-stepped channels (track evaluation 0028B220 is a pure stub:
 * stepped values, "still animated" until a random time), setters with mostly equal values, text rebuilds, layout globals
 * changing, time running / standing / jumping back, updates left out. */
#include <initializer_list>
#include <fenv.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define GLO 0x00870000u
#define GSZ 0x00012000u
#define HEAP 0x00900000u
#define HSZ 0x00020000u
#define TOL 0.001f
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define PA a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define Z8 0, 0, 0, 0, 0, 0, 0, 0
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static int nat; static long casts[2], tints[2], quads[2];
static f32 val(u32 k, u32 h) {   /* channel k's value for hash h (raw bits for the word channels) */
    static const f32 P[4] = { 0.0f, 0.5f, 0.25f, 1.0f }, S[3] = { 1.0f, 2.0f, 0.5f }, R[4] = { 0.0f, 90.0f, 0.0f, 45.0f };
    static const u32 C[4] = { 0xFFFFFFFFu, 0x80FFFFFFu, 0x00FF80FFu, 0x40102030u };
    f32 r; u32 w;
    switch (k) {
    case 0: w = h % 5 == 0; memcpy(&r, &w, 4); return r;
    case 1: case 2: return P[h % 4];
    case 3: return R[h % 4];
    case 4: case 5: return S[h % 3];
    case 6: return (f32)((int)(h % 4) - 1);
    default: w = C[h % 4]; memcpy(&r, &w, 4); return r;
    }
}
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
#define EITHER(f) u32 __real_func_##f(FA); u32 nat_func_##f(FA); u32 __wrap_func_##f(FA) { return nat ? nat_func_##f(PA) : __real_func_##f(PA); }
EITHER(0028A0A0) EITHER(00280F70) EITHER(002896A0) EITHER(00289BA0) EITHER(00289F10) EITHER(0028D560) EITHER(0028D5D0)
u32 __real_func_0028A8B0(FA); u32 nat_func_0028A8B0(u32);
u32 __wrap_func_0028A8B0(FA) { tints[nat]++; quads[nat] += M32(a0 + 0x88); return nat ? nat_func_0028A8B0(a0) : __real_func_0028A8B0(PA); }
u32 __real_func_0028A380(FA); u32 nat_func_0028A380(u32, u32, u32, u32);
u32 __wrap_func_0028A380(FA) { casts[nat]++; return nat ? nat_func_0028A380(a0, a1, a2, a3) : __real_func_0028A380(PA); }
u32 __real_func_00287DA0(FA); u32 nat_func_00287DA0(u32, u32); u32 __real_func_00287F60(FA); u32 nat_func_00287F60(u32, u32);
u32 __real_func_00287E30(FA); u32 nat_func_00287E30(u32, f32, f32); u32 __real_func_00287EE0(FA); u32 nat_func_00287EE0(u32, f32, f32);
u32 func_00280F70(FA); u32 func_0028E290(FA); u32 func_0028E300(FA); u32 func_0028ED40(FA); u32 func_00288FD0(FA);
u32 func_00281740(FA); u32 func_00281850(FA); u32 func_00281E00(FA); u32 func_00281BC0(FA); u32 func_00281C80(FA);
u32 func_00281D40(FA); u32 func_00281290(FA); u32 func_002819A0(FA); u32 func_00281660(FA);
/* the draw walk 0028C0A0 with its kept lists of shown nodes (native) against a plain walk over the same nodes */
u32 nat_func_0028C0A0(u32, u32, u32, u32); static u32 shown[4096], nsh; static long nshown;
u32 func_0028C2D0(u32, u32, u32, u32 n) { shown[nsh++] = n; return 0; } u32 func_0028C400(u32, u32, u32, u32, u32 n) { shown[nsh++] = n; return 0; }
u32 func_0028CC90(u32) { return 0; } u32 func_0028CCD0(u32) { return 0; } u32 __real_func_0028C810(void) { static u32 l[4]; return (u32)(uintptr_t)l; }
static int walk(u32 an, u32 sc) {   /* 1: a node missing, too many or in the wrong order */
    nsh = 0; nat_func_0028C0A0(an, 0, 0, sc); u32 k = 0; int bad = 0;
    for (u32 e = 0; e < M32(an + 0x24); e++) for (u32 l = M32(an + 0x28) + 16 * e, i = 0; i < M32(l); i++) {
        const u32 n = M32(M32(sc + 4) + 16 * e + 4) + 0x144 * i, c = M32(M32(l + 4) + 4 * i);
        if (M32(n + 0x20) || !M32(c + 8) || !M32(n + 0x140) || (M32(c + 4) != 1 && M32(c + 4) != 2)) continue;
        bad |= k >= nsh || shown[k] != n; k++;
    }
    nshown += k; return bad || k != nsh;
}
/* stubs: pure functions of their arguments */
u32 func_0028B220(FA) {
    const u32 h = a1 * 2654435761u ^ a3 * 40503u, stop = h >> 8 & 31, step = 1 + (h >> 16 & 7);
    const f32 v = val(a3, (h >> 20) + (u32)((f12 < stop ? f12 : (f32)stop) / step));
    MF(a0) = v; M32(t0) = f12 >= stop && (h >> 5 & 3) ? 0 : 1;   /* one in four never finishes */
    return 0;
}
u32 func_00288DA0(FA) { return 77; }
u32 func_00288EF0(FA) { return 0; }
u32 func_0028B990(FA) { MF(a0) = f12; return 0; }
u32 func_0028BCD0(FA) { return 0; }
u32 func_0028DF20(FA) { return 0; }
static u32 pool;
u32 func_0028DEF0(FA) { const u32 p = pool; pool += (a0 + 15) & ~15u; if (pool > HEAP + HSZ) abort(); memset((void *)(uintptr_t)p, 0, a0); return p; }
u32 func_00680000(FA) { abort(); }
f32 func_0067AFC8(FA) { return 1.0f - f12 * f12 * 0.5f; }
f32 func_0067B2A0(FA) { return f12 - f12 * f12 * f12 * 0.25f; }
f32 func_0067B178(FA) { MF(a0) = (f32)(int)f12; return f12 - (f32)(int)f12; }
u32 func_000D71D0(FA) { M32(a1) = M32(a3); M32(a0 + 4) = M32(a0 + 4) + 1; return 0; }
u32 func_00287BE0(FA) { return M32(a0 + 0xAC); }
u32 CsdmScene_GetOrCreateMotionPattern(u32 a0) { return M32(a0 + 0xAC); }
u32 func_002865A0(FA) { abort(); } u32 func_002863D0(FA) { abort(); } u32 func_002864C0(FA) { abort(); }
u32 func_0028E420(FA);
}
#define ST (HEAP + 0x100u)
enum { NS = 3, NE = 2, NN = 5 };
static u32 sc[NS], ent[NS], node_[NS][NE][NN], an[NS], cd[NS][NE][NN], trk[NS], pat[NS], pscene[NS], sp_[NS], handle[NS][NE][NN];
u32 func_0028E420(FA) {   /* text cast (re)build: 3 quads in the cast's own buffers */
    static const f32 X[4][2] = { { 0, 0 }, { 0, 1 }, { 1, 0 }, { 1, 1 } };
    const u32 b = M32(a1 + 0xF0), n = 1 + M32(a1 + 0xF4) % 3;
    M32(a0 + 0x8C) = b; M32(a0 + 0x90) = b + 0x100; M32(a0 + 0x94) = b + 0x200; M32(a0 + 0x13C) = 1; M32(a0 + 0x88) = n;
    for (u32 q = 0; q < n; q++) { M32(b + 0x200 + 4 * q) = M32(a1 + 0xF4) + q;
        for (u32 j = 0; j < 4; j++) { const u32 v = b + 20 * (4 * q + j); MF(v) = X[j][0] + q; MF(v + 4) = X[j][1]; M32(v + 8) = 0xFFFFFFFFu;
            MF(v + 12) = X[j][0]; MF(v + 16) = X[j][1]; M32(v + 0x108) = 0x12345678u; } }
    M32(a0 + 0x40) = fb(-100000.0f); M32(a0 + 0x7C) = 0; M32(a0 + 0x140) = 0;
    return 0;
}
static void build(void) {
    memset((void *)(uintptr_t)GLO, 0, GSZ); memset((void *)(uintptr_t)HEAP, 0, HSZ);
    pool = HEAP + 0x400;
    const u32 vec = HEAP + 0x40;
    M32(0x00873164) = vec; M32(vec) = 32; M32(vec + 8) = ST; M32(vec + 4) = 1; M32(ST) = 0x008813A0;
    M32(0x008813B8) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8); M32(0x008813BC) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8);
    for (u32 m : { 0x008813A0u, M32(0x008813B8), M32(0x008813BC) }) { MF(m) = 1; MF(m + 16) = 1; }
    MF(0x008813C0) = MF(0x008813C4) = 1; MF(0x008813E0) = MF(0x008813E4) = 1; MF(0x00871410) = MF(0x00871414) = 1;
    MF(0x008813C8) = 1; MF(0x008813CC) = 1; MF(0x008813F8) = 1; M32(0x0087314C) = 1;
    MF(0x00870060) = 0.017453292f; MF(0x00870058) = 2;   /* .sdata: degrees; default aspect (a power of two: 0028AA10's y / k * k is exact) */
    for (int s = 0; s < NS; s++) {
        sc[s] = func_0028DEF0(0x60, 0, 0, 0, 0, 0, 0, 0, Z8); an[s] = func_0028DEF0(0x60, 0, 0, 0, 0, 0, 0, 0, Z8);
        ent[s] = func_0028DEF0(16 * NE, 0, 0, 0, 0, 0, 0, 0, Z8); M32(sc[s] + 4) = ent[s];
        const u32 ae = func_0028DEF0(16 * NE, 0, 0, 0, 0, 0, 0, 0, Z8), te = func_0028DEF0(8 * NE, 0, 0, 0, 0, 0, 0, 0, Z8);
        M32(an[s]) = rnd() & 1; MF(an[s] + 0x40) = 2; M32(an[s] + 0x24) = NE; M32(an[s] + 0x28) = ae;
        const u32 sprt = func_0028DEF0(20 * 4, 0, 0, 0, 0, 0, 0, 0, Z8); M32(an[s] + 0x20) = sprt;
        for (u32 q = 0; q < 4; q++) { M32(sprt + 20 * q) = 100 + q; for (u32 j = 1; j < 5; j++) MF(sprt + 20 * q + 4 * j) = 0.125f * (q + j); }
        trk[s] = func_0028DEF0(8, 0, 0, 0, 0, 0, 0, 0, Z8); M32(trk[s] + 4) = te;
        for (int e = 0; e < NE; e++) {
            const u32 nodes = func_0028DEF0(0x144 * NN, 0, 0, 0, 0, 0, 0, 0, Z8), at = func_0028DEF0(4 * NN, 0, 0, 0, 0, 0, 0, 0, Z8),
                      lk = func_0028DEF0(8 * NN, 0, 0, 0, 0, 0, 0, 0, Z8), mk = func_0028DEF0(8 * NN, 0, 0, 0, 0, 0, 0, 0, Z8);
            M32(ent[s] + 16 * e + 4) = nodes; M32(ent[s] + 16 * e + 12) = sc[s];
            M32(ae + 16 * e) = NN; M32(ae + 16 * e + 4) = at; M32(ae + 16 * e + 8) = 0; M32(ae + 16 * e + 12) = lk;
            M32(te + 8 * e + 4) = mk;
            int par[NN];
            for (int i = 0; i < NN; i++) {
                const u32 n = nodes + 0x144 * i, c = func_0028DEF0(0x100, 0, 0, 0, 0, 0, 0, 0, Z8), v = func_0028DEF0(0x3C, 0, 0, 0, 0, 0, 0, 0, Z8);
                node_[s][e][i] = n; cd[s][e][i] = c; M32(at + 4 * i) = c;
                M32(lk + 8 * i) = M32(lk + 8 * i + 4) = ~0u;
                if (i) { par[i] = rnd() % i;   /* first child, or appended to the sibling chain */
                    int l = (int)M32(lk + 8 * par[i]);
                    if (l < 0) M32(lk + 8 * par[i]) = i;
                    else { while ((int)M32(lk + 8 * l + 4) >= 0) l = (int)M32(lk + 8 * l + 4); M32(lk + 8 * l + 4) = i; } }
                func_00288FD0(n, 0, 0, 0, 0, 0, 0, 0, Z8);
                M32(n + 0x18) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8); M32(n + 0x1C) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8);
                for (u32 m : { M32(n + 0x18), M32(n + 0x1C) }) { MF(m) = 1; MF(m + 16) = 1; }
                M32(n + 0x84) = ent[s] + 16 * e;
                const u32 kind = 1 + rnd() % 2;
                M32(c + 4) = kind; M32(c + 8) = rnd() % 6 ? 1 : 0;
                for (u32 j = 0; j < 4; j++) { MF(c + 12 + 8 * j) = (f32)(j >> 1); MF(c + 16 + 8 * j) = (f32)(j & 1); }
                M32(c + 0x2C) = 77; M32(c + 0x30) = v;
                for (u32 k = 0; k < 15; k++) M32(v + 4 * k) = fb(val(k, rnd()));
                M32(c + 0x34) = (rnd() & 0xF1A) | (rnd() % 3 ? 0x18 : 0);
                if (kind == 1 && rnd() % 2) { const u32 sl = func_0028DEF0(16, 0, 0, 0, 0, 0, 0, 0, Z8); M32(c + 0x3C) = 3; M32(c + 0x40) = sl;
                    for (u32 q = 0; q < 3; q++) M32(sl + 4 * q) = rnd() % 4; }
                if (kind == 2) { M32(c + 0xF0) = func_0028DEF0(0x240, 0, 0, 0, 0, 0, 0, 0, Z8); M32(c + 0xF4) = rnd() % 100; }
                M32(mk + 8 * i) = rnd() % 3 ? 0 : rnd() & (rnd() % 2 ? 0x7FFF : 0xFC1); M32(mk + 8 * i + 4) = 0x5000u + 0x400u * (rnd() % 64);
                const u32 h = func_0028DEF0(0x20, 0, 0, 0, 0, 0, 0, 0, Z8), q1 = func_0028DEF0(0x44, 0, 0, 0, 0, 0, 0, 0, Z8), q2 = func_0028DEF0(0x10, 0, 0, 0, 0, 0, 0, 0, Z8);
                M32(h + 0xC) = n; M32(h + 0x10) = q1; M32(q1 + 0xC) = c; M32(q1 + 0x40) = q2; M32(q2 + 0xC) = an[s]; handle[s][e][i] = h;
                func_0028E290(n, c, an[s], 0, 0, 0, 0, 0, Z8);
            }
        }
        pat[s] = func_0028DEF0(0x20, 0, 0, 0, 0, 0, 0, 0, Z8); const u32 pn = func_0028DEF0(0x144, 0, 0, 0, 0, 0, 0, 0, Z8);
        func_00288FD0(pn, 0, 0, 0, 0, 0, 0, 0, Z8); M32(pn + 0x28) = 0;
        M32(pn + 0x18) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8); M32(pn + 0x1C) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8);
        for (u32 m : { M32(pn + 0x18), M32(pn + 0x1C) }) { MF(m) = 1; MF(m + 16) = 1; }
        M32(pn + 0x8C) = func_0028DEF0(0x18, 0, 0, 0, 0, 0, 0, 0, Z8); M32(pn + 0x13C) = 1;
        M32(pat[s] + 0xC) = pn; MF(pat[s] + 0x14) = 2; M32(pat[s] + 0x1C) = 1;
        pscene[s] = func_0028DEF0(0xC0, 0, 0, 0, 0, 0, 0, 0, Z8); M32(pscene[s] + 0xAC) = pat[s]; sp_[s] = 0;
    }
}
#define CALL(f, ...) f(__VA_ARGS__)
struct Op { u32 k, s, e, i, v, w; };
static void apply(const Op &o) {
    static const f32 P[3] = { 0.0f, 0.5f, 0.25f }, S[3] = { 1.0f, 2.0f, 1.0f };
    const u32 h = handle[o.s][o.e][o.i], n = node_[o.s][o.e][o.i], c = cd[o.s][o.e][o.i], ps = pscene[o.s];
    const f32 px = P[o.v % 3], py = P[o.w % 3], sx = S[o.v % 3], sy = S[o.w % 3];
    M32(HEAP + 0x20) = fb(val(7, o.v));
    const u32 cp = HEAP + 0x20;
    switch (o.k) {
    case 0: if (nat) nat_func_00287F60(ps, cp); else __real_func_00287F60(ps, cp, 0, 0, 0, 0, 0, 0, Z8); break;
    case 1: if (nat) nat_func_00287DA0(ps, o.v % 5 == 0); else __real_func_00287DA0(ps, o.v % 5 == 0, 0, 0, 0, 0, 0, 0, Z8); break;
    case 2: if (nat) nat_func_00287E30(ps, px, py); else __real_func_00287E30(ps, 0, 0, 0, 0, 0, 0, 0, px, py, 0, 0, 0, 0, 0, 0); break;
    case 3: if (nat) nat_func_00287EE0(ps, sx, sy); else __real_func_00287EE0(ps, 0, 0, 0, 0, 0, 0, 0, sx, sy, 0, 0, 0, 0, 0, 0); break;
    case 4: func_00281740(h, cp, 0, 0, 0, 0, 0, 0, Z8); break;
    case 5: if (M32(n + 0x8C)) func_00281850(h, 0, 0, 0, 0, 0, 0, 0, (f32)(o.v % 3), 0, 0, 0, 0, 0, 0, 0); break;
    case 6: func_00281E00(h, 0, 0, 0, 0, 0, 0, 0, sx, 0, 0, 0, 0, 0, 0, 0); break;
    case 7: func_00281BC0(h, 0, 0, 0, 0, 0, 0, 0, px, 0, 0, 0, 0, 0, 0, 0); break;
    case 8: func_00281C80(h, 0, 0, 0, 0, 0, 0, 0, py, 0, 0, 0, 0, 0, 0, 0); break;
    case 9: func_00281D40(h, 0, 0, 0, 0, 0, 0, 0, sy, 0, 0, 0, 0, 0, 0, 0); break;
    case 10: func_00281290(h, 0, 0, 0, 0, 0, 0, 0, px, py, 0, 0, 0, 0, 0, 0); break;
    case 11: func_002819A0(h, o.w % 4, cp, 0, 0, 0, 0, 0, Z8); break;
    case 12: func_00281660(h, 0, 0, 0, 0, 0, 0, 0, Z8); break;
    case 13: if (M32(c + 4) == 2) { M32(c + 0xF4) = o.v % 7; func_0028E420(n, c, 0, 0, 0, 0, 0, 0, Z8); func_0028ED40(n, 0, 0, 0, 0, 0, 0, 0, Z8); } break;
    }
}
static u32 out[2][8192], lab[8192], cur; static int nout[2]; static f32 big[8192], bign;   /* largest coordinate of the cast a word belongs to */
static void put(u32 v) { if (nout[nat] >= 8192) abort(); lab[nout[nat]] = cur; big[nout[nat]] = bign; out[nat][nout[nat]++] = v; }
#define LAB(w, k) cur = (u32)(s * 10000000 + e * 1000000 + i * 100000 + (w) * 10000 + (k))   /* scene, entry, node, part, offset */
static void look(void) {   /* what is drawn */
    nout[nat] = 0;
    for (int s = 0; s < NS; s++) {
        put(M32(sc[s] + 8)); put(M32(sc[s] + 0xC)); put(M32(sc[s] + 0x10));
        for (int e = 0; e < NE; e++) {
            put(M32(ent[s] + 16 * e + 8));
            for (int i = 0; i < NN; i++) {
                const u32 n = node_[s][e][i];
                for (u32 k = 0x28; k < 0x64; k += 4) LAB(1, k), put(M32(n + k));
                LAB(2, 0); put(M32(n + 0x20)); put(M32(n + 0x24)); put(M32(n + 0x140) != 0); put(M32(n + 0x88)); put(M32(n + 0x7C) & 0x387FFF);
                for (u32 k = 0; k < 0x18; k += 4) { LAB(3, k); put(M32(n + k)); put(M32(M32(n + 0x18) + k)); put(M32(M32(n + 0x1C) + k)); }
                if (!M32(n + 0x140) || !M32(cd[s][e][i] + 8)) continue;   /* never drawn */
                const u32 q = M32(n + 0x88), st = M32(n + 0x94) ? 20 : 12;
                for (u32 v = 0; v < q * 4 * st; v += st) for (u32 k = 0; k < 8; k += 4) bign = fmaxf(bign, fabsf(MF(M32(n + 0x90) + v + k)));
                for (u32 k = 0; k < q * 4 * st; k += 4) { LAB(4, k); put(M32(M32(n + 0x90) + k)); put(M32(M32(n + 0x8C) + k)); }
                if (M32(n + 0x94)) for (u32 k = 0; k < q; k++) LAB(5, k), put(M32(M32(n + 0x94) + 4 * k));
                bign = 0;
            }
        }
    }
}
static u8 mem[2][GSZ + HSZ]; static u32 pl[2];
static void save(int p) { memcpy(mem[p], (void *)(uintptr_t)GLO, GSZ); memcpy(mem[p] + GSZ, (void *)(uintptr_t)HEAP, HSZ); pl[p] = pool; }
static void load(int p) { memcpy((void *)(uintptr_t)GLO, mem[p], GSZ); memcpy((void *)(uintptr_t)HEAP, mem[p] + GSZ, HSZ); pool = pl[p]; }
/* Second mode ("tz" [seed]): the rounding of the console (FPSCR.RM toward zero) and the game's aspect 1.3333. There the original's
 * redraws of an unchanged cast move its y by about one last-place unit each (y = y / aspect * aspect on the stored value,
 * 0028AA10), which the native, drawing once, does not repeat: floats may differ by TOL. One unit of y is 2.7e-5 pixels on the
 * screen, but the random scales here stack up to 4096 pixels per unit of y: 0.00024 a redraw, a few of them pass 0.001. So the
 * tolerance grows with the cast's largest coordinate beyond 512. Words that are no plain number (colours, counts, flags) stay exact. */
static f32 maxd;
static int tzsame(u32 a, u32 b, f32 m) {
    if (a == b) return 1;
    f32 x, y; memcpy(&x, &a, 4); memcpy(&y, &b, 4);
    const f32 ax = fabsf(x), ay = fabsf(y);
    if (!(ax < 1e6f && ay < 1e6f) || (a && ax < 1e-12f) || (b && ay < 1e-12f)) return 0;
    const f32 d = fabsf(x - y);
    if (d > maxd) maxd = d;
    return d <= TOL * (m > 512.0f ? m / 512.0f : 1.0f);
}
int main(int argc, char **argv) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)WLO) { printf("test_csdscene: no window\n"); return 1; }
    const int runs = argc > 1 ? atoi(argv[1]) : 1500, tz = argc > 2;
    if (argc > 3) rs ^= (u64)atoi(argv[3]) * 0x1234567ull; long bad = 0, ups = 0;
    for (int r = 0; r < runs && bad < 5; r++) {
        nat = 0; build(); if (tz) MF(0x00870058) = 1.3333f; save(0); save(1);
        f32 t[NS] = { 0, 0, 0 }; u32 id[NS] = { 1, 1, 1 }, lnk = rnd() % NN; int own2 = rnd() & 1;
        const u32 pal = rnd();
        for (int f = 0; f < 60; f++) {
            Op op[12]; const int nop = rnd() % 9;
            for (int k = 0; k < nop; k++) { op[k] = { rnd() % 14, rnd() % NS, rnd() % NE, rnd() % NN, pal >> (rnd() % 8 ? 0 : 4), pal >> (rnd() % 8 ? 8 : 12) };
                if (rnd() % 2) op[k].k = rnd() % 4; }
            u32 upd = 0, dorun[NS]; f32 dt[NS]; const u32 glob = rnd() % 25 == 0 ? rnd() % 4 + 1 : 0;
            for (int s = 0; s < NS; s++) { dorun[s] = rnd() % 6 != 0; dt[s] = rnd() % 3 ? (f32)(rnd() % 3) : 0; if (dorun[s]) { t[s] += dt[s]; if (rnd() % 40 == 0) t[s] = 0; if (rnd() % 60 == 0) id[s] ^= 3; } upd |= dorun[s]; }
            if (rnd() % 30 == 0) own2 ^= 1; if (rnd() % 40 == 0) lnk = rnd() % NN;
            const int first2 = rnd() & 1;
            if (tz) fesetround(FE_TOWARDZERO);
            for (nat = 0; nat < 2; nat++) {
                load(nat); h_sp = 0; dc_mips_argsp = 0;
                for (int k = 0; k < nop; k++) apply(op[k]);
                static const f32 G[2] = { 1.0f, 2.0f };
                if (glob == 1) MF(0x008813C0) = G[MF(0x008813C0) == 1.0f]; else if (glob == 2) MF(0x008813E4) = G[MF(0x008813E4) == 1.0f];
                else if (glob == 3) MF(0x008813D0) = MF(0x008813D0) == 0.0f ? 0.5f : 0.0f; else if (glob == 4) MF(0x00871410) = G[MF(0x00871410) == 1.0f];
                for (int z = 0; z < NS; z++) {
                    const int s = first2 ? NS - 1 - z : z;
                    if (!dorun[s]) continue;
                    u32 par;
                    if (s == 2 && !own2) par = node_[0][0][lnk];
                    else { func_00280F70(pat[s], 0, 0, 0, 0, 0, 0, 0, Z8); par = M32(pat[s] + 0xC); }
                    h_sp = 0;
                    /* under a cast of another scene, or a new parent: the original redraws only what the parent's last
                     * marks say, so it keeps old colours when the parent changed while this scene was not updated; the
                     * native redraws all, so the original is asked for that here */
                    const u32 pw = M32(par + 0x7C), mark = !nat && (M32(sc[s] + 0x14) != par || (s == 2 && !own2));
                    if (mark) M32(par + 0x7C) = pw | 0x78000;
                    __wrap_func_002896A0(sc[s], an[s], trk[s], 0, id[s], par, 0, 0, t[s], 0, 0, 0, 0, 0, 0, 0);
                    if (mark) M32(par + 0x7C) = pw;
                    if (M32(HEAP + 0x44) != 1) { printf("node stack\n"); return 1; }
                }
                if (nat) for (int s = 0; s < NS; s++) if (walk(an[s], sc[s])) { printf("run %d update %d scene %d: the draw walk shows other nodes than are open\n", r, f, s); bad++; }
                look(); save(nat);
            }
            fesetround(FE_TONEAREST);
            ups++;
            int k = 0; while (k < nout[0] && (tz ? tzsame(out[0][k], out[1][k], big[k]) : out[0][k] == out[1][k])) k++;
            if (nout[0] != nout[1] || k < nout[0]) {
                printf("run %d update %d: scene/entry/node/part/offset %08d (of %d / %d words): original %08x native %08x\n", r, f, lab[k], nout[0], nout[1], out[0][k], out[1][k]); bad++; break;
            }
        }
    }
    printf("test_csdscene%s: %ld updates of 3 scenes, %ld different; cast redraws %ld -> %ld, tints %ld -> %ld, quads %ld -> %ld, largest difference %g\n", tz ? " (round toward zero, aspect 1.3333)" : "", ups, bad, casts[0], casts[1], tints[0], tints[1], quads[0], quads[1], maxd);
    printf("test_csdscene: %ld nodes shown by the kept lists\n", nshown);
    return bad != 0 || nshown < 1000 || casts[1] >= casts[0];
}
