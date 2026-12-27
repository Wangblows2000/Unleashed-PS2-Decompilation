/* Host part of tests/asm_c/test_motion.sh: src/platform/dc_motion.c against the translated originals (bin2asm + mips2c of SLUS_218.46).
 * Random objects (1-8 nodes: flags, angles, position, scale) and motions (0-24 tracks of every kind and interpolation, whole range or a part,
 * 1-9 keys, equal key times among them), frames in, at the ends of and outside the ranges; the single functions with random numbers.
 * Compared: the whole memory of the test, the hook's calls. Left out: interpolation 0x40 of the hook's tracks (the original hands on a frame it
 * has not set). */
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
#define GLO 0x00872000u
#define GSZ 0x2000u
#define HEAP 0x00900000u
#define HSZ 0x6000u
#define OUT (HEAP + 0x000u)
#define OBJ (HEAP + 0x300u)
#define MOT (HEAP + 0x380u)
#define NODES (HEAP + 0x400u)
#define TRK (HEAP + 0xA00u)
#define KEYS (HEAP + 0x1000u)   /* 0x100 a track */
#define SIG u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define FZ 0, 0, 0, 0, 0
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i; u32 dc_ee_sa;
f32 dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4]; u32 dc_vu0_vi[32];
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
static u32 lg[2][64][8], nlg[2], pass_;
static u32 hook(u32 e) { const u32 k = nlg[pass_]++; if (k < 64) for (int i = 0; i < 8; i++) lg[pass_][k][i] = M32(e + 4 * i); return 0; }
void *mips_resolve(u32 a) { if (a != 0x1234) abort(); return (void *)hook; }
void *mips_resolve_w(u32 a, u32, u32, u32) { return mips_resolve(a); }
void *dc_ic_miss(void *, u32 a) { return mips_resolve(a); }
void *dc_ic_miss_w(void *, u32 a, u32, u32, u32) { return mips_resolve(a); }
u32 func_0051D590(SIG); u32 func_0051D470(SIG); u32 func_00518EE0(SIG); u32 func_00517A20(SIG); u32 func_00517B50(SIG); u32 func_00517C80(SIG);
u32 __wrap_func_0051D590(u32, u32, u32, f32); u32 __wrap_func_0051D470(u32, u32, u32, u32, f32); u32 __wrap_func_00518EE0(u32, u32, f32, f32, f32);
u32 __wrap_func_00517A20(u32, int, int, int); u32 __wrap_func_00517B50(u32, int, int, int); u32 __wrap_func_00517C80(u32, int, int, int);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static f32 fbits(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static f32 num(void) { return (f32)(int)(rnd() % 20001 - 10000) / 100.0f; }
static u32 angle(void) { return rnd() % 4 == 0 ? 0 : rnd() % 3 ? rnd() % 0x20000 - 0x10000 : rnd() * 3u; }
struct St { u8 h[HSZ], g[GSZ]; };
static St s0, s1, sr;
static void save(St &s) { memcpy(s.h, (void *)(uintptr_t)HEAP, HSZ); memcpy(s.g, (void *)(uintptr_t)GLO, GSZ); }
static void load(const St &s) { memcpy((void *)(uintptr_t)HEAP, s.h, HSZ); memcpy((void *)(uintptr_t)GLO, s.g, GSZ); }
static const u32 MODE[] = { 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0 };
static long kind[16], played;
static void build(void) {
    const u32 nn = 1 + rnd() % 8, nt = rnd() % 25;
    M32(OBJ + 0x28) = nn; M32(OBJ + 0x30) = NODES;
    for (u32 k = 0; k < nn; k++) {
        const u32 nd = NODES + 0x90 * k;
        M32(nd) = (rnd() % 4 ? 0 : 2) | (rnd() % 4 ? 0 : 0x4000u << (rnd() % 3)) | (const u32[]){ 0, 0x100, 0x400, 0x200 }[rnd() % 4];
        for (u32 c = 0xC; c < 0x30; c += 4) if (c >= 0x18 && c < 0x24) M32(nd + c) = angle(); else MF(nd + c) = num();
    }
    M32(MOT) = (rnd() % 16 ? 1 : 0) | MODE[rnd() % 4]; MF(MOT + 4) = (f32)(rnd() % 4); MF(MOT + 8) = MF(MOT + 4) + (f32)(rnd() % 60);
    M32(MOT + 0xC) = nt; M32(MOT + 0x10) = TRK;
    u32 id = 0;
    for (u32 k = 0; k < nt; k++) {
        const u32 t = TRK + 0x28 * k, key = KEYS + 0x100 * k;
        if (rnd() % 3 == 0) id += 1 + rnd() % 2;
        static const u32 TY[] = { 0x100, 0x200, 0x400, 0x700, 0x700, 0x800, 0x1000, 0x2000, 0x3800, 0x3800, 0x4000, 0x8000, 0x10000, 0x20000, 0x38000, 0x40000, 0x80000, 0 };
        static const u32 IP[] = { 1, 2, 2, 2, 2, 4, 4, 0x10, 0x20, 0x200, 0x400, 0x800 };
        const u32 ty = TY[rnd() % 18], ip = IP[rnd() % 12], sh = rnd() % 2 && (ty & 0x7800) ? 0x10 : 8, n = 1 + rnd() % 9;
        M32(t) = ty | sh | (rnd() & 3); M32(t + 4) = ip | MODE[rnd() % 6]; M32(t + 8) = id;
        MF(t + 0xC) = rnd() % 4 ? 0.0f : (f32)(rnd() % 30); MF(t + 0x10) = rnd() % 4 ? 100.0f : (f32)(rnd() % 60);
        const int a = rnd() % 10; const int st = rnd() % 8;
        MF(t + 0x14) = (f32)a; MF(t + 0x18) = (f32)(a + (rnd() % 16 ? 1 + n * st : 0)); M32(t + 0x1C) = n; M32(t + 0x20) = 0; M32(t + 0x24) = key;
        const int three = ty == 0x700 || ty == 0x3800 || ty == 0x38000;
        if (ty == 0x4000 || ip > 4) for (u32 c = 0; c < 0x100; c += 4) { if (sh == 0x10) M32(key + c) = rnd(); else MF(key + c) = num(); }
        else for (u32 i = 0; i < n; i++) {
            const int at = a + (int)i * st;
            if (sh == 0x10) { const u32 q = key + (three ? 8 : 4) * i; M16(q) = (s16)at; for (int c = 0; c < (three ? 3 : 1); c++) M16(q + 2 + 2 * c) = (s16)rnd(); }
            else { const u32 q = key + (three ? 16 : 8) * i; MF(q) = (f32)at; for (int c = 0; c < (three ? 3 : 1); c++) if (ty & 0x7800) M32(q + 4 + 4 * c) = angle() % 0x400000; else MF(q + 4 + 4 * c) = num(); }
        }
    }
    M32(0x00873E98u) = rnd() % 4 ? 0x1234 : 0; MF(0x008728D8u) = 1.0f; M32(0x00873C50u) = rnd();
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)WLO) { printf("test_motion: cannot map the PS2 window\n"); return 2; }
    FILE *fs = fopen(getenv("SINE"), "rb");
    if (!fs || fread((void *)(uintptr_t)0x00768BB0u, 1, 64, fs) != 64 || fread((void *)(uintptr_t)0x00816C10u, 1, 4100, fs) != 4100) { printf("test_motion: no sine table\n"); return 2; }
    const long N = getenv("CASES") ? atol(getenv("CASES")) : 200000;
    long bad = 0;
    for (long it = 1; it <= N; it++) {
        rs = (u64)it * 0x9E3779B97F4A7C15ull + 5;
        for (int k = 0; k < 5; k++) rnd();
        const u32 which = it % 8 < 4 ? 0 : it % 8 - 3;
        for (u32 c = 0; c < 0x300; c += 4) M32(OUT + c) = 0xAAAA0000u + c;
        build();
        const f32 t = rnd() % 3 ? (f32)(rnd() % 6400) / 100.0f : (f32)(int)(rnd() % 80 - 8);
        const u32 a = angle(), b = angle(), c = angle(), mode = MODE[rnd() % 6] | (rnd() % 8 ? 0 : 0x40), n = rnd() % M32(OBJ + 0x28);
        const f32 x = (f32)(rnd() % 10), y = x + (f32)(rnd() % 30);
        save(s0);
        u32 r[2];
        for (int p = 0; p < 2; p++) {
            load(s0); h_sp = 0; pass_ = p; nlg[p] = 0; r[p] = 0;
            switch (which) {
            case 0: if (p) __wrap_func_0051D590(OUT, OBJ, MOT, t); else func_0051D590(OUT, OBJ, MOT, FZ, t, 0, 0, 0, 0, 0, 0, 0); break;
            case 1: if (p) __wrap_func_0051D470(OUT, OBJ, n, MOT, t); else func_0051D470(OUT, OBJ, n, MOT, 0, 0, 0, 0, t, 0, 0, 0, 0, 0, 0, 0); break;
            case 2: r[p] = p ? __wrap_func_00518EE0(OUT, mode, x, y, t) : func_00518EE0(OUT, mode, 0, 0, 0, 0, 0, 0, x, y, t, 0, 0, 0, 0, 0); break;
            default: if (p) (which == 3 ? __wrap_func_00517A20 : it & 8 ? __wrap_func_00517B50 : __wrap_func_00517C80)(OUT, a, b, c);
                     else (which == 3 ? func_00517A20 : it & 8 ? func_00517B50 : func_00517C80)(OUT, a, b, c, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            save(p ? s1 : sr);
        }
        kind[which]++; played += nlg[0];
        int d = r[0] != r[1] || memcmp(&s1, &sr, sizeof s1) || nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * (nlg[0] < 64 ? nlg[0] : 64));
        if (d && bad++ < 6) {
            printf("test_motion: MISMATCH case %ld (kind %u), v0 %x / %x, hook calls %u / %u\n", it, which, r[0], r[1], nlg[0], nlg[1]);
            for (u32 k = 0; k < HSZ; k += 4) if (memcmp(sr.h + k, s1.h + k, 4)) { printf("  first at +%x (node %u + %x): %08x / %08x\n", k, k / 0x30, k % 0x30, *(u32 *)(sr.h + k), *(u32 *)(s1.h + k)); break; }
        }
    }
    printf("test_motion: %ld calls (%ld whole poses, %ld nodes, %ld ranges, %ld quaternions), %ld hook calls, %s (%ld mismatches)\n", N, kind[0], kind[1], kind[2], kind[3] + kind[4], played, bad ? "FAIL" : "PASS", bad);
    return bad != 0;
}
