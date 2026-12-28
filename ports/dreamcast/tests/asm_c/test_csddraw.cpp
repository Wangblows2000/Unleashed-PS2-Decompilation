/* Host part of tests/asm_c/test_csddraw.sh: whole CSD draw walks (0028C0A0 .. the packet bytes, DMA tags, texlist and drawing
 * globals), original against native, several walks in a row on one state so that what is kept between draws is tested too:
 * casts with one or several quads, with and without textures, options, texture changes, another draw object, the first and last
 * batch, the depth from the camera, the texture callback. Compared: all memory but the original's scratch 0x89CC80..CD1F. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define MF(a) (*(volatile f32 *)(uintptr_t)(a))
#define FA u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19
#define Z12 0, 0, 0, 0, 0, 0, 0, 0
static u32 tr[1 << 16], ntr, trA[1 << 16], ntrA;
/* the memory the walk uses, plus the packet window at +0x30000000 (gp_open's alias) */
static const u32 win[][2] = { { 0x00768C00u, 0x100 }, { 0x00790000u, 0x15000 }, { 0x00871300u, 0x100 }, { 0x00872800u, 0x100 }, { 0x00873100u, 0x100 }, { 0x00873C00u, 0x400 },
                              { 0x00881300u, 0x100 }, { 0x0089C700u, 0x700 }, { 0x008A4300u, 0x100 }, { 0x307B0000u, 0x18000 } };
