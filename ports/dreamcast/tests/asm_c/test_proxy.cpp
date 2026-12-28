/* Host check of src/platform/dc_proxy.c (tests/asm_c/test_proxy.sh). One program, linked twice: against the translated
 * originals only, and with the natives under ld --wrap. It runs a random script of what the game and Havok do in an
 * update (setPosition far away and back, setTransform, casts, rays, body moves in the world step and by set-transform,
 * a second phantom, bodies added and removed) on a small world and writes down everything the game can see: the bodies of
 * every cast in order, the pair list, the bodies a ray reaches, and the last call of a stateful agent. The two outputs
 * must be equal. Bodies, layers and the proxy's shape are random per seed; PS2 constants come from the original binary. */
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
void dc_body_place(uint32_t) {}   /* dc_island.c */
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[16 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
typedef struct { volatile u32 key; void *volatile fn; } dc_ic_t;
dc_ic_t dc_rmemo[1024];
#define X(n) u32 func_##n(ARGS);
#include "proxy_fns.h"
#undef X
}
extern "C" __attribute__((weak)) void dc_px_flush(void);   /* the natives only */
static u32 rs;
static u32 rnd(void) { rs = rs * 1664525u + 1013904223u; return (rs >> 8) ^ (rs >> 20); }
static f32 frnd(f32 a, f32 b) { return a + (b - a) * (f32)(rnd() & 0xFFFF) / 65535.0f; }
/* ---- memory: the PS2 data window, and an arena for the world ---- */
#define LO 0x00700000u
#define HI 0x01100000u
static u32 heap;
static u32 al(u32 n) { u32 p = heap; heap += (n + 15) & ~15u; if (heap > 0x00D00000u) { fprintf(stderr, "arena\n"); exit(3); } memset((void *)(uintptr_t)p, 0, n); return p; }
extern "C" {
u32 func_00552A30(ARGS) { return al(a1); }   /* Havok allocator: never reused */
u32 func_00552AF0(ARGS) { return 0; }
u32 func_00552630(ARGS) { return 0; }
u32 func_005F38B0(ARGS) { return 0; }   /* references and locks */
u32 func_005F38C0(ARGS) { return 0; }
u32 func_0054A410(ARGS) { return 0; }
u32 func_0054A4D0(ARGS) { return 0; }
u32 func_005F4410(ARGS) { return 0; }
u32 func_005B6E50(ARGS) { return 1; }
u32 func_005F4420(ARGS) { return 0; }
u32 func_0067EB10(ARGS) { memcpy((void *)(uintptr_t)a0, (void *)(uintptr_t)a1, a2); return a0; }
static u32 trap(const char *w) { printf("TRAP %s\n", w); fflush(stdout); exit(4); }
u32 func_005F3820(ARGS) { return trap("queued"); }
u32 func_005F3800(ARGS) { return trap("run queue"); }
u32 func_006153C0(ARGS) { return trap("lock"); }
u32 func_006153D0(ARGS) { return trap("unlock"); }
u32 func_005FF5E0(ARGS) { return trap("contact"); }
u32 func_005E0D50(ARGS) { return trap("contact"); }
u32 func_00554BF0(ARGS) { return trap("tree code"); }
u32 func_00555B10(ARGS) { return trap("tree code"); }
u32 func_00555C20(ARGS) { return trap("tree code"); }
u32 func_0067D008(ARGS) { return trap("fprintf"); }
u32 func_0067B560(ARGS) { return trap("abort"); }
void mips_bad_jump(const char *f, u32) { trap(f); }
void mips_trap_insn(const char *, const char *f) { trap(f); }
}
/* ---- shape, agents ---- */
#define V_SHAPE 0x01000000u   /* vtables and code words of the test's own classes */
#define C_AABB 0x01001000u
#define C_RAY 0x01001010u
#define C_MKA 0x01001020u
#define C_MKB 0x01001030u
#define C_ENDA 0x01001040u
#define C_ENDB 0x01001050u
#define C_CASTB 0x01001060u
#define C_HEAR0 0x01001070u
#define C_HEAR1 0x01001080u
#define C_CHILD 0x01001090u
#define C_SHF 0x010010A0u
#define C_HITCB 0x010010B0u
#define V_AGA 0x01000100u
#define V_AGB 0x01000200u
#define V_LIS 0x01000280u
static u32 nout; static bool quiet;
#define OUT(...) do { if (!quiet) { printf(__VA_ARGS__); nout++; } } while (0)
static u32 idof(u32 c) { return W32(c + 0x80); }   /* test's own number, after the collidable */
static u32 f_aabb(ARGS) {   /* (shape, transform, out; f12 tolerance) */
    for (int k = 0; k < 3; k++) {
        const f32 r = FL(a0 + 0x20 + 4 * k) * (1.0f + 0.1f * fabsf(FL(a1 + 4 * k))) + f12, c = FL(a1 + 0x30 + 4 * k);
        FL(a2 + 4 * k) = c - r; FL(a2 + 0x10 + 4 * k) = c + r;
    }
    FL(a2 + 0xC) = 0; FL(a2 + 0x1C) = 0;
    return 0x1234;
}
static u32 f_ray(ARGS) { OUT(" r%u", idof(a2)); return 1; }
static u32 aheap;   /* agents live on over the steps */
static u32 aal(void) { const u32 p = aheap; aheap += 16; if (aheap > 0x01000000u) { fprintf(stderr, "agents\n"); exit(3); } memset((void *)(uintptr_t)p, 0, 16); return p; }
static u32 f_mka(ARGS) { const u32 g = aal(); W32(g) = V_AGA; return g; }
static u32 f_mkb(ARGS) { const u32 g = aal(); W32(g) = V_AGB; return g; }
static u32 f_enda(ARGS) { return 0; }
static u32 f_endb(ARGS) { if (W32(a0 + 4)) OUT(" end%u", W32(a0 + 4)); return 0; }
static u32 f_castb(ARGS) { W32(a0 + 4)++; OUT(" b%u.%u", idof(a2), W32(a0 + 4)); return 0; }
static u32 f_hear0(ARGS) { OUT("+%u.%u\n", idof(W32(a1)+0x10), idof(W32(a1 + 4))); return 0; }   /* listener: event {phantom, collidable, flag} */
static u32 f_hear1(ARGS) { OUT("-%u.%u.%u\n", idof(W32(a1)+0x10), idof(W32(a1 + 4)), W8(a1 + 8)); return 0; }
extern "C" u32 func_0055F450(ARGS) { OUT(" %u", idof(a2)); return 0; }
static u32 f_child(ARGS); static u32 f_hitcb(ARGS) { OUT(" h%u.%08x", W32(a1 + 4), W32(a2 + 0x10)); return 0; }
static u32 f_shf(ARGS);
extern "C" void *mips_resolve(u32 a) {
    switch (a) {
#define X(n) case 0x##n##u: return (void *)func_##n;
#include "proxy_fns.h"
#undef X
    case 0x0055F450u: return (void *)func_0055F450;
    case C_AABB: return (void *)f_aabb; case C_RAY: return (void *)f_ray;
    case C_MKA: return (void *)f_mka; case C_MKB: return (void *)f_mkb;
    case C_HEAR0: return (void *)f_hear0; case C_HEAR1: return (void *)f_hear1;
    case C_HITCB: return (void *)f_hitcb;
    case C_CHILD: return (void *)f_child; case C_SHF: return (void *)f_shf;
    case C_ENDA: return (void *)f_enda; case C_ENDB: return (void *)f_endb; case C_CASTB: return (void *)f_castb;
    }
    fprintf(stderr, "no function for %08x\n", a); exit(3);
}
extern "C" {
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(dc_ic_t *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(dc_ic_t *, u32 a, u32, u32, u32) { return mips_resolve(a); }
}
static u32 vcall(u32 o, u32 off, u32 a1 = 0, u32 a2 = 0, u32 a3 = 0, u32 t0 = 0, u32 t1 = 0) {
    h_sp = 0;
    return ((fn_t)mips_resolve(W32(W32(o) + off)))(o, a1, a2, a3, t0, t1, 0, 0, F8);
}
/* ---- stage parts: hkpMoppBvTreeShape (0x85F620) with a tree of split codes over random triangles, and the game's ray ---- */
#define V_CTR 0x01000400u
static u32 f_child(ARGS) { W32(a2) = 0x0085FA00u; for (int k = 0; k < 12; k++) W32(a2 + 0x20 + 4 * k) = W32(W32(a0 + 4) + 48 * a1 + 4 * k); return a2; }
static u32 f_shf(ARGS) { W8(a0) = (t1 % 13) != 0; return 1; }
struct Tri { f32 v[3][3]; };
static std::vector<u8> mo;
static f32 m_o[3], m_k;   /* tree byte = (x - o) * k */
static void mopp(std::vector<u32> ix, const std::vector<Tri> &T) {
    if (ix.size() == 1) { mo.push_back(0x51); mo.push_back((u8)(ix[0] >> 8)); mo.push_back((u8)ix[0]); return; }
    int ax = 0; f32 best = -1;
    auto lo = [&](u32 i, int a) { return std::min({ T[i].v[0][a], T[i].v[1][a], T[i].v[2][a] }); };
    auto hi = [&](u32 i, int a) { return std::max({ T[i].v[0][a], T[i].v[1][a], T[i].v[2][a] }); };
    for (int a = 0; a < 3; a++) { f32 l = 1e9, h = -1e9; for (u32 i : ix) { const f32 c = lo(i, a) + hi(i, a); l = std::min(l, c); h = std::max(h, c); } if (h - l > best) { best = h - l; ax = a; } }
    std::sort(ix.begin(), ix.end(), [&](u32 x, u32 y) { return lo(x, ax) + hi(x, ax) < lo(y, ax) + hi(y, ax); });
    const std::vector<u32> L(ix.begin(), ix.begin() + ix.size() / 2), R(ix.begin() + ix.size() / 2, ix.end());
    f32 mx = -1e9, mn = 1e9; for (u32 i : L) mx = std::max(mx, hi(i, ax)); for (u32 i : R) mn = std::min(mn, lo(i, ax));
    const size_t at = mo.size(); mo.resize(at + 7);
    mo[at] = (u8)(0x23 + ax); mo[at + 1] = (u8)std::min(255.0f, floorf((mx - m_o[ax]) * m_k) + 1); mo[at + 2] = (u8)std::max(0.0f, floorf((mn - m_o[ax]) * m_k) - 1); mo[at + 3] = mo[at + 4] = 0;
    mopp(L, T); const size_t o = mo.size() - at - 7; if (o > 65535) abort(); mo[at + 5] = (u8)(o >> 8); mo[at + 6] = (u8)o;
    mopp(R, T);
}
static u32 mkstage(const f32 *r, const f32 *at) {   /* triangles in the box +-r round 0, most of them near at */
    std::vector<Tri> T; const u32 n = 2 + rnd() % 300; const f32 big = std::max({ r[0], r[1], r[2] });
    const bool flat = rnd() % 2;
    for (u32 i = 0; i < n; i++) {
        Tri t; f32 c[3]; const f32 sz = frnd(0.2f, rnd() % 4 ? 5.0f : 30.0f);
        for (int k = 0; k < 3; k++) c[k] = i % 4 ? at[k] + frnd(-6, 6) : frnd(-r[k], r[k]);
        for (int j = 0; j < 3; j++) for (int k = 0; k < 3; k++) t.v[j][k] = std::max(-r[k], std::min(r[k], c[k] + (flat && k == 1 ? 0.0f : frnd(-sz, sz))));
        T.push_back(t);
    }
    std::vector<u32> ix; for (u32 i = 0; i < n; i++) ix.push_back(i);
    for (int k = 0; k < 3; k++) m_o[k] = -r[k] - 0.5f;
    m_k = 250.0f / (2 * big + 1);
    mo.clear(); mopp(ix, T);
    const u32 s = al(0x50), tr = al(0x30), cd = al((u32)mo.size() + 16), ch = al(0x20), tv = al(48 * n);
    memcpy((void *)(uintptr_t)cd, mo.data(), mo.size());
    for (u32 i = 0; i < n; i++) for (int j = 0; j < 3; j++) for (int k = 0; k < 3; k++) FL(tv + 48 * i + 16 * j + 4 * k) = T[i].v[j][k];
    for (int k = 0; k < 3; k++) FL(s + 0x20 + 4 * k) = FL(tr + 0x10 + 4 * k) = m_o[k];
    FL(s + 0x2C) = FL(tr + 0x1C) = m_k * 65536.0f; W32(tr + 0x20) = cd;
    W32(s) = 0x0085F620u; W32(s + 0x10) = tr; W32(s + 0x34) = ch; W32(ch + 0x10) = V_CTR; W32(ch + 0x14) = tv;
    return s;
}
/* ---- the world ---- */
enum { L_NONE, L_NEVER, L_HIT, L_HIT2, L_MISS, L_MISS2, L_RAY, L_PROXY, L_N };
static u32 W, SAP, DISP, FLT, CFG, PX, QX, SHP[2], PSH;
struct Body { u32 e; f32 c[3], r[3]; bool in; f32 c0[3]; };
static std::vector<Body> B;
static u32 g_id;
static u32 mkcoll(u32 base, u32 shape, u32 layer, u32 type) {   /* collidable at base+0x10 */
    const u32 c = base + 0x10;
    W32(c) = shape; W32(c + 8) = base + 0xA0;
    W8(c + 0x10) = 0xF0; W8(c + 0x18) = (u8)type; W8(c + 0x19) = 0xEC;   /* owner -0x10; handle: type, collidable -0x14 */
    W32(c + 0x1C) = layer; W32(c + 0x80) = ++g_id;
    return c;
}
static void boxof(const Body &b, u32 out) {   /* float AABB, 32 B */
    for (int k = 0; k < 3; k++) { FL(out + 4 * k) = b.c[k] - b.r[k]; FL(out + 0x10 + 4 * k) = b.c[k] + b.r[k]; }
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
static u32 vecs[2];   /* added / removed pair arrays */
static void dispatch(void) {   /* as func_005DA130 / func_00636AB0 */
    const u32 ad = vecs[0], rm = vecs[1];
    if (!(W32(ad + 4) + W32(rm + 4))) return;
    h_sp = 0; func_005838C0(ad, rm, 0, 0, 0, 0, 0, 0, F8);
    h_sp = 0; func_00583840(DISP, W32(rm), W32(rm + 4), 0, 0, 0, 0, 0, F8);
    h_sp = 0; func_00583770(DISP, W32(ad), W32(ad + 4), FLT + 8, 0, 0, 0, 0, F8);
}
static void newvecs(void) { for (int k = 0; k < 2; k++) { vecs[k] = al(16); W32(vecs[k]) = al(8 * 2048); W32(vecs[k] + 8) = 2048; } }
static void movebodies(const std::vector<u32> &ix, bool locked) {   /* the world step (integer bounds) or a set-transform */
    const u32 n = (u32)ix.size(), ids = al(4 * n + 4), bx = al(32 * n + 32);
    u32 m = 0;
    for (u32 i : ix) if (B[i].in) {
        W32(ids + 4 * m) = B[i].e + 0x24;
        for (int k = 0; k < 3; k++) { W32(bx + 32 * m + 4 * k) = quant(B[i].c[k] - B[i].r[k], k, false) << 15; W32(bx + 32 * m + 0x10 + 4 * k) = quant(B[i].c[k] + B[i].r[k], k, true) << 15; }
        m++;
    }
    if (!m) return;
    newvecs();
    if (locked) W32(W + 0x84)++;
    vcall(SAP, 0x34, ids, bx, m, vecs[0], vecs[1]);
    dispatch();
    if (locked) W32(W + 0x84)--;
}
static void setpos(u32 b, const Body &q) { for (int k = 0; k < 3; k++) FL(b + 0xD0 + 4 * k) = q.c[k]; }
static u32 mkphantom(u32 layer, u32 shape) {
    const u32 p = al(0x180);
    W32(p) = 0x00860DD0u; W32(p + 8) = W;
    mkcoll(p, shape, layer, 2);
    W32(p + 0x150) = al(8 * 512); W32(p + 0x158) = 512;
    for (int k = 0; k < 4; k++) FL(p + 0xA0 + 20 * k) = 1.0f;
    return p;
}
static void cast(u32 ph, const f32 *from, const f32 *to, f32 tol, char tag) {
    const u32 in = al(48), p = al(16);
    for (int k = 0; k < 3; k++) { FL(p + 4 * k) = from[k]; FL(in + 4 * k) = to[k]; }
    FL(in + 0x10) = 0.01f; FL(in + 0x14) = tol;
    OUT("%c", tag);
    h_sp = 0; func_005D9080(ph, p, in, 0x1000, 0x2000, 0, 0, 0, F8);
    OUT(" |"); const u32 l = W32(ph + 0x150);
    for (u32 i = 0; i < W32(ph + 0x154); i++) OUT(" %u", idof(W32(l + 8 * i + 4)));
    if (ph == PX) {   /* the broadphase after the proxy's move: every edge in its slot, every handle's slots */
        if (dc_px_flush) dc_px_flush();   /* (the other phantom's noted moves) */
        u32 x = 2166136261u;
        for (int k = 0; k < 3; k++) for (u32 i = 0; i < W32(SAP + 0xB0 + 12 * k); i++) x = (x ^ W32(W32(SAP + 0xAC + 12 * k) + 4 * i)) * 16777619u;
        for (u32 i = 0; i < 4 * W32(SAP + 0xA4); i++) if (i % 4 != 3) x = (x ^ W32(W32(SAP + 0xA0) + 4 * i)) * 16777619u;
        OUT(" %08x", x);
    }
    OUT("\n");
}
static void ray(const f32 *a, const f32 *b, u32 layer) {
    const u32 rc = al(0x60), in = al(48), out = al(32);
    W32(rc) = 0x01000300u; W32(out) = 0x01000440u;
    for (int k = 0; k < 3; k++) { FL(in + 4 * k) = a[k]; FL(in + 0x10 + 4 * k) = b[k]; }
    W8(in + 0x20) = 1; W32(in + 0x24) = layer; FL(out + 4) = 1.0f;
    OUT("R%u", layer);
    h_sp = 0; func_00587470(rc, SAP, in, FLT, 0, out, 0, 0, F8);
    OUT("\n");
}
static u32 g_game;
static u32 gray(const f32 *a, const f32 *b, u32 layer) {   /* the game's closest-hit ray */
    const u32 out = al(48), p = al(16), q = al(16);
    for (int k = 0; k < 3; k++) { FL(p + 4 * k) = a[k]; FL(q + 4 * k) = b[k]; }
    h_sp = 0; const u32 v = func_001F2890(g_game, out, p, q, layer, 0, 0, 0, F8);
    OUT("G%u %u", layer, v); for (u32 k = 0; k < 10; k++) if (v) OUT(" %08x", W32(out + 4 * k));
    OUT("\n"); return v;
}
static void near3(const f32 *p, f32 d, f32 *o) { for (int k = 0; k < 3; k++) o[k] = p[k] + frnd(-d, d); }
static void world(u32 seed, int steps) {
    rs = seed * 2654435761u + 12345; g_id = 0; B.clear();
    heap = 0x00A00000u; aheap = 0x00D00000u;
    /* stack allocator, monitor */
    W32(0x00872F58u) = al(32); W32(0x00872F68u) = al(32);
    { const u32 a = W32(0x00872F58u), b = al(1 << 19); W32(a + 0xC) = b; W32(a + 0x14) = b - 16; W32(a + 0x18) = b + (1 << 19); }
    /* layer table: D_00872F90 -> {?, n, entries}: entry = category bits, mask bits */
    const u32 T = al(16), E = al(32 * L_N); W32(0x00872F90u) = T; W32(T + 4) = L_N; W32(T + 8) = E;
    for (u32 i = 0; i < L_N; i++) W32(E + 32 * i) = 1u << i;
    W32(E + 32 * L_PROXY + 0x10) = 1u << L_HIT | 1u << L_HIT2;
    if (seed % 5 == 0) W32(E + 32 * L_RAY + 0x10) = 1u << L_PROXY | 1u << L_HIT;   /* rays that see the proxy */
    else W32(E + 32 * L_RAY + 0x10) = 1u << L_HIT | 1u << L_MISS;
    W = al(0x400); SAP = al(0x100); DISP = al(0x200); FLT = al(0x20); CFG = al(0x100);
    W32(W + 0x54) = SAP; W32(W + 0x58) = DISP; W32(W + 0x6C) = CFG; W32(W + 0x70) = FLT; W32(W + 0x2FC) = 1024;
    W32(0x01000440u + 8) = C_HITCB; g_game = al(16); W32(g_game) = W; W32(FLT + 0x10) = 0x01000420u; W32(0x01000420u + 8) = C_SHF; W32(V_CTR + 0x1C) = C_CHILD;
    FL(CFG + 4) = 0.1f; W32(W + 0x2F8) = 1024;
    /* filter: hkpCollisionFilter's collidable filter at +8, the ray filter at +0x14 */
    W32(FLT) = 0x0084F290u;   /* the game's own (+0x5C: func_001F30B0) */
    W32(FLT + 8) = 0x01000360u; W32(0x01000360u + 0xC) = 0x001F32E0u; W32(FLT + 0x14) = 0x01000320u; W32(0x01000320u + 0xC) = 0x001F3360u;
    W32(0x01000300u + 0xC) = 0x00587280u;
    W32(SAP) = 0x00861130u;
    h_sp = 0; func_0060F360(SAP, 0, 0, 0, 0, 0, 0, 0, F8);   /* the world before may have ended with a move noted, its memory is gone */
    /* the scale of the test's world (32 keys a unit), or the game's own (hw-proxy 2026-12-24: 0.8191 keys a unit, +-40000) */
    { const f32 e = seed % 2 ? 40000.0f : 1000.0f, sc = 65528.0f / (2 * e);
      for (int k = 0; k < 3; k++) { FL(SAP + 0x40 + 4 * k) = e; FL(SAP + 0x50 + 4 * k) = e + 1.0f / sc; FL(SAP + 0x60 + 4 * k) = sc;
          FL(SAP + 0x70 + 4 * k) = FL(SAP + 0x80 + 4 * k) = e; FL(SAP + 0x90 + 4 * k) = sc * 32768.0f; } }
    /* dispatcher: entity-phantom pairs */
    { const u32 h = al(16), hb = al(16), hn = al(16); W32(h) = 0x00860E74u; W32(hb) = 0x00861034u; W32(hn) = 0x01000340u; W32(0x01000340u + 0xC) = C_ENDA; W32(0x01000340u + 0x10) = C_ENDA;
      for (u32 i = 0; i < 8; i++) for (u32 j = 0; j < 8; j++) W32(DISP + 32 * i + 4 * j) = i == 3 || j == 3 ? hb : i == 2 || j == 2 ? h : hn; }
    /* agent table of the collision dispatcher: shape type 0 -> kind A, 1 -> kind B */
    const u32 AD = al(0x3000); W32(CFG) = AD;
    for (u32 t = 0; t < 2; t++) for (u32 q = 0; q < 2; q++) for (u32 k = 0; k < 2; k++) W8(AD + (k ? 0x5A0 : 0x1A0) + 32 * q + t) = (u8)t;
    W32(AD + 0x9A0) = C_MKA; W32(AD + 0x9A0 + 20) = C_MKB;
    W32(V_AGA + 0x1C) = 0x0055F450u; W32(V_AGA + 0x24) = W32(V_AGA + 0x28) = W32(V_AGB + 0x28) = C_ENDA; W32(V_AGA + 0x18) = 0x0055F450u;
    W32(V_AGB + 0x1C) = C_CASTB; W32(V_AGB + 0x24) = C_ENDB; W32(V_AGB + 0x18) = C_CASTB;
    W32(V_SHAPE + 0x18) = C_RAY; W32(V_SHAPE + 0x24) = C_AABB;
    for (u32 t = 0; t < 2; t++) { SHP[t] = al(0x40); W32(SHP[t]) = V_SHAPE; W32(SHP[t] + 0xC) = t; }
    PSH = al(0x40); W32(PSH) = V_SHAPE; for (int k = 0; k < 3; k++) FL(PSH + 0x20 + 4 * k) = frnd(0.3f, 3.0f);
    /* bodies: big ones over everything, some at the origin, some round the player, the rest anywhere; coarse places in
     * some worlds, so that edges have equal keys */
    f32 pos[3] = { frnd(-900, 900), frnd(-300, 300), frnd(-900, 900) };
    if (seed % 7 == 0) near3((const f32[3]){ 0, 0, 0 }, 4.0f, pos);
    if (seed % 7 == 1) { pos[1] = frnd(-3, 3); if (seed & 8) pos[0] = frnd(-3, 3); }   /* apart on one or two axes only */
    const f32 first[3] = { pos[0], pos[1], pos[2] };   /* the stage's triangles are there */
    const bool stateful = seed % 4 == 1, coarse = seed % 3 == 0;
    const u32 nb = 6 + rnd() % (seed % 8 ? 50 : 220);
    for (u32 i = 0; i < nb; i++) {
        Body b; const u32 k = rnd() % 10;
        const f32 z[3] = { 0, 0, 0 };
        if (k == 0) { near3(z, 50, b.c); for (int j = 0; j < 3; j++) b.r[j] = frnd(200, 990); }
        else if (k == 1) { near3(z, 50, b.c); for (int j = 0; j < 3; j++) b.r[j] = rnd() % 2 ? 1000.0f : frnd(0.5f, 20); }
        else if (k < 4) { near3(z, 6, b.c); for (int j = 0; j < 3; j++) b.r[j] = frnd(0.2f, 6); }
        else if (k < 8) { near3(pos, 25, b.c); for (int j = 0; j < 3; j++) b.r[j] = frnd(0.2f, 25); }
        else { near3(z, 900, b.c); for (int j = 0; j < 3; j++) b.r[j] = frnd(0.2f, 60); }
        if (coarse) for (int j = 0; j < 3; j++) { b.c[j] = floorf(b.c[j]); b.r[j] = ceilf(b.r[j]); }
        const u32 lay = rnd() % 3 ? (rnd() % 4 ? L_HIT : L_HIT2) : rnd() % 2 ? L_MISS : L_NEVER;
        b.e = al(0x200); b.in = true; W32(b.e + 8) = W;
        mkcoll(b.e, SHP[stateful && rnd() % 12 == 0], lay, 1);
        for (int j = 0; j < 4; j++) FL(b.e + 0xA0 + 20 * j) = 1.0f;
        setpos(b.e, b); memcpy(b.c0, b.c, sizeof b.c);
        if (k >= 4 && k < 8 && rnd() % 2) W32(b.e + 0x10) = mkstage(b.r, (const f32[3]){ pos[0] - b.c[0], pos[1] - b.c[1], pos[2] - b.c[2] });   /* a part of the stage */
        B.push_back(b);
    }
    PX = mkphantom(L_PROXY, PSH); QX = mkphantom(seed % 6 == 2 ? L_PROXY : L_MISS2, PSH);
    W32(E + 32 * L_MISS2 + 0x10) = 1u << L_HIT;
    if (seed % 9 == 4) { W32(QX + 0x2C) = L_MISS2; W32(E + 32 * L_PROXY + 0x10) |= 1u << L_MISS2; }   /* a phantom that meets the proxy and bodies */
    /* phantoms with listeners: the six borders, now and then one inside */
    std::vector<Body> Z; u32 lis[7];
    for (u32 i = 0; i < 7; i++) {
        Body z; for (int k = 0; k < 3; k++) { z.c[k] = 0; z.r[k] = 1000; }
        const f32 e = seed % 2 ? 40000 : 1000;
        for (int k = 0; k < 3; k++) z.r[k] = e;
        if (i < 6) { z.c[i / 2] = i & 1 ? e * 0.99f : -e * 0.99f; z.r[i / 2] = e * 0.01f; }
        else { if (seed % 5 != 3) break; near3(seed & 16 ? pos : z.c, 8, z.c); for (int k = 0; k < 3; k++) z.r[k] = frnd(1, 10); }
        z.e = al(0x180); W32(z.e) = 0x00860D90u; W32(z.e + 8) = W;
        mkcoll(z.e, PSH, i == 6 && (seed & 32) ? L_NEVER : L_HIT, i < 6 ? 3 : 2);
        W32(z.e + 0x80) = al(16); W32(z.e + 0x88) = 0x80000004u; lis[i] = al(16); W32(lis[i]) = V_LIS; h_sp = 0; func_005DA530(z.e, lis[i], 0, 0, 0, 0, 0, 0, F8);
        W32(z.e + 0xC0) = al(4 * 512); W32(z.e + 0xC8) = 512;
        Z.push_back(z);
    }
    W32(V_LIS + 8) = C_HEAR0; W32(V_LIS + 0xC) = C_HEAR1;
    { const u32 l = al(64); W32(W + 0xE0) = l; u32 m = 0; W32(l + 4 * m++) = PX; W32(l + 4 * m++) = QX; for (Body &z : Z) W32(l + 4 * m++) = z.e; W32(W + 0xE4) = m; }
    { std::vector<Han> H;
      for (Body &b : B) { Han h; h.h = b.e + 0x24; for (int k = 0; k < 3; k++) { h.lo[k] = b.c[k] - b.r[k]; h.hi[k] = b.c[k] + b.r[k]; } H.push_back(h); }
      for (Body &b : Z) { Han h; h.h = b.e + 0x24; for (int k = 0; k < 3; k++) { h.lo[k] = b.c[k] - b.r[k]; h.hi[k] = b.c[k] + b.r[k]; } H.push_back(h); }
      for (u32 p : { PX, QX }) { Han h; h.h = p + 0x24; for (int k = 0; k < 3; k++) { h.lo[k] = 800; h.hi[k] = 801; } H.push_back(h); }
      build(H); }
    /* the script */
    const u32 v = al(64), save = heap;
    for (int s = 0; s < steps; s++) {
        heap = save;
        f32 to[3], q[3];
        near3(pos, rnd() % 8 ? 0.5f : 30.0f, pos);
        if (seed % 11 == 5 && rnd() % 6 == 0) pos[rnd() % 3] = (seed % 2 ? 40 : 1) * frnd(960, 984);   /* the edge of the world */
        for (int k = 0; k < 3; k++) if (fabsf(pos[k]) > (seed % 2 ? 39400 : 985)) pos[k] = 0;
        const u32 calls = 4 + rnd() % 14;
        f32 anchor[3]; near3(rnd() % 4 ? first : pos, 1.0f, anchor);
        if (rnd() % 2) for (u32 c = 3 + rnd() % 14; c; c--) {   /* an update's rays round the player */
            near3(anchor, 1.0f, q); for (int k = 0; k < 3; k++) to[k] = q[k]; to[rnd() % 3] += frnd(-2.0f, 2.0f);
            if (rnd() % 8 == 0) near3(q, 20.0f, to);
            gray(q, to, rnd() % 16 ? L_RAY : L_HIT);
            if (rnd() % 5 == 0) {   /* a body that the rays see moves between them */
                std::vector<u32> ix; for (u32 j = rnd() % (u32)B.size(), m = 0; m < B.size() && ix.empty(); m++, j++) if (W32(B[j % B.size()].e + 0x2C) == L_HIT) ix.push_back(j % (u32)B.size());
                if (!ix.empty()) { Body &b = B[ix[0]]; const f32 far[3] = { 700, 700, 700 }; near3(rnd() % 3 == 0 ? far : b.c0, rnd() % 2 ? 0.0f : 2.0f, b.c); setpos(B[ix[0]].e, B[ix[0]]); movebodies(ix, rnd() % 2); }
            }
        }
        for (u32 c = 0; c < calls; c++) {
            const u32 k = rnd() % 32;
            /* an update's own order most of the time */
            if (k < 5) { memset((void *)(uintptr_t)v, 0, 64); FL(v + 4) = rnd() % 2 ? 0.1f : 0.15f;
                if (rnd() % 16 == 0) for (int j = 0; j < 3; j++) FL(v + 4 * j) = frnd(-40, 40);
                h_sp = 0; func_005DAE10(PX, v, 0, 0, 0, 0, 0, 0, 0.0f, 0, 0, 0, 0, 0, 0, 0); }
            else if (k < 8) { for (int j = 0; j < 16; j++) FL(v + 4 * j) = j % 5 ? 0.0f : 1.0f;
                if (rnd() % 2) FL(v) = frnd(-1, 1);
                FL(v + 0x34) = 0.15f; if (rnd() % 8 == 0) for (int j = 0; j < 3; j++) FL(v + 0x30 + 4 * j) = pos[j];
                h_sp = 0; func_005DAD30(PX, v, 0, 0, 0, 0, 0, 0, F8); }
            else if (k < 16) { near3(pos, 0.2f, q); near3(q, 2.0f, to); cast(PX, q, to, rnd() % 2 ? 0.15f : 0.1f, 'P'); }
            else if (k < 18) { near3(pos, 6.0f, q); near3(q, 2.0f, to); cast(QX, q, to, 0.1f, 'Q'); }
            else if (k < 24) { near3(pos, 5.0f, q); near3(q, 20.0f, to); if (rnd() % 6 == 0) near3((const f32[3]){ 0, 0, 0 }, 3.0f, q); ray(q, to, rnd() % 4 ? L_RAY : L_HIT); }
            else if (k < 30) {   /* moved bodies; the locked ones as in the world step */
                std::vector<u32> ix; const u32 m = k < 27 ? 1 : 1 + rnd() % 5; const bool any = rnd() % 8 == 0;
                for (u32 j = 0; j < m; j++) { const u32 i = rnd() % (u32)B.size(); const u32 l = W32(B[i].e + 0x2C); if ((any || l == L_MISS || l == L_NEVER) && std::find(ix.begin(), ix.end(), i) == ix.end()) ix.push_back(i); }
                for (u32 i : ix) { const u32 w = rnd() % 4; if (w == 0) near3(pos, 4, B[i].c); else if (w == 1) near3((const f32[3]){ 0, 0, 0 }, 4, B[i].c); else near3(B[i].c, 1.0f, B[i].c); setpos(B[i].e, B[i]); }
                if (!ix.empty()) movebodies(ix, rnd() % 2);
            } else if (k == 30 && rnd() % 2) { h_sp = 0; OUT("N"); func_005D9420(PX, 0x3000, 0, 0, 0, 0, 0, 0, F8); OUT("\n"); }
            else if (k == 30) {   /* a sensor set to its place every update: position, then transform; now and then a step aside */
                const u32 p = rnd() % 3 ? QX : PX; memset((void *)(uintptr_t)v, 0, 64);
                for (int j = 0; j < 3; j++) { FL(v + 20 * j) = 1.0f; FL(v + 0x30 + 4 * j) = first[j]; }
                for (u32 n = 2 + rnd() % 3; n; n--) {
                    if (rnd() % 4 == 0) FL(v + 0x30 + 4 * (rnd() % 3)) += frnd(-3.0f, 3.0f);
                    h_sp = 0; if (n & 1) func_005DAE10(p, v + 0x30, 0, 0, 0, 0, 0, 0, F8); else func_005DAD30(p, v, 0, 0, 0, 0, 0, 0, F8);
                }
            }
            else if (k == 31 && rnd() % 2) {   /* the game sets a layer: func_001FAF80 a phantom's, func_001FBF60 and func_001EFD40 a body's */
                static const u8 bl[6] = { L_HIT, L_HIT, L_HIT2, L_MISS, L_NEVER, L_HIT }, pl[4] = { L_PROXY, L_PROXY, L_MISS2, L_NEVER };
                const u32 t = al(0x30), i = rnd() % (u32)B.size(), wh = rnd() % 8;
                h_sp = 0;
                if (wh < 2) { W32(t + 0x24) = wh ? QX : PX; const u32 l = pl[rnd() % 4]; OUT("L%c%u\n", wh ? 'Q' : 'P', l); func_001FAF80(t, l, 0, 0, 0, 0, 0, 0, F8); }
                else if (B[i].in) { W32(t + 0x20) = B[i].e; const u32 l = bl[rnd() % 6]; OUT("L%u %u\n", idof(B[i].e + 0x10), l); (rnd() % 2 ? func_001FBF60 : func_001EFD40)(t, l, 0, 0, 0, 0, 0, 0, F8); }
            }
            else if (k == 31 && rnd() % 2) {   /* a body leaves the world or comes back */
                const u32 i = rnd() % (u32)B.size(); newvecs();
if (B[i].in) vcall(SAP, 0x24, B[i].e + 0x24, vecs[1]);
                else { const u32 bx = al(32); boxof(B[i], bx); vcall(SAP, 0x1C, B[i].e + 0x24, bx, vecs[0]); }
                B[i].in = !B[i].in; dispatch();
                if (!B[i].in && rnd() % 2) {   /* ... or is put elsewhere at once: as many objects as before when the next ray comes */
                    near3(pos, 6, B[i].c); setpos(B[i].e, B[i]); newvecs();
                    const u32 bx = al(32); boxof(B[i], bx); vcall(SAP, 0x1C, B[i].e + 0x24, bx, vecs[0]);
                    B[i].in = true; dispatch(); near3(pos, 5.0f, q); near3(q, 20.0f, to); ray(q, to, L_RAY);
                }
            }
            else if (k == 31) {   /* a phantom loses its listener or gets one, mostly the one inside */
                const u32 i = rnd() % 4 ? (u32)Z.size() - 1 : rnd() % (u32)Z.size();
                h_sp = 0; OUT("H%u %u\n", i, W32(Z[i].e + 0x84));
                (W32(Z[i].e + 0x84) ? func_005DA5A0 : func_005DA530)(Z[i].e, lis[i], 0, 0, 0, 0, 0, 0, F8);
            }
        }
    }
    near3(pos, 0.2f, pos); cast(PX, pos, pos, 0.1f, 'P');
    OUT("== %u\n", seed);
    memset((void *)(uintptr_t)v, 0, 64); FL(v + 4) = 0.1f;
    h_sp = 0; func_005DAE10(PX, v, 0, 0, 0, 0, 0, 0, F8);   /* noted, and no cast comes: the memory is wiped next */
}
int main(int argc, char **argv) {
    const int seeds = argc > 2 ? atoi(argv[2]) : 200, steps = argc > 3 ? atoi(argv[3]) : 60, first = argc > 4 ? atoi(argv[4]) : 1;
    if (mmap((void *)(uintptr_t)LO, HI - LO, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) return 2;
    FILE *f = fopen(argv[1], "rb"); if (!f) return 2;
    static u8 elf[16 << 20]; const size_t n = fread(elf, 1, sizeof elf, f); fclose(f);
    const u32 ph = *(u32 *)(elf + 0x1C); const u16 pn = *(u16 *)(elf + 0x2C);
    for (int s = first; s < first + seeds; s++) {
        memset((void *)(uintptr_t)LO, 0, HI - LO);
        for (u16 i = 0; i < pn; i++) {
            const u32 *p = (const u32 *)(elf + ph + 32 * i);
            if (p[0] != 1) continue;
            for (u32 k = 0; k < p[4] && p[1] + k < n; k++) if (p[2] + k >= LO && p[2] + k < 0x00A00000u) W8(p[2] + k) = elf[p[1] + k];
        }
        world((u32)s, steps);
    }
    fprintf(stderr, "%u lines\n", nout);
    return 0;
}
