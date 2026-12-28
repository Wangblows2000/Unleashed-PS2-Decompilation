/* Host part of tests/asm_c/test_nncull.sh: src/platform/dc_nncull.c against the translated originals (bin2asm + mips2c
 * of SLUS_218.46). PS2 window 0x00700000-0x01100000 mapped at its own address; the NN cull globals live in it.
 * Matrices: view-like (rotation x scale x translation) in half the cases, else random; planes: built like a frustum
 * (inner and outer ones) or random; centres near the volume so that every return value is met (counted, printed);
 * exact ties (a volume that touches a plane); special floats (signed zeros, denormals, +-max, Inf) mixed in, no NaN inputs. Both projection modes.
 * Compared: the return value's bits, the whole heap / globals area. Node trees: 1-40 nodes, chains and children. */
#include <math.h>
#include <signal.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef int16_t s16;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile s16 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define HEAP 0x00900000u
#define HSZ  0x00004000u
#define NODES HEAP
#define FLG  (HEAP + 0x2000u)
#define MTX  (HEAP + 0x3000u)
#define CEN  (HEAP + 0x3100u)
#define GLO1 0x00873C00u
#define GLO2 0x0089C000u
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
#define FA f32, f32, f32, f32, f32, f32, f32, f32
#define IA u32, u32, u32, u32, u32, u32, u32, u32
f32 func_00516C70(IA, FA); u32 func_005160C0(IA, FA), func_005157C0(IA, FA), func_00516800(IA, FA), func_005165D0(IA, FA), func_00518230(IA, FA);
f32 __wrap_func_00516C70(u32); u32 __wrap_func_005160C0(u32, u32, f32); u32 __wrap_func_005157C0(u32, u32, f32, f32, f32);
u32 __wrap_func_00516800(u32, u32); u32 __wrap_func_005165D0(u32, u32, u32, u32, u32, f32);
u32 func_005169E0(IA, FA), func_005325B0(IA, FA); u32 __wrap_func_005169E0(u32, u32); u32 __wrap_func_005325B0(u32, u32, u32, u32);
/* 0x5169E0 / 0x5325B0: the transforms they call, as recording stubs that change the matrix by their arguments */
static u32 tlog[2][512], tn[2], tp;
static void tl(u32 v) { if (tn[tp] < 512) tlog[tp][tn[tp]] = v; tn[tp]++; }
static u32 tw(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static void tmul(u32 m, u32 id, f32 a, f32 b, f32 c) { tl(id); tl(tw(a)); tl(tw(b)); tl(tw(c)); for (int k = 0; k < 16; k++) tl(M32(m + 4 * k)); for (int k = 0; k < 3; k++) { MF(m + 48 + 4 * k) += a; MF(m + 4 * k) *= 1.0f + b * 0.01f; MF(m + 16 + 4 * k) += c * 0.001f; } }
u32 func_0051A0B0(u32 m, f32 x, f32 y, f32 z) { tmul(m, 1, x, y, z); return 0; }
u32 func_00519A10(u32 m, u32 x, u32 y, u32 z) { tmul(m, 2, (f32)(s16)x, (f32)(s16)y, (f32)(s16)z); return 0; }
u32 func_00519BD0(u32 m, u32 x, u32 y, u32 z) { tmul(m, 3, (f32)(s16)x, (f32)(s16)y, (f32)(s16)z); return 0; }
u32 func_00519D90(u32 m, u32 x, u32 y, u32 z) { tmul(m, 4, (f32)(s16)x, (f32)(s16)y, (f32)(s16)z); return 0; }
u32 func_00518450(u32 d, u32 s) { tl(5); tl(s); for (int k = 0; k < 16; k++) M32(d + 4 * k) = M32(s + 4 * k); return 0; }
u32 func_00518310(u32 d, u32 s) { tl(6); tl(s); for (int k = 0; k < 16; k++) MF(d + 4 * k) = MF(s + 4 * (k ^ 1)); return 0; }
u32 func_005184C0(u32 d, u32 a, u32 b) {
    f32 t[16]; tl(7);
    for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++) t[4 * c + r] = MF(a + 4 * r) * MF(b + 16 * c) + MF(a + 16 + 4 * r) * MF(b + 16 * c + 4) + MF(a + 32 + 4 * r) * MF(b + 16 * c + 8) + MF(a + 48 + 4 * r) * MF(b + 16 * c + 12);
    for (int k = 0; k < 16; k++) MF(d + 4 * k) = t[k];
    return d;
}
u32 func_000D9530(u32) { return 0; } u32 func_00518E40(u32, u32, u32, u32, u32, u32) { return 0; }   /* the rings' draws: test_rings.sh */
extern u32 dc_nncull_chip, dc_nncull_dist;
u32 func_0029E220(IA, FA), func_00108680(IA, FA);
void __wrap_func_0029E220(u32, u32, u32); void __wrap_func_00108680(u32, u32, u32);
int dc_hid_ring(u32) { return 0; }
void __real_func_0029E220(u32 a, u32 b, u32 c) { h_sp = 0; func_0029E220(a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
void __real_func_00108680(u32 a, u32 b, u32 c) { h_sp = 0; func_00108680(a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 dc_ns_root(u32); extern u32 dc_ns_key[64][8];
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 fb(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static u32 bits(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 un(void) { return (f32)(rnd() % 2000001) / 1000000.0f - 1.0f; }
static f32 rflt(void) {
    switch (rnd() % 60) {
    case 0: return 0.0f;
    case 1: return -0.0f;
    case 2: return fb(0x7F7FFFFFu | ((rnd() & 1) << 31));
    case 3: return fb(0x7F800000u | ((rnd() & 1) << 31));
    case 4: return fb(rnd() & 0x807FFFFFu);
    case 5: return fb(0x7E000000u | (rnd() & 0x80FFFFFFu));
    default: return un() * 100.0f;
    }
}
static void matrix(u32 a, int view) {
    if (!view) { for (int k = 0; k < 16; k++) MF(a + 4 * k) = rflt(); return; }
    f32 q[4], n = 0; for (int k = 0; k < 4; k++) { q[k] = un(); n += q[k] * q[k]; }
    n = sqrtf(n + 1e-9f); for (int k = 0; k < 4; k++) q[k] /= n;
    const f32 x = q[0], y = q[1], z = q[2], w = q[3];
    f32 r[9] = {1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 2 * (x * y - z * w), 1 - 2 * (x * x + z * z),
                2 * (y * z + x * w), 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)};
    for (int i = 0; i < 3; i++) {
        const f32 s = view == 2 ? 1.0f + un() * 1e-4f : 0.2f + fabsf(un()) * 2;
        for (int j = 0; j < 3; j++) MF(a + 16 * i + 4 * j) = r[3 * i + j] * s;
        MF(a + 16 * i + 12) = 0;
        MF(a + 48 + 4 * i) = un() * 40;
    }
    MF(a + 60) = 1;
}
static void view(void) {   /* near / far, the inner planes and the wider outer ones */
    M32(0x00873CD0u) = rnd() % 3 == 0 ? 1 : rnd() % 3;
    if (rnd() % 8 == 0) {
        MF(0x0089C794u) = rflt(); MF(0x0089C790u) = rflt();
        for (int k = 0; k < 16; k++) MF(0x0089C0A0u + 4 * k) = rflt();
        return;
    }
    MF(0x0089C794u) = 1.0f + fabsf(un()); MF(0x0089C790u) = 60.0f + un() * 30;
    const int par = M32(0x00873CD0u) == 1;
    for (int k = 0; k < 8; k++) {
        const f32 ang = (k < 4 ? 0.5f : 0.9f) + un() * 0.05f, sg = k & 1 ? -1.0f : 1.0f;
        const u32 p = 0x0089C0A0u + 8 * k;
        if (par) { MF(p) = sg * (k < 4 ? 25.0f : 45.0f) + un(); MF(p + 4) = un(); }
        else { MF(p) = sg * cosf(ang); MF(p + 4) = sinf(ang); }
    }
}
static u8 a0[HSZ], a1[HSZ], g0[0x1800], g1[0x1800];
static void save(u8 *h, u8 *g) { memcpy(h, (void *)(uintptr_t)HEAP, HSZ); memcpy(g, (void *)(uintptr_t)GLO1, 0x400); memcpy(g + 0x400, (void *)(uintptr_t)GLO2, 0x1000); }
static void load(const u8 *h, const u8 *g) { memcpy((void *)(uintptr_t)HEAP, h, HSZ); memcpy((void *)(uintptr_t)GLO1, g, 0x400); memcpy((void *)(uintptr_t)GLO2, g + 0x400, 0x1000); }
static long fails, cases, hist[4][65];
static void chk(const char *w, u32 r0, u32 r1, int mem) {
    cases++;
    if (r0 != r1 || mem) if (fails++ < 10) printf("test_nncull: %s MISMATCH case %ld: %08x / %08x mem %d\n", w, cases, r0, r1, mem);
}
#define Z8 0xDEADBEEFu, 0xDEADBEEFu
/* the draw distance (no original): a CStageChip's model is "outside" past 200 units + 2 radii between the eye and the
 * sphere's nearest point, longer by the lens; the same at every angle of the camera; nothing else changes */
static void draw_distance(void) {
    const u32 chip = HEAP + 0x3400u;
    long n[2] = {0, 0}, same = 0;
    for (int i = 0; i < 400000; i++) {
        matrix(MTX, 2); view(); if (rnd() & 1) { MF(0x0089C794u) = 1.0f; MF(0x0089C790u) = 6000.0f; }
        const double p11 = rnd() & 1 ? 1.2 + 0.54 * (rnd() % 1000) / 1000.0 : 1.74 + 6.0 * (rnd() % 1000) / 1000.0;
        MF(0x0089C6F4u) = (f32)p11;
        const double r = exp(un() * 3 + 4), lim = (200.0 + 3.0 * r) * (p11 > 1.74 ? p11 / 1.74 : 1.0), d = lim * (1.0 + 0.5 * un());
        if (fabs(d / lim - 1.0) < 1e-3) continue;
        /* the camera at the origin of a random rotation, the sphere at distance d along a random direction */
        const f32 dir[3] = {un(), un(), un()}; const double l = sqrt((double)dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]);
        if (l < 0.05) continue;
        double sc = 0; for (int k = 0; k < 3; k++) { sc += (double)MF(MTX + 4 * k) * MF(MTX + 4 * k); MF(MTX + 48 + 4 * k) = 0; }
        for (int k = 0; k < 3; k++) MF(CEN + 4 * k) = (f32)(dir[k] / l * d / sqrt(sc));
        const u32 par = M32(0x00873CD0u) == 1;
        dc_nncull_chip = 0; const u32 off = __wrap_func_005160C0(CEN, MTX, (f32)r);
        dc_nncull_chip = chip; const u32 on = __wrap_func_005160C0(CEN, MTX, (f32)r);
        for (int k = 0; k < 3; k++) MF(chip + 0x160u + 4 * k) = MF(CEN + 4 * k);
        const u32 own = __wrap_func_005160C0(chip + 0x160u, MTX, (f32)r);
        dc_nncull_chip = 0;
        const int past = d > lim && !par;
        cases++;
        if (on != (past ? 0x10u : off) || own != off) if (fails++ < 10) printf("test_nncull: draw distance: %x / %x, chip's own test %x at %g, radius %g, p11 %g (limit %g) par %u\n", off, on, own, d, r, p11, lim, par);
        if (off != 0x10) n[past]++;
        same += off == on;
    }
    if (n[0] < 1000 || n[1] < 1000 || dc_nncull_dist != (u32)n[1]) { printf("test_nncull: draw distance: kept %ld, cut %ld, counted %u\n", n[0], n[1], dc_nncull_dist); fails++; }
}
/* small objects (no original), an own model of the rule in double: enemy / gimmick classes in mode 4; the owner's sphere (all its models of
 * the last picture) at its nearest one, 3 pixels, never within 116 units, back in at 1 / 1.2; whole or not at all; the ring list keeps its order */
extern "C" { extern u32 dc_nncull_own, dc_nncull_pic, dc_nncull_small; f32 dc_nncull_part(void); void dc_nncull_classes_new(void); u32 __wrap_func_005339B0(u32, u32, u32, u32, u32, u32, u32);
static u32 rl[600], rn, rcalls; u32 __real_func_005339B0(u32, u32 l, u32 st, u32 a3, u32, u32 n, u32) { rcalls++; rn = n; if (st || a3 != 0x105) rn = ~0u; for (u32 i = 0; i < n; i++) rl[i] = M32(l + 4 * i); return 7; } }
static void small_objects(void) {
    static const char *const nm[] = { "EnmSpinner", "GimSonicSpring", "StaticGimRing", "CSonic", "BossPhoenix", "EnmDarkGaiaEye", "StaticX", "CEnm" };
    const u32 own = HEAP + 0x3400u, vt = HEAP + 0x3480u, ti = HEAP + 0x3510u, str = HEAP + 0x3540u, ob = HEAP + 0x3600u, tr = HEAP + 0x3640u;
    long n[2] = {0, 0}, held = 0, seen = 0, multi = 0, gaps = 0; u32 want = 0;
    for (int k = 0; k < 8; k++) { M32(vt + 16 * k) = ti + 4 * k; M32(ti + 4 * k) = str + 16 * k; strcpy((char *)(uintptr_t)(str + 16 * k), nm[k]); } M32(ob + 0x30) = tr; M32(tr) = 0xB; M32(ob + 0x28) = 0;
    dc_nncull_small = 0;
    for (int i = 0; i < 100000; i++) {
        const int c = rnd() % 3 ? rnd() % 3 : rnd() % 8, mode = rnd() % 6 ? 4 : 6, parts = rnd() & 1 ? 1 : 2 + rnd() % 3; M32(own + 0x1C) = vt + 16 * c; M32(0x0087099Cu) = mode;
        matrix(MTX, 2); view(); MF(0x0089C794u) = 1.0f; MF(0x0089C790u) = 6000.0f;
        for (int k = 0; k < 3; k++) MF(MTX + 48 + 4 * k) = 0;
        const double p11 = 1.2 + 2.0 * (rnd() % 1000) / 1000.0, r = exp(un() * 2), wide = parts > 1 ? exp(un() * 2) : 0; MF(0x0089C6F4u) = (f32)p11; MF(ob + 0xC) = (f32)r;
        f32 dir[3] = {un(), un(), un()}; const double l = sqrt((double)dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2]); if (l < 0.05) continue;
        double off3[4][3], R = r; for (int q = 0; q < parts; q++) { double e = 0; for (int k = 0; k < 3; k++) { off3[q][k] = q ? un() * wide : 0; e += off3[q][k] * off3[q][k]; } if (sqrt(e) + r > R) R = sqrt(e) + r; }
        const u32 par = M32(0x00873CD0u) == 1; const int cls = c < 3 && mode == 4 && !par;
        const double fin = R * p11 * 240.0 / 3.6, in = fin > 116.0 ? fin : 116.0;
        int have = 0, out = 0, tie = 0; double near_ = 0;
        dc_nncull_pic += 5;   /* no last picture */
        for (int step = 0; step < 7; step++) {
            dc_nncull_pic++;
            if (step == 5) { dc_nncull_pic++; have = 0; gaps++; }   /* not tested in one picture */
            if (have) out = near_ > (out ? in : 1.2 * in); else out = 0;
            const double d = in * (0.7 + 0.8 * (rnd() % 1000) / 1000.0); double nn = 1e30;
            for (int q = 0; q < parts; q++) {
                double pos[3], e = 0; for (int k = 0; k < 3; k++) { pos[k] = dir[k] / l * d + off3[q][k]; MF(ob + 4 * k) = (f32)pos[k]; e += pos[k] * pos[k]; } e = sqrt(e); if (e < nn) nn = e;
                dc_nncull_own = 0; const u32 off = __wrap_func_005169E0(ob, MTX), raw = __wrap_func_005160C0(ob, MTX, (f32)r);
                dc_nncull_own = own; const u32 set = __wrap_func_005160C0(ob, MTX, (f32)r), on = __wrap_func_005169E0(ob, MTX); dc_nncull_own = 0;
                const int cut = cls && out; cases++;
                dc_nncull_own = own; const f32 pt = dc_nncull_part(); dc_nncull_own = 0;   /* its parts: under 0.75 pixels in radius */
                if (cls ? !(fabs(pt - p11 * 320.0) < 1e-2) : pt != 0.0f) if (fails++ < 10) printf("test_nncull: parts of %s mode %d: %g, p11 %g\n", nm[c], mode, (double)pt, p11);
                if (on != (cut ? 1u : off) || set != raw) if (!tie && fails++ < 10) printf("test_nncull: small objects: %x / %x, set %x / %x, %s mode %d, part %d of %d, was at %g, limit %g, step %d\n", off, on, set, raw, nm[c], mode, q, parts, near_, in, step);
                if (cls && off != 1) { n[cut]++; want += cut; multi += cut && parts > 1; }
                if (cut && near_ < 1.2 * in) held++; seen += cls && fin < 116.0;
            }
            near_ = nn; have = 1;
            if (fabs(near_ / in - 1) < 3e-3 || fabs(near_ / in - 1.2) < 3e-3) break;   /* a tie: the next answer is open */
        }
    }
    if (n[0] < 1000 || n[1] < 1000 || held < 1000 || seen < 1000 || multi < 1000 || !gaps || dc_nncull_small != want) { printf("test_nncull: small objects: kept %ld, cut %ld (%u counted, %u expected), held %ld, near %ld, of several models %ld\n", n[0], n[1], dc_nncull_small, want, held, seen, multi); fails++; }
    {   /* two classes that share a place in the kept answers, in turn in every picture; then the first vtable with another class after a gap */
        const u32 va = vt, own2 = own + 0x40; u32 vb = HEAP + 0x3800u; while (vb * 2654435761u >> 27 != va * 2654435761u >> 27) vb += 4;
        M32(vb) = ti + 4 * 3; M32(own + 0x1C) = va; M32(own2 + 0x1C) = vb; M32(0x0087099Cu) = 4;   /* EnmSpinner, CSonic */
        for (int k = 0; k < 16; k++) { MF(MTX + 4 * k) = k % 5 ? 0.0f : 1.0f; MF(0x0089C0A0u + 4 * k) = (f32)(k & 1); }   /* everything before the eye is in the view */
        M32(0x00873CD0u) = 0; MF(0x0089C794u) = 1.0f; MF(0x0089C790u) = 6000.0f; MF(0x0089C6F4u) = 1.5f;
        for (int k = 0; k < 3; k++) { MF(MTX + 48 + 4 * k) = 0; MF(ob + 4 * k) = k == 2 ? -2000.0f : 0; } MF(ob + 0xC) = 0.5f;
        for (int part = 0; part < 3; part++) {   /* 2: another overlay with no picture between */
            if (part < 2) dc_nncull_pic += 5; if (part == 2) dc_nncull_classes_new(); M32(va) = ti + 4 * (part == 1 ? 3 : 0);
            for (int q = 0; q < 4; q++) {
                dc_nncull_pic++; u32 c0 = dc_nncull_small; dc_nncull_own = own2; if (!part) __wrap_func_005169E0(ob, MTX); const u32 b = dc_nncull_small - c0;
                c0 = dc_nncull_small; dc_nncull_own = own; __wrap_func_005169E0(ob, MTX); const u32 a = dc_nncull_small - c0; dc_nncull_own = 0; cases++;   /* the first vtable last: its answer stays */
                if (a != (u32)(q && part != 1) || b) if (fails++ < 10) printf("test_nncull: kept class: part %d picture %d: %u %u\n", part, q, a, b);
            }
        }
        M32(va) = ti;
    }
    /* rings: the same places in other matrix slots from call to call, of two sizes in every other list; all kept in another mode of the game */
    M32(0x0087099Cu) = 4; M32(0x00873CD0u) = 0; MF(ob + 0xC) = 0.4f; for (int k = 0; k < 3; k++) MF(ob + 4 * k) = 0;
    long rk[2] = {0, 0};
    for (int i = 0; i < 20000; i++) {
        const double p11 = rnd() & 1 ? 1.7 : 3.0; MF(0x0089C6F4u) = (f32)p11; const int other = !(rnd() & 7), sizes = rnd() & 1; M32(0x0087099Cu) = other ? 6 : 4;
        const u32 L = HEAP + 0x1000u, m = 1 + rnd() % 20; double z[20], lim[20]; f32 sc[20];
        for (u32 k = 0; k < m; k++) { sc[k] = sizes && (rnd() & 1) ? 1.5f : 1.0f; const double fin = 0.4 * sc[k] * p11 * 240.0 / 1.5; lim[k] = fin > 116.0 ? fin : 116.0; do z[k] = lim[k] * (0.6 + 0.8 * (rnd() % 1000) / 1000.0); while (fabs(z[k] / lim[k] - 1) < 1e-3); }
        for (int call = 0; call < 3; call++) {
            u32 w[20], wn = 0; const u32 rot = rnd() % m;
            for (u32 k = 0; k < m; k++) {
                const u32 a = NODES + 0x40u * ((k + rot) % m); for (int q = 0; q < 16; q++) MF(a + 4 * q) = q % 5 ? 0.0f : q < 15 ? sc[k] : 1.0f;
                MF(a + 56) = (f32)-z[k]; M32(L + 4 * k) = a; if (other || z[k] < lim[k]) w[wn++] = a; rk[z[k] < lim[k]]++;
            }
            rcalls = 0; const u32 v = __wrap_func_005339B0(ob, L, 0, 0x105, 0, m, 0); cases++;
            if (rcalls != (wn != 0) || (wn && (rn != wn || memcmp(rl, w, 4 * wn) || v != 7))) if (fails++ < 10) printf("test_nncull: rings: %u of %u kept, %u expected\n", rn, m, wn);
        }
    }
    if (rk[0] < 1000 || rk[1] < 1000) { printf("test_nncull: rings %ld %ld\n", rk[0], rk[1]); fails++; }
}
/* ---- the resident spheres (dc_nnsphere.c): model files loaded, bound, bound again, released and replaced in place; every object test with the
 * file unreadable (a read is a SIGSEGV: fails) while its entry is there, against the original on the readable file */
#define FILES 0x01200000u
#define FSZ   0x2000u   /* a file: two pages; the second one holds the root node, the sub-objects and the relocation list */
#define FMAX  700u
static void touched(int) { static const char m[] = "test_nncull: resident spheres: the model file was read\n"; (void)!write(1, m, sizeof m - 1); _exit(1); }
static u32 fobj[FMAX]; static u8 frel[FMAX];
static void fload(u32 i, int kind) {   /* kind 0: another model; 1: the same sphere, another root node and types */
    const u32 f = FILES + FSZ * i, b = f + 0x20, r = f + 0x1800u;
    f32 keep[4]; memcpy(keep, (void *)(uintptr_t)(fobj[i] ? fobj[i] : f), 16);
    memset((void *)(uintptr_t)f, 0xEE, FSZ);
    if (!fobj[i] || !kind) fobj[i] = b + 0x40 + 0x10 * (rnd() % 0x80);
    const u32 ob = fobj[i], nd = f + 0x1000u + 0x10 * (rnd() % 4), sb = f + 0x1400u; frel[i] = i % 4 == 0;
    M32(f) = 0x4649534E; M32(f + 8) = 3; M32(f + 0xC) = 0x20; M32(f + 0x14) = r - f;
    M32(b) = 0x4C54534E; M32(b + 4) = 4; M32(b + 8) = 0; M32(b + 0xC) = 0x424F534E; M32(b + 0x10) = 4; M32(b + 0x14) = ob - b; M32(b + 0x18) = 0x444E454E;
    M32(r + 8) = 2; M32(r + 0xC) = 0; M32(r + 0x10) = ob + 0x30 - b; M32(r + 0x14) = ob + 0x3C - b;
    for (int k = 0; k < 3; k++) MF(ob + 4 * k) = un() * 45;
    MF(ob + 0xC) = rnd() % 8 ? fabsf(un()) * 20 : rnd() & 1 ? 0.0f : -0.0f;
    if (kind) memcpy((void *)(uintptr_t)ob, keep, 16);
    M32(ob + 0x30) = nd - b; M32(ob + 0x38) = rnd() % 5; M32(ob + 0x3C) = sb - b;
    for (u32 k = 0; k < 5; k++) M32(sb + 0x14 * k) = rnd();
    M32(nd) = rnd() % 10 ? rnd() | 0xB : rnd();
    for (int k = 0; k < 3; k++) { MF(nd + 0xC + 4 * k) = un() * 20; M32(nd + 0x18 + 4 * k) = rnd(); }
    matrix(nd + 0x30, 1);
}
static void fbind(u32 i, int again) {   /* every 4th file: the effect models' bind, which relocates at every call: bound once a load */
    const u32 out = HEAP + 0x3F00u;
    if (frel[i] && again) return;
    (frel[i] ? __wrap_func_00108680 : __wrap_func_0029E220)(out, 0, FILES + FSZ * i); cases++;
    if (M32(out) != fobj[i] && fails++ < 10) printf("test_nncull: resident spheres: bound %08x, not %08x\n", M32(out), fobj[i]);
}
static void resident(long N) {
    if (mmap((void *)(uintptr_t)FILES, FSZ * FMAX, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)FILES) { printf("map files\n"); exit(2); }
    signal(SIGSEGV, touched); dc_nncull_chip = 0; dc_nncull_own = 0;
    long hit[2] = {0, 0}, miss[2] = {0, 0}, out[4] = {0, 0, 0, 0}, moved = 0;
    for (int big = 0; big < 2; big++) {   /* as many models as a stage has, then more than the table holds */
        const u32 n = big ? FMAX : 300; memset(fobj, 0, sizeof fobj); memset(dc_ns_key, 0, sizeof dc_ns_key);
        for (u32 i = 0; i < n; i++) { fload(i, 0); fbind(i, 0); }
        for (long c = 0; c < N; c++) {
            const u32 i = rnd() % n, w = rnd() % 64;
            if (w < 2) { fload(i, (int)w); fbind(i, 0); } else if (w == 2) fbind(i, 1);
            matrix(MTX, 1 + (int)(rnd() % 2)); view();
            const u32 ob = fobj[i], *fl = 0, *set = dc_ns_key[ob * 2654435761u >> 26];
            for (int k = 0; k < 8 && !fl; k++) if ((set[k] ^ ob << 7) < 0x200u) fl = set + k;
            const bool res = fl && (!(*fl & 0x40) || dc_ns_root(ob)); u32 v[2];
            for (tp = 0; tp < 2; tp++) {
                tn[tp] = 0; h_sp = 0;
                if (tp && res) mprotect((void *)(uintptr_t)(FILES + FSZ * i), FSZ, PROT_NONE);
                v[tp] = tp ? __wrap_func_005169E0(ob, MTX) : func_005169E0(ob, MTX, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            tp = 0; if (res) mprotect((void *)(uintptr_t)(FILES + FSZ * i), FSZ, PROT_READ | PROT_WRITE);
            if (fl) {   /* the types: bit 3 q + p, some sub-object with type bits p and 8 + q */
                u32 f = M32(ob + 0x38) ? 0 : 0x80;
                for (u32 k = 0; k < M32(ob + 0x38); k++) for (u32 q = 0; q < 2; q++) for (u32 p = 0; p < 3; p++)
                    { const u32 ty = M32(M32(ob + 0x3C) + 0x14 * k); if ((ty >> p & 1) && (ty >> (8 + q) & 1)) f |= 1u << (3 * q + p); }
                chk("resident types", f, *fl & 0xBF, 0);
            }
            chk("resident 5169E0", v[0], v[1], tn[0] != tn[1] || memcmp(tlog[0], tlog[1], sizeof(u32) * (tn[0] < 512 ? tn[0] : 512)));
            (res ? hit : miss)[big]++; out[v[0] & 3]++; moved += res && (*fl & 0x40);
        }
    }
    signal(SIGSEGV, SIG_DFL);
    if (!out[0] || !out[1] || !out[2] || !moved || !miss[1]) fails++;
    printf("test_nncull: resident spheres: 300 models %ld of %ld tests without the file, %u models %ld of %ld; %ld with a moved root; results %ld %ld %ld\n",
           hit[0], hit[0] + miss[0], FMAX, hit[1], hit[1] + miss[1], moved, out[0], out[1], out[2]);
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) == MAP_FAILED) { perror("mmap"); return 2; }
    const f32 P = 7.5f;
    const long N = getenv("CASES") ? atol(getenv("CASES")) : 3000000;
    for (long i = 0; i < N; i++) {
        matrix(MTX, i % 2 ? 1 + (int)(rnd() % 2) : 0); view();
        const int wild = rnd() % 8 == 0;
        for (int k = 0; k < 3; k++) MF(CEN + 4 * k) = wild ? rflt() : un() * 45;
        f32 r = wild ? rflt() : fabsf(un()) * (rnd() & 1 ? 30 : 4);
        const f32 hx = wild ? rflt() : fabsf(un()) * 12, hy = wild ? rflt() : fabsf(un()) * 12, hz = wild ? rflt() : un() * 12;
        h_sp = 0;
        const f32 s0 = func_00516C70(MTX, Z8, Z8, Z8, 1, P, P, P, P, P, P, P, P), s1 = __wrap_func_00516C70(MTX);
        const int n = s0 != s0 && s1 != s1;   /* Inf - Inf inside: both NaN */
        /* ties: axis planes {+-1, 0} through a sphere that touches them exactly, so one ulp in the centre shows */
        const int tie = rnd() % 4 == 0 && !wild, ax = rnd() & 1, tz = rnd() % 4 == 0;
        if (tie) {
            M32(0x00873CD0u) = 0; MF(0x0089C794u) = -1e6f; MF(0x0089C790u) = 1e6f;
            for (int k = 0; k < 8; k++) { MF(0x0089C0A0u + 8 * k) = k & 1 ? -1.0f : 1.0f; MF(0x0089C0A4u + 8 * k) = 0.0f; }
            h_sp = 0; func_00518230(CEN + 0x40, MTX, CEN, Z8, Z8, 1, P, P, P, P, P, P, P, P);
            r = fabsf(MF(CEN + 0x40 + 4 * ax));
            if (tz) { MF(0x0089C794u) = 0.0f; r = fabsf(MF(CEN + 0x48)); }
        }
        chk("516C70", n ? 0 : bits(s0), n ? 0 : bits(s1), 0); hist[3][s0 == 1.0f]++;
        h_sp = 0;
        u32 v0 = func_005160C0(CEN, MTX, Z8, Z8, 1, 1, r, P, P, P, P, P, P, P), v1 = __wrap_func_005160C0(CEN, MTX, r);
        chk("5160C0", v0, v1, 0); hist[M32(0x00873CD0u) == 1][v0 & 63]++;
        if (tie) {   /* the same for the box: the centre at its own radius */
            for (int k = 0; k < 3; k++) MF(CEN + 4 * k) = 0.0f;
            const f32 e0 = fabsf(hx * MF(MTX + 4 * ax)), e1 = fabsf(hy * MF(MTX + 16 + 4 * ax)), e2 = fabsf(hz * MF(MTX + 32 + 4 * ax));
            MF(MTX + 48 + 4 * ax) = (rnd() & 1 ? 1.0f : -1.0f) * ((e0 + e1) + e2);
            if (rnd() & 1) MF(MTX + 48 + 4 * !ax) = 0.0f;
        }
        h_sp = 0;
        v0 = func_005157C0(CEN, MTX, Z8, Z8, 1, 1, hx, hy, hz, P, P, P, P, P); v1 = __wrap_func_005157C0(CEN, MTX, hx, hy, hz);
        chk("5157C0", v0, v1, 0); hist[M32(0x00873CD0u) == 1][v0 & 63]++;
    }
    for (long i = 0; i < N / 10; i++) {
        const u32 nn = 1 + rnd() % 40;
        matrix(MTX, 1 + (int)(rnd() % 2)); view();
        for (u32 k = 0; k < 0x100; k += 4) M32(GLO1 + k) ^= k == 0xD0 ? 0 : rnd();
        /* a random forest: every node after the first hangs below or beside an earlier one with a free link */
        for (u32 k = 0; k < nn; k++) {
            const u32 nd = NODES + k * 0x90;
            for (u32 b = 0; b < 0x90; b += 4) M32(nd + b) = rnd();
            M32(nd) = (rnd() & 0xFF9FFFCFu) | (rnd() % 6 == 0 ? 0x10 : 0) | (rnd() % 6 == 0 ? 0x20 : 0) | (rnd() % 2 ? 0x200000 : 0) | (rnd() % 5 == 0 ? 0x400000 : 0);
            M16(nd + 4) = rnd() % 3 ? (s16)(rnd() % 30) : -1; M16(nd + 8) = -1; M16(nd + 0xA) = -1;
            for (int b = 0; b < 3; b++) { MF(nd + 0x70 + 4 * b) = un() * 45; MF(nd + 0x84 + 4 * b) = fabsf(un()) * 12; }
            MF(nd + 0x7C) = rnd() % 5 ? fabsf(un()) * 20 : rnd() & 1 ? 0.0f : -0.0f;
            M32(FLG + 4 * k) = rnd() % 4 ? rnd() & ~0x411u : rnd();
            if (k) for (;;) { const u32 q = NODES + (rnd() % k) * 0x90 + (rnd() & 1 ? 8 : 0xA); if (M16(q) == -1) { M16(q) = (s16)k; break; } }
        }
        const u32 n = rnd() % nn, opts = rnd() % 12 ? rnd() & 0x3F : 0, b = rnd() & 1 ? 1 : rnd();
        const f32 sc = 0.5f + fabsf(un());
        u8 h[2][HSZ], g[2][0x1800];
        save(a0, g0); h_sp = 0;
        func_005165D0(FLG, NODES, n, MTX, opts, 0xDEADBEEFu, 1, 1, sc, P, P, P, P, P, P, P); save(h[0], g[0]);
        load(a0, g0); __wrap_func_005165D0(FLG, NODES, n, MTX, opts, sc); save(h[1], g[1]);
        chk("5165D0", 0, 0, memcmp(h[0], h[1], HSZ) || memcmp(g[0], g[1], 0x1400)); hist[2][memcmp(h[0], a0, HSZ) != 0]++;
        load(a0, g0); M32(0x00873C10u) = FLG; M32(0x00873C14u) = NODES; save(a0, g0); h_sp = 0;
        func_00516800(n, b, Z8, Z8, 1, 1, P, P, P, P, P, P, P, P); save(h[0], g[0]);
        load(a0, g0); __wrap_func_00516800(n, b); save(h[1], g[1]);
        chk("516800", 0, 0, memcmp(h[0], h[1], HSZ) || memcmp(g[0], g[1], 0x1400));
    }
    /* 0x5169E0, then 0x5325B0 on the same matrix (sometimes another one at the same address) */
    long obj[4] = {0, 0, 0, 0};
    for (long i = 0; i < N / 10; i++) {
        const u32 nn = 1 + rnd() % 12, ob = HEAP + 0x3400u, tr = HEAP + 0x3500u, ni = HEAP + 0x1000u;
        matrix(MTX, 1 + (int)(rnd() % 2)); view();
        for (u32 k = 0; k < nn; k++) {
            const u32 nd = NODES + k * 0x90;
            for (u32 b = 0; b < 0x90; b += 4) M32(nd + b) = rnd();
            M32(nd) = (rnd() & 0xFF9FFF07u) | (rnd() % 8 == 0 ? 0x10 : 0) | (rnd() % 8 == 0 ? 0x20 : 0) | (rnd() % 2 ? 0x200000 : 0) | (rnd() % 2 ? 8 : 0) |
                      (rnd() % 3 == 0 ? 0x40 : 0) | (rnd() % 2 ? 0x80 : 0);
            M16(nd + 4) = rnd() % 3 ? (s16)(rnd() % 30) : -1; M16(nd + 8) = k + 1 < nn && rnd() % 3 == 0 ? (s16)(k + 1) : -1; M16(nd + 0xA) = -1;
            matrix(nd + 0x30, 1);
            for (int b = 0; b < 3; b++) { MF(nd + 0x60 + 4 * b) = un() * 30; MF(nd + 0x70 + 4 * b) = un() * 45; MF(nd + 0x84 + 4 * b) = fabsf(un()) * 12; }
            MF(nd + 0x7C) = rnd() % 5 ? fabsf(un()) * 20 : 0.0f;
            M32(FLG + 4 * k) = rnd() % 4 ? rnd() & ~0x411u : rnd();
        }
        (void)ni;
        M32(tr) = rnd() % 2 ? rnd() | 0xB : rnd() & (rnd() % 2 ? ~0xA00u : ~0u);
        for (int k = 0; k < 3; k++) { MF(tr + 0xC + 4 * k) = un() * 20; M32(tr + 0x18 + 4 * k) = rnd(); }
        matrix(tr + 0x30, 1);
        for (int k = 0; k < 3; k++) MF(ob + 4 * k) = un() * 45;
        MF(ob + 0xC) = rnd() % 8 ? fabsf(un()) * 20 : rnd() & 1 ? 0.0f : -0.0f;
        M32(ob + 0x28) = rnd() % 20 ? nn : 0; M32(ob + 0x30) = tr;
        u32 opts = rnd() % 8 ? rnd() & 0x3F : 0; const int same = rnd() % 4 != 0;
        if (i % 4 == 0) {   /* a tie: node 0 moved to its centre, its sphere touches a side plane exactly (one ulp shows) */
            matrix(MTX, 2); M32(0x00873CD0u) = 0; MF(0x0089C794u) = -1e6f; MF(0x0089C790u) = 1e6f; opts = (opts & ~0x30u) | 1;
            for (int k = 0; k < 8; k++) { MF(0x0089C0A0u + 8 * k) = k & 1 ? -1.0f : 1.0f; MF(0x0089C0A4u + 8 * k) = 0.0f; }
            M32(NODES) = (M32(NODES) & ~0x600038u) | 0x40; M16(NODES + 4) = 1; M32(FLG) &= ~0x411u;
            for (int k = 0; k < 3; k++) MF(NODES + 0x70 + 4 * k) = 0.0f;
            const int ax = rnd() & 1;
            volatile f32 q = MF(MTX + 16 + 4 * ax) * MF(NODES + 0x64), q1 = MF(MTX + 4 * ax) * MF(NODES + 0x60), q2 = MF(MTX + 32 + 4 * ax) * MF(NODES + 0x68);
            q = q + q1; q = q + q2; q = MF(MTX + 48 + 4 * ax) - q;
            MF(NODES + 0x7C) = fabsf(q);
        }
        u8 h[2][HSZ], g[2][0x1800]; u32 v[2];
        save(a0, g0);
        for (tp = 0; tp < 2; tp++) {
            load(a0, g0); tn[tp] = 0; h_sp = 0; rs = 0x1234567 + i;
            v[tp] = tp ? __wrap_func_005169E0(ob, MTX) : func_005169E0(ob, MTX, Z8, Z8, 1, 1, P, P, P, P, P, P, P, P);
            M32(ob + 0x30) = NODES;
            if (!same) matrix(MTX, 1);
            if (tp) __wrap_func_005325B0(FLG, ob, MTX, opts); else { h_sp = 0; func_005325B0(FLG, ob, MTX, opts, Z8, 1, 1, P, P, P, P, P, P, P, P); }
            save(h[tp], g[tp]);
        }
        tp = 0; rs ^= (u64)i * 0x9E3779B97F4A7C15ull; if (!rs) rs = 1;
        obj[v[0] & 3]++;
        chk("5169E0 + 5325B0", v[0], v[1], tn[0] != tn[1] || memcmp(tlog[0], tlog[1], sizeof(u32) * (tn[0] < 512 ? tn[0] : 512)) || memcmp(h[0], h[1], HSZ) || memcmp(g[0], g[1], 0x1400));
    }
    if (!obj[0] || !obj[1] || !obj[2]) { printf("test_nncull: object results %ld %ld %ld %ld\n", obj[0], obj[1], obj[2], obj[3]); fails++; }
    draw_distance();
    small_objects();
    resident(N / 10);
    printf("test_nncull: %ld checks, %ld mismatches; results perspective / parallel: 0 %ld/%ld 2 %ld/%ld 4 %ld/%ld 8 %ld/%ld C %ld/%ld 10 %ld/%ld 20 %ld/%ld; scale 1.0 %ld of %ld; node word changed %ld of %ld\n",
           cases, fails, hist[0][0], hist[1][0], hist[0][2], hist[1][2], hist[0][4], hist[1][4], hist[0][8], hist[1][8], hist[0][12], hist[1][12],
           hist[0][16], hist[1][16], hist[0][32], hist[1][32], hist[3][1], hist[3][0] + hist[3][1], hist[2][1], hist[2][0] + hist[2][1]);
    return fails ? 1 : 0;
}
