/* Host part of tests/asm_c/test_rings.sh: a StaticGimRing, its seven models and rings of random kinds around the view volume; every ring's draw,
 * then the list's draw, by the originals and by the natives from the same memory. Compared: the calls (material, object, list with the matrices
 * at that time), the whole StaticGimRing (matrices, palettes, counts), the matrix stack and the library's words, but for the base matrix pointer
 * 0x873C20 (it points into a stack frame that is gone). Models: mostly one node that adds nothing, as on the disc; others with nodes that move or
 * scale, take the base matrix, or have a child. Left out: node rotations (stubs stop the run). */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32; typedef int16_t s16;
#define WLO 0x00700000u
#define WSZ 0x00400000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile s16 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define P(a) ((void *)(uintptr_t)(a))
#define SR   0x00910000u   /* StaticGimRing */
#define SRSZ 0x00010000u
#define MOD  0x00940000u   /* models */
#define STK  0x00930000u   /* matrix stack storage */
#define RING 0x00950000u
#define FA f32, f32, f32, f32, f32, f32, f32, f32
#define IA u32, u32, u32, u32, u32, u32, u32, u32
#define Z6 0, 0, 0, 0, 0, 0, 0
#define ZF 0, 0, 0, 0, 0, 0, 0, 0
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4], dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
#define NOT(f) u32 f(IA) { printf("test_rings: " #f " called\n"); abort(); }
NOT(func_00518AB0) NOT(func_0051A470) NOT(func_005165D0) NOT(func_005189D0) NOT(func_00518650) NOT(func_005186D0) NOT(func_00518750)
NOT(func_00518450) NOT(func_00518310) NOT(mips_resolve_w)
u32 Matrix4_Multiply(IA, FA); u32 func_005184C0(u32 d, u32 a, u32 b) { return Matrix4_Multiply(d, a, b, 0, 0, 0, 0, 0, ZF); }
void __real_func_0029E220(u32, u32, u32) {} void __real_func_00108680(u32, u32, u32) {}
u32 func_0041D8B0(IA, FA), func_0041C2F0(IA, FA), __wrap_func_0041D8B0(u32), __wrap_func_0041C2F0(u32), __wrap_func_005339B0(u32, u32, u32, u32, u32, u32, u32);
extern "C" f32 __wrap_func_00516C70(u32); extern u32 dc_nncull_small, dc_nncull_flat; static long flats, nears, sideless;
int dc_hid_ring(u32 r) { return M32(r + 0x1FC); }   /* behind the course (dc_hidden.c): the original is not asked to draw it */
static u32 lg[2][1 << 14], ln[2], who;
static void rec(u32 v) { if (ln[who] < 1 << 14) lg[who][ln[who]] = v; ln[who]++; }
u32 func_000D9530(u32 a) { rec(0xD9530); rec(a); return 0; }
u32 func_005339B0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 n, u32 g) { return __wrap_func_005339B0(a, b, c, d, e, n, g); }
u32 __real_func_005339B0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 n, u32 g) {
    rec(0x5339B0); rec(a); rec(c); rec(d); rec(e); rec(n); rec(g);
    if (who && dc_nncull_flat) {                       /* the small ones are behind the others: each on its side, then back in order */
        const u32 v = 0x0089C6F4u;
        for (u32 i = 0; i < n; i++) {
            const u32 m = M32(b + 4 * i); f32 p[3]; const f32 k = __wrap_func_00516C70(m);
            for (int j = 0; j < 3; j++) { p[j] = MF(a) * MF(m + 4 * j) + MF(a + 4) * MF(m + 16 + 4 * j) + MF(a + 8) * MF(m + 32 + 4 * j) + MF(m + 48 + 4 * j); }
            const f32 px = MF(a + 0xC) * k * MF(v) * 240.0f / sqrtf(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]); const int flat = i >= n - dc_nncull_flat;
            if (flat ? px > 10.3f : px < 9.7f) { sideless++; rec(0xBAD); }
            flats += flat; nears += !flat;
        }
        for (u32 i = 1; i < n; i++) for (u32 j = i; j && M32(b + 4 * j) < M32(b + 4 * j - 4); j--) { const u32 x = M32(b + 4 * j); M32(b + 4 * j) = M32(b + 4 * j - 4); M32(b + 4 * j - 4) = x; }
    }
    for (u32 i = 0; i < n; i++) { const u32 m = M32(b + 4 * i); rec(m); u32 h = 0; for (int k = 0; k < 16; k++) h = h * 31 + M32(m + 4 * k); rec(h); }
    return 1;
}
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 un(void) { return (f32)(rnd() % 2000001) / 1000000.0f - 1.0f; }
static void turn(u32 a, f32 size, f32 far_) {
    f32 q[4], n = 0; for (int k = 0; k < 4; k++) { q[k] = un(); n += q[k] * q[k]; }
    n = sqrtf(n + 1e-9f); for (int k = 0; k < 4; k++) q[k] /= n;
    const f32 x = q[0], y = q[1], z = q[2], w = q[3];
    const f32 r[9] = {1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y)};
    for (int i = 0; i < 3; i++) { for (int j = 0; j < 3; j++) MF(a + 16 * i + 4 * j) = r[3 * i + j] * size; MF(a + 16 * i + 12) = rnd() % 16 ? 0.0f : un(); MF(a + 48 + 4 * i) = un() * far_; }
    MF(a + 60) = 1;
}
static const u32 PTR[7] = {0x220, 0xA424, 0xB874, 0xCCC4, 0xE114, 0xEB44, 0xF574}, BLK[7] = {0x420, 0xA470, 0xB8C0, 0xCD10, 0xE140, 0xEB70, 0xF5A0};
static const u32 CNT[7] = {0xA420, 0xB870, 0xCCC0, 0xE110, 0xEB40, 0xF570, 0xFFA0}, CAP[7] = {128, 16, 16, 16, 8, 8, 8};
int main(int argc, char **argv) {
    const int cases = argc > 1 ? atoi(argv[1]) : 40000; long fails = 0, rings = 0, listed = 0, full = 0, odd = 0, kept = 0;
    if (mmap(P(WLO), WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { perror("mmap"); return 1; }
    M32(0x00873668u) = SR; for (int k = 0; k < 16; k++) MF(0x00816B60u + 4 * k) = k % 5 ? 0.0f : 1.0f;
    static u8 g0[0x100], g1[0x100], s0[0x400], s1[0x400], v0[0x60], v1[0x60], o0[SRSZ], o1[SRSZ], in[SRSZ];
    for (int c = 0; c < cases && fails < 10; c++) {
        for (u32 a = SR; a < SR + SRSZ; a += 4 * (1 + rnd() % 64)) M32(a) = rnd();
        turn(SR + 0x1E0, 1.0f, 10);
        for (int k = 0; k < 7; k++) {
            const u32 ob = MOD + 0x400 * k, nd = ob + 0x100; memset(P(ob), 0, 0x400);
            const u32 at = SR + BLK[k];
            for (u32 i = 0; i < CAP[k]; i++) M32(SR + PTR[k] + 4 * i) = at + 0x100 * i;
            M16(SR + CNT[k]) = 0; M16(SR + CNT[k] + 2) = rnd() % 3 ? CAP[k] : rnd() % (CAP[k] + 1);
            M32(SR + 0x50 + 32 * k) = ob; for (int j = 0; j < 3; j++) MF(ob + 4 * j) = rnd() & 1 ? 0 : un(); MF(ob + 0xC) = 0.2f + fabsf(un()); M32(ob + 0x30) = nd;
            const int kind = rnd() % 4;   /* 0: something else than one node that adds nothing */
            for (int j = 0; j < 2; j++) {
                const u32 d = nd + 0x90 * j; M32(d) = 0x2000CF; M16(d + 4) = j; M16(d + 6) = -1; M16(d + 8) = -1; M16(d + 0xA) = -1;
                for (int q = 3; q < 12; q++) if (q < 6 || q > 8) MF(d + 4 * q) = un() * 2; for (int q = 0; q < 16; q++) MF(d + 0x30 + 4 * q) = un();
            }
            if (!kind) { odd++; switch (rnd() % 6) { case 0: M32(nd) &= ~1u; break; case 1: M32(nd) &= ~4u; break; case 2: M32(nd) &= ~8u; break; case 3: M32(nd) &= ~1u; M32(nd) |= 0x2000; break;
                case 4: M16(nd + 8) = 1; M32(nd + 0x90) &= ~1u; break; default: M32(nd) |= 0x1000; } }
        }
        turn(0x0087C1E0u, 1.0f, 40);
        M32(0x0087C190u) = 4; M32(0x0087C194u) = rnd() % 20 ? rnd() % 3 : 4; M32(0x0087C19Cu) = rnd() % 20 || M32(0x0087C194u) == 4 ? STK + 0x100 + 0x40 * (rnd() % 4) : 0x0087C1A0u;   /* a full stack goes down with every pop */
        for (int k = 0; k < 256; k++) M32(STK + 4 * k) = rnd();
        M32(0x00873CD0u) = rnd() % 8 ? 0 : 1; M32(0x0087099Cu) = rnd() % 8 ? 4 : 6; MF(0x0089C6F4u) = 1.3f + fabsf(un());
        MF(0x0089C794u) = 1.0f; MF(0x0089C790u) = 3000.0f;
        for (int k = 0; k < 8; k++) { const f32 ang = (k < 4 ? 0.5f : 0.9f) + un() * 0.05f, sg = k & 1 ? -1.0f : 1.0f; const u32 p = 0x0089C0A0u + 8 * k;
            if (M32(0x00873CD0u) == 1) { MF(p) = sg * (k < 4 ? 125.0f : 245.0f); MF(p + 4) = un(); } else { MF(p) = sg * cosf(ang); MF(p + 4) = sinf(ang); } }
        for (int k = 0; k < 7; k++) MF(0x007F8264u + 12 * k) = rnd() % 6 ? 0.3f + fabsf(un()) * 2 : 0.0f;
        for (int k = 0; k < 7; k++) M32(0x007F82C0u + 4 * k) = 0x0041CE0Cu + 0x54 * k;   /* 0x41CD90's jump table */
        const int n = rnd() % 8 ? rnd() % 40 : 60 + rnd() % 200; const int one = rnd() & 1; const f32 far_ = rnd() & 1 ? 150 : 400;
        for (int i = 0; i < n; i++) { const u32 r = RING + 0x200 * i; M32(r + 4) = rnd() % 10 ? rnd() & ~8u : rnd(); M32(r + 0x1A0) = rnd() % 3 ? 0 : rnd() % 9; M32(r + 0x1FC) = !(rnd() % 8); MF(r + 0x1A4) = one ? 1.0f : 0.5f + fabsf(un());
            for (int k = 0; k < 16; k++) MF(r + 0xC0 + 4 * k) = un() * far_; }
        rings += n; memcpy(in, P(SR), SRSZ); memcpy(s0, P(STK), 0x400); memcpy(v0, P(0x0087C190u), 0x60); static u8 vi[0x90], si[0x400]; memcpy(vi, P(0x0087C190u), 0x90); memcpy(si, P(STK), 0x400); ln[0] = ln[1] = 0;
        static u8 gi[0x100]; memcpy(gi, P(0x00873C00u), 0x100); const u32 small0 = dc_nncull_small; u32 small1;
        who = 0; for (int i = 0; i < n; i++) if (!M32(RING + 0x200 * i + 0x1FC)) { h_sp = 0; func_0041D8B0(RING + 0x200 * i, Z6, ZF); } for (int k = 0; k < 7; k++) { listed += M16(SR + CNT[k]); full += M16(SR + CNT[k]) == M16(SR + CNT[k] + 2); }
        h_sp = 0; func_0041C2F0(SR, Z6, ZF); small1 = dc_nncull_small - small0;
        M32(0x00873C20u) = 0; memcpy(o0, P(SR), SRSZ); memcpy(g0, P(0x00873C00u), 0x100); static u8 v2[0x90], v3[0x90]; memcpy(v2, P(0x0087C190u), 0x90); memcpy(s0, P(STK), 0x400);
        memcpy(P(SR), in, SRSZ); memcpy(P(STK), si, 0x400); memcpy(P(0x0087C190u), vi, 0x90); memcpy(P(0x00873C00u), gi, 0x100); dc_nncull_small = small0;
        who = 1; h_sp = 0; for (int i = 0; i < n; i++) __wrap_func_0041D8B0(RING + 0x200 * i); __wrap_func_0041C2F0(SR);
        M32(0x00873C20u) = 0; memcpy(o1, P(SR), SRSZ); memcpy(g1, P(0x00873C00u), 0x100); memcpy(v3, P(0x0087C190u), 0x90); memcpy(s1, P(STK), 0x400);
        const int bad = (ln[0] != ln[1] || memcmp(lg[0], lg[1], 4 * (ln[0] < 1 << 14 ? ln[0] : 1 << 14))) | memcmp(o0, o1, SRSZ) != 0 ? 1 : 0;
        const int bg = memcmp(g0, g1, 0x100) != 0, bv = memcmp(v2, v3, 0x90) != 0, bs = memcmp(s0, s1, 0x400) != 0, bc = dc_nncull_small - small0 != small1;
        kept += small1;
        if (bad || bg || bv || bs || bc) { fails++; u32 at = 0; while (at < SRSZ && o0[at] == o1[at]) at++; printf("test_rings: case %d: log %u / %u%s, object +0x%x, words %d, view %d, stack %d, count %d\n", c, ln[0], ln[1], memcmp(lg[0], lg[1], 4 * (ln[0] < ln[1] ? ln[0] : ln[1])) ? " differ" : "", at, bg, bv, bs, bc); }
    }
    printf("test_rings: %s, %d cases, %ld rings, %ld listed, %ld too small, %ld full lists, %ld models of another build; %ld flat, %ld beside them not, %ld on the wrong side\n", fails ? "FAIL" : "OK", cases, rings, listed, kept, full, odd, flats, nears, sideless);
    if (!fails && cases >= 20000 && (kept < 1000 || full < 1000 || listed - kept < 1000 || flats < 1000 || nears < 100)) { printf("test_rings: a class was not met\n"); return 1; }
    return fails != 0;
}