#define T(x) (tr[ntr++ & 0xFFFF] = (x))
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 16] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) h_sp = (n + 15) & ~15u; return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *f, u32 a) { printf("bad jump %s %x\n", f, a); abort(); }
void mips_trap_insn(const char *, const char *) { abort(); }
void dc_mips_cache_line(u32) {}
typedef struct { volatile u32 key; void *volatile fn; } dc_ic_t;
dc_ic_t dc_rmemo[1024];
void *mips_resolve(u32 a) { return (void *)(uintptr_t)a; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return (void *)(uintptr_t)a; }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
u32 func_0028C0A0(FA); u32 __wrap_func_0028C0A0(u32, u32, u32, u32);
extern u8 gf_csd_open[1024];   /* the kept lists of shown nodes (dc_gamefast.c): forgotten when the nodes change, used in the second native walk */
u32 func_00525760(FA); u32 __wrap_func_00525760(u32, u32);
u32 func_0027FF00(FA); u32 func_0027FEE0(FA); u32 func_004F6E30(FA); u32 func_004F6F00(FA); u32 func_002802C0(FA); u32 func_000D1C90(FA);
u32 func_0027FF20(FA); u32 func_0027FF30(FA); u32 func_0027FF40(FA);
u32 func_000D2130(u32 a, u32 i) { T(0xD2130); T(a); T(i); M32(0x00873D88u) = a + 0x40; M32(0x00873D8Cu) = i & 7; M32(0x00873D90u) = 1; return 1; }
u32 func_00286620(u32 a, u32 b) { T(0x286620); T(a); T(b); M32(a + 4) = M32(b + 4); return 0; }
u32 func_0028CC90(u32 a) { T(0xCC90); T(a); return 1; } u32 func_0028CCD0(u32 a) { T(0xCCD0); T(a); return 2; }
u32 func_0028CC20(u32 a) { if (!M32(a)) func_0028CC90(a); M32(a)++; return a; }   /* as the original's; the native walk has them in place */
u32 func_0028CC60(u32 a) { if (!--M32(a)) func_0028CCD0(a); return a; }
u32 func_00537AE0(u32 a, u32 b, u32 c) { T(0x37AE0); T(b); T(c); return 3; }
u32 func_00539F80(u32, u32, u32) { abort(); }
u32 func_0028C770(u32) { abort(); }
u32 func_005380D0(u32 a) { T(0x380D0); T(a); return 4; }
u32 other_quad(FA) { T(0x7777); T(a1); T(a2); return 5; }
u32 callback(FA) { T(0xCA11); T(a1); return M32(a0) & 0x50 ? 2 : 1; }
}
static u64 rs;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
#define LO 0x00760000u
#define SZ 0x00160000u
#define SCN 0x00790000u
#define CASTS 0x00791000u
#define LISTS 0x00792000u
#define OBJ 0x00793000u
#define TEXO(i) (0x00794000u + 0x400u * (i))
#define CTXA 0x00796000u
#define NODES 0x00797000u
#define PTS 0x0079A000u
#define TIDX 0x0079F000u
#define TAGS 0x007A0000u
#define PKT 0x007B0000u
#define MEM 0x30000
static u8 s0[MEM], s1[MEM], s2[MEM];
static void copy(u8 *p, int in) { for (auto &w : win) { if (in) memcpy((void *)(uintptr_t)w[0], p, w[1]); else memcpy(p, (void *)(uintptr_t)w[0], w[1]); p += w[1]; } }
static u32 addr(u32 k) { for (auto &w : win) { if (k < w[1]) return w[0] + k; k -= w[1]; } return 0; }
static void state(u32 seed) {   /* once per seed */
    memset((void *)(uintptr_t)LO, 0, SZ);
    M32(0x00873160u) = 1; M32(0x00873D88u) = TEXO(0) + 0x40;
    M32(0x00873144u) = OBJ; M32(OBJ) = OBJ + 0x100;
    const u32 vt[] = { 0x14, (u32)(uintptr_t)func_0027FEE0, 0x18, (u32)(uintptr_t)func_004F6E30, 0x1C, (u32)(uintptr_t)func_0027FF00, 0x20, (u32)(uintptr_t)func_004F6F00,
                       0x24, (u32)(uintptr_t)func_0027FF20, 0x28, (u32)(uintptr_t)func_0027FF30, 0x2C, (u32)(uintptr_t)func_0027FF40 };
    for (u32 i = 0; i < sizeof vt / 4; i += 2) M32(OBJ + 0x100 + vt[i]) = vt[i + 1];
    if (rnd() % 16 == 0) M32(OBJ + 0x100 + 0x1C) = (u32)(uintptr_t)other_quad;
    for (u32 i = 0; i < 4; i++) {   /* texture lists: pointer cell -> texture object */
        M32(LISTS + 0x20 * i + 4) = LISTS + 0x100 + 0x10 * i; M32(LISTS + 0x100 + 0x10 * i) = TEXO(i & 2);
        M32(TEXO(i)) = OBJ + 0x200;
        M32(TEXO(i) + 0x44) = TEXO(i) + 0x80;
        for (u32 k = 0; k < 8 * 0x50; k += 4) M32(TEXO(i) + 0x80 + k) = rnd();
    }
    if (rnd() % 8 == 0) M32(LISTS + 0x64) = 0;
    M32(OBJ + 0x200 + 0x18) = (u32)(uintptr_t)func_000D2130; M32(OBJ + 0x200 + 0x1C) = (u32)(uintptr_t)func_000D1C90; M32(OBJ + 0x200 + 0x20) = (u32)(uintptr_t)func_002802C0;
    M32(0x00873F48u) = CTXA; const u32 ch = rnd() % 3; *(volatile uint16_t *)(uintptr_t)(CTXA + 4) = ch;
    const u32 c = CTXA + 64 * ch; M32(CTXA) = rnd() & 0x80; M32(c + 0x24) = TAGS; M32(c + 0x2C) = PKT;
    for (u32 k = 0; k < 16; k += 4) MF(0x0089C7B0u + k) = k & 4 ? 16.0f * (1 + rnd() % 3) : 27648.0f + rnd() % 4096;
    M32(0x008A4330u) = 0; for (u32 k = 0; k < 32; k += 4) MF(0x008A4330u + k) = (f32)(int)(rnd() % 65536) + 0.25f;
    M32(0x008728A8u) = rnd(); M32(0x008728ACu) = rnd() & 0xFF; M32(0x008728B0u) = rnd();
    for (u32 k = 0; k < 0x30; k += 4) M32(0x00768C80u + k) = rnd();
    M32(0x00768C84u) = rnd() % 4;
    const u32 o = 0x00881350u; for (u32 k = 0xC; k < 0x4C; k += 4) M32(o + k) = rnd() & 3;
    M32(o + 0x10) = rnd() & 1 ? LISTS + 0x100 : 0; M32(o + 8) = 1; M32(o + 4) = 0; M32(o + 0x30) = M32(o + 0x2C) = 1;
}
static void change(void) {      /* before every walk */
    if (rnd() % 3 == 0) MF(0x008713FCu) = rnd() % 4 ? -1.0f - rnd() % 5 : rnd() % 3 ? (rnd() % 100) / 100.0f : -0.0f;
    if (rnd() % 4 == 0) MF(0x008A4330u + 4 * (rnd() % 8)) = (f32)(int)(rnd() % 100000);
    if (rnd() % 4 == 0) M32(0x00873CD0u) = rnd() & 1;
    M32(0x00873D48u) = rnd() % 12 ? 0 : (u32)(uintptr_t)callback;
    const u32 nl = 1 + rnd() % 3;
    M32(SCN + 0x24) = nl; M32(SCN + 0x28) = SCN + 0x100; M32(SCN + 0x80 + 4) = SCN + 0x200;
    static u32 tx, op[3], fl;
    for (u32 i = 0; i < nl; i++) {
        const u32 nc = rnd() % 9; M32(SCN + 0x100 + 16 * i) = nc; M32(SCN + 0x104 + 16 * i) = SCN + 0x400 + 0x40 * i; M32(SCN + 0x204 + 16 * i) = NODES + 0x1000 * i;
        for (u32 j = 0; j < nc; j++) {
            const u32 k = 9 * i + j, cs = CASTS + 0x40 * k, nd = NODES + 0x1000 * i + 0x144 * j, kind = rnd() % 8 ? 1 + (rnd() % 3 == 0) : rnd() & 3;
            M32(SCN + 0x400 + 0x40 * i + 4 * j) = cs;
            M32(cs + 4) = kind; M32(cs + 8) = rnd() % 8 != 0;
            if (rnd() % 4 == 0) fl = rnd() % 4 | (rnd() & 0xFFF00);
            M32(cs + 0x38) = fl;
            M32(nd + 0x20) = rnd() % 8 == 0; M32(nd + 0x140) = rnd() % 8 != 0;
            if (rnd() % 8 == 0) op[rnd() % 3] = rnd() % 5 ? rnd() & ~1u : rnd();
            for (u32 b = 0; b < 3; b++) M32(nd + 0x58 + 4 * b) = op[b];
            const u32 nq = rnd() % 5; M32(nd + 0x88) = nq;
            M32(nd + 0x94) = rnd() % 10 ? TIDX + 0x20 * k : 0;
            const u32 pt = PTS + 0x180 * k; M32(nd + 0x90) = pt;
            for (u32 q = 0; q < 5; q++) {
                if (rnd() % 4 == 0) tx = rnd() % 5;
                M32(TIDX + 0x20 * k + 4 * q) = kind == 2 && rnd() % 12 == 0 ? ~0u : tx;
            }
            u32 col = rnd();
            for (u32 v = 0; v < 0x180; v += 20) {
                if (rnd() % 4 == 0) col = rnd() % 4 ? rnd() : 0;
                MF(pt + v) = (f32)(int)(rnd() % 640); MF(pt + v + 4) = (rnd() % 4480) / 10.0f; M32(pt + v + 8) = col; MF(pt + v + 12) = (rnd() % 256) / 256.0f; MF(pt + v + 16) = (rnd() % 256) / 256.0f;
            }
        }
    }
}
int main(void) {
    if (mmap((void *)(uintptr_t)LO, SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)LO) { printf("map\n"); return 2; }
    if (mmap((void *)(uintptr_t)(LO + 0x30000000u), SZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) == MAP_FAILED) { printf("map 2\n"); return 2; }
    long bad = 0, walks = 0, bytes = 0, tags = 0;
    u32 all = 0; for (auto &w : win) all += w[1]; if (all > MEM) abort();
    for (u32 seed = 1; seed <= 4000 && bad < 6; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull; rnd();
        state(seed); memset((void *)(uintptr_t)(PKT + 0x30000000u), 0, 0x18000);
        for (int w = 0; w < 6; w++) {
            change();
            const u32 l = LISTS + 0x20 * (rnd() & 3);
            const int only = w == 5; const u32 md = 1 + (rnd() & 1), pg = rnd() % 3;   /* the batch's begin alone, as its other callers */
            if (only) { M32(0x00873D94u) = rnd() & 1; M32(0x00873D90u) = rnd() & 1; M32(0x00873DA8u) = rnd() & 5; }
            /* the 4th word of an ST quadword: left as it was by the original, 0 in the native */
            const u32 cu = M32(CTXA + 64 * *(volatile uint16_t *)(uintptr_t)(CTXA + 4) + 0x2C); memset((void *)(uintptr_t)(cu + 0x30000000u), 0, PKT + 0x18000 - cu);
            copy(s0, 0);
            ntr = 0; h_sp = 0; if (only) func_00525760(md, pg, 0, 0, 0, 0, 0, 0, Z12); else func_0028C0A0(SCN, l, 0xC0C0u, SCN + 0x80, 0, 0, 0, 0, Z12);
            const u32 pk = M32(M32(0x00873F48u) + 64 * *(volatile uint16_t *)(uintptr_t)(CTXA + 4) + 0x2C); if (pk > PKT + 0x18000) { printf("packet buffer small\n"); return 2; }
            memcpy(trA, tr, sizeof tr[0] * (ntr & 0xFFFF)); ntrA = ntr; copy(s1, 0); copy(s0, 1);
            memset(gf_csd_open, 0, sizeof gf_csd_open);
            for (int again = 0; again < 2; again++) {
            copy(s0, 1); ntr = 0; h_sp = 0; if (only) __wrap_func_00525760(md, pg); else __wrap_func_0028C0A0(SCN, l, 0xC0C0u, SCN + 0x80);
            copy(s2, 0); walks += !again;
            u32 k = 0; const int tb = ntr != ntrA || memcmp(tr, trA, 4 * (ntr & 0xFFFF));
            if (memcmp(s1, s2, all)) for (; k < all; k += 4) { const u32 a = addr(k); if (memcmp(s1 + k, s2 + k, 4) && !(a >= 0x0089CC80u && a < 0x0089CD20u)) break; } else k = all;   /* the original's scratch */
            if (tb || k < all) {
                printf("test_csddraw: seed %u walk %d.%d: trace %u/%u%s, differs at %08x (%08x native %08x)\n", seed, w, again, ntrA, ntr, tb ? " differs" : "", addr(k), k < all ? *(u32 *)(s1 + k) : 0, k < all ? *(u32 *)(s2 + k) : 0);
                bad++; break;
            }
            }
        }
        const u32 c = CTXA + 64 * *(volatile uint16_t *)(uintptr_t)(CTXA + 4);
        bytes += M32(c + 0x2C) - PKT; tags += M32(c + 0x3C);
    }
    printf("test_csddraw: %ld walks, %ld packet bytes in %ld DMA tags, %ld different: %s\n", walks, bytes, tags, bad, bad ? "FAIL" : "PASS");
    return bad != 0 || bytes < 1000000;
}
