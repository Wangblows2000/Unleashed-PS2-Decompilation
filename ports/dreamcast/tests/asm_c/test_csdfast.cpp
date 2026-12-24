/* Host part of tests/asm_c/test_csdfast.sh: src/platform/dc_csdfast.c against the translated originals (bin2asm +
 * mips2c of SLUS_218.46 with the game's argmask rows: func_0028A0A0, func_0028C620, func_002896A0 and their leaf
 * setters / getters). PS2 window 0x00700000-0x01100000 mapped at its own address.
 * The callees that stay out of line (0028B220, 00288DA0, 00288E60, 0028B990, 0028C810, 00289B00, 0028D560, 0028D5D0)
 * are stubs: each logs its arguments (for the frame pointers the 0028A0A0 callees get: the words they read
 * through them, {t0, anim}, and the flag word's value on entry), then writes its outputs and returns values from a per-pass generator (the same sequence
 * when the calls match); 0028C810 hands out one of two texlist objects.
 * 0028A0A0: random channel masks (override, mask, done bits; mask / table pointers null or not), track tables, the id
 * compare taken both ways, flag 0 / 1 returns. 0028C620: node words and texlist fields drawn from small sets (equal
 * and different values), attr+0x94 on / off. 002896A0: floats from a small set incl. +-0, ids / parents / globals
 * equal or not, track counts -1..8; the track stub also moves the words the caller re-reads after each call.
 * Compared: the node / anim / texlist memory, v0, the call logs. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define HEAP 0x00900000u
#define HSZ 0x00004000u
#define NODE (HEAP + 0x0000u)
#define OV   (HEAP + 0x0100u)
#define MASK (HEAP + 0x0200u)
#define TRK  (HEAP + 0x0300u)
#define TBLP (HEAP + 0x0500u)
#define TBL  (HEAP + 0x0600u)
#define ANIM (HEAP + 0x0700u)
#define AV   (HEAP + 0x0800u)
#define TEX  (HEAP + 0x0900u)
#define TEX2 (HEAP + 0x0A00u)
#define ATTR (HEAP + 0x0B00u)
#define NODE2 (HEAP + 0x0C00u)
#define ANIM2 (HEAP + 0x0D00u)
#define S3   (HEAP + 0x0E00u)
#define FPB  (HEAP + 0x0E80u)
#define PAR  (HEAP + 0x0F00u)
#define ENT  (HEAP + 0x1000u)
#define ENT2 (HEAP + 0x1100u)
#define A28  (HEAP + 0x1200u)
#define S3A  (HEAP + 0x1300u)
#define FPA  (HEAP + 0x1400u)
#define FA u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_0028A0A0(FA); u32 __wrap_func_0028A0A0(FA);
u32 func_0028C620(FA); u32 __wrap_func_0028C620(FA);
u32 func_002896A0(FA); u32 __wrap_func_002896A0(FA);
long n_real;
u32 __real_func_0028A0A0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14,
                         f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    n_real++;
    return func_0028A0A0(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u64 ps;
static u32 prnd(void) { ps ^= ps << 13; ps ^= ps >> 7; ps ^= ps << 17; return (u32)(ps >> 16); }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 bf(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }

#define LOGN 512
static u32 lg[2][LOGN][10], nlg[2], pass_;
static void logc(u32 id, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i) {
    if (nlg[pass_] >= LOGN) return;
    u32 *L = lg[pass_][nlg[pass_]++];
    L[0] = id; L[1] = a; L[2] = b; L[3] = c; L[4] = d; L[5] = e; L[6] = f; L[7] = g; L[8] = h; L[9] = i;
}
static u32 anim_id;
extern "C" {
u32 func_0028B220(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(1, a1, a2, a3, M32(t0), M32(t1), M32(t1 + 4), t2 ^ t3 * 3u, fb(f12) ^ fb(f13) * 5u,
         fb(f14) ^ fb(f15) * 7u ^ fb(f16) * 11u ^ fb(f17) * 13u ^ fb(f18) * 17u ^ fb(f19) * 19u);
    M32(a0) = prnd(); M32(t0) = prnd() % 3 == 0 ? 0 : 1;
    return prnd();
}
u32 func_00288DA0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    logc(2, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return prnd() % 2 ? anim_id : anim_id + 1 + prnd() % 3;
}
u32 func_00288E60(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    logc(3, a1, a2, a3, 0, 0, 0, 0, 0, 0);
    M32(a0) = prnd();
    return prnd();
}
/* The calls the native code leaves out (the value comes back as it is) run the translation (tr_, test_csdfast.sh), unlogged: node and v0 must agree */
u32 tr_0028B990(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static long same_n;
u32 func_0028B990(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18,
                  f32 f19) {
    if ((a1 != 1 && a1 != 2) || (int)M32(M32(a2 + 4)) < 2) { same_n++; return tr_0028B990(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19); }
    logc(4, a1, M32(a2), M32(a2 + 4), a3, t2, t3, fb(f12), fb(f13), 0);
    M32(a0) = prnd();
    return prnd();
}
u32 func_00289B00(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(6, a0, a1, a2, a3, t0, t1, t2, t3, fb(f12) ^ fb(f13) * 5u ^ fb(f14) * 7u ^ fb(f15) * 11u ^ fb(f16) * 13u ^
         fb(f17) * 17u ^ fb(f18) * 19u ^ fb(f19) * 23u);
    M32(a0 + 8) = prnd() % 3 ? 1 : 0;
    const u32 r = prnd() % 16;   /* the caller re-reads these after each call */
    if (r == 0) M32(ANIM2 + 0x24) = M32(ANIM2 + 0x24) - 1;
    else if (r == 1) M32(NODE2 + 4) = M32(NODE2 + 4) == ENT ? ENT2 : ENT;
    else if (r == 2) M32(ANIM2 + 0x28) = M32(ANIM2 + 0x28) + 4;
    else if (r == 3) M32(S3 + 4) = M32(S3 + 4) + 4;
    else if (r == 4) M32(FPB + 4) = M32(FPB + 4) + 4;
    return prnd();
}
u32 func_0028D560(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    logc(7, a0, M32(a0 + 0x7C), 0, 0, 0, 0, 0, 0, 0);
    M32(a0 + 0x7C) = prnd();
    return prnd();
}
u32 CsdmScene_GetOrCreateMotionPattern(u32) { abort(); }   /* the setters: test_csdscene */
u32 func_0028D5D0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    logc(8, M32(PAR + 0x7C), 0, 0, 0, 0, 0, 0, 0, 0);
    return prnd();
}
u32 func_0028C810(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    const u32 t = prnd() % 4 == 0 ? TEX2 : TEX;
    logc(5, t, 0, 0, 0, 0, 0, 0, 0, 0);
    return t;
}
}

static u8 s0[HSZ], s1[HSZ];
static long fails, cases[3], calls[3];
static u32 g_s3, g_s6, g_s2, g_fp, g_f12;
static void run(int which, u32 seed) {
    const u32 t0 = rnd() % 4 ? rnd() : 0, t1 = rnd(), t2 = rnd(), t3 = rnd();
    const f32 f[8] = { bf(rnd() & 0xBFFFFFFFu), bf(rnd() & 0xBFFFFFFFu), bf(rnd()), bf(rnd()), bf(rnd()), bf(rnd()),
                       bf(rnd()), bf(rnd()) };
    const u32 msk = rnd() % 5 ? MASK : 0, tbl = rnd() % 3 ? TBLP : 0;
    memcpy(s0, (void *)(uintptr_t)HEAP, HSZ);
    u32 r[2];
    for (int p = 0; p < 2; p++) {
        memcpy((void *)(uintptr_t)HEAP, s0, HSZ);
        pass_ = p; nlg[p] = 0; ps = seed * 0x2545F4914F6CDD1Dull + 11; h_sp = 0; n_real = 0;
        if (which == 0) r[p] = (p ? __wrap_func_0028A0A0 : func_0028A0A0)(NODE, ANIM, msk, tbl, t0, t1, t2, t3, f[0], f[1],
                                                                          f[2], f[3], f[4], f[5], f[6], f[7]);
        else if (which == 1) r[p] = (p ? __wrap_func_0028C620 : func_0028C620)(NODE, ATTR, t0, t1, t2, t3, 0, 0, f[0], f[1],
                                                                               f[2], f[3], f[4], f[5], f[6], f[7]);
        else r[p] = (p ? __wrap_func_002896A0 : func_002896A0)(NODE2, ANIM2, g_s3, g_fp, g_s6, g_s2, t2, t3, bf(g_f12),
                                                               f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
        if (!p) memcpy(s1, (void *)(uintptr_t)HEAP, HSZ);
    }
    cases[which]++; calls[which] += nlg[0];
    const int dm = memcmp(s1, (void *)(uintptr_t)HEAP, HSZ) != 0;
    const int dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
    if ((dm || dl || r[0] != r[1] || n_real) && fails++ < 12) {
        printf("test_csdfast: %s MISMATCH seed %u: memory %d, calls %u / %u%s, v0 %08x / %08x, real %ld\n",
               which == 2 ? "002896A0" : which ? "0028C620" : "0028A0A0", seed, dm, nlg[0], nlg[1], dl ? " (differ)" : "", r[0], r[1], n_real);
        for (u32 k = 0; dm && k < HSZ; k += 4)
            if (memcmp(s1 + k, (void *)(uintptr_t)(HEAP + k), 4)) {
                printf("  first difference at %08x: %08x / %08x\n", HEAP + k, *(u32 *)(s1 + k), M32(HEAP + k)); break;
            }
    }
}
static void fill(void) {
    for (u32 k = 0; k < HSZ; k += 4) M32(HEAP + k) = rnd();
    /* 0028A0A0 */
    const u32 ch = rnd() % 4 == 0 ? 0x7FFF : rnd() & 0x7FFF;
    M32(NODE + 0x74) = rnd() % 3 ? rnd() & rnd() & 0x7FFF : 0;
    M32(NODE + 0x78) = OV;
    M32(NODE + 0x7C) = (rnd() % 3 ? rnd() & rnd() & ch : 0) | (rnd() & 0xFFF78000u & ~(rnd() % 2 ? 0x200000u : 0));
    M32(MASK) = rnd() % 4 ? rnd() & 0x7FFF : 0x7FFF;
    M32(MASK + 4) = TRK;
    M32(TBLP) = TBL;
    anim_id = rnd() % 100;
    M32(ANIM + 0x2C) = anim_id;
    M32(ANIM) = rnd() % 5 - 1;   /* the cast's kind */
    M32(ANIM + 0x30) = AV;
    /* 0028C620 */
    static const u32 vals[4] = { 0, 1, 2, 3 };
    M32(NODE + 0x38) = rnd();
    if (rnd() % 2) M32(NODE + 0x38) = (M32(NODE + 0x38) & ~0xFFu) | (rnd() % 3);
    M32(ATTR + 0x94) = rnd() % 2 ? 0 : rnd();
    for (int i = 0; i < 3; i++) { M32(ATTR + 0x58 + 4 * i) = vals[rnd() % 4]; M32(TEX + 0x34 + 4 * i) = vals[rnd() % 4]; M32(TEX2 + 0x34 + 4 * i) = vals[rnd() % 4]; }
    for (u32 o = 0x18; o <= 0x28; o += 4) { M32(TEX + o) = vals[rnd() % 4]; M32(TEX2 + o) = vals[rnd() % 4]; }
    M32(TEX + 8) = rnd() % 2; M32(TEX2 + 8) = rnd() % 2;
    /* 002896A0: floats from a small set (0, -0, equal pairs); the globals often equal the node words */
    static const f32 fl[8] = { 0.0f, -0.0f, 1.0f, 0.5f, -2.0f, 3.25f, 1e-3f, -0.75f };
#define FV fb(fl[rnd() % 8])
    g_s3 = rnd() % 4 ? S3 : 0; g_s6 = rnd() % 5; g_s2 = rnd() % 4 ? PAR : 0; g_fp = rnd() % 3 ? FPB : 0;
    M32(NODE2 + 4) = ENT; M32(NODE2 + 8) = rnd() % 2; M32(NODE2 + 0xC) = FV; M32(NODE2 + 0x10) = FV;
    M32(NODE2 + 0x14) = rnd() % 3 ? g_s2 : rnd() % 2 ? PAR : 0;
    for (u32 o = 0x18; o < 0x38; o += 4) M32(NODE2 + o) = FV;
    M32(NODE2 + 0x38) = rnd() % 2 ? 0 : rnd();
    M32(NODE2 + 0x3C) = rnd() % 4 ? g_s3 : rnd() % 2 ? S3 : 0;
    M32(NODE2 + 0x40) = rnd() % 4 ? g_s6 : rnd() % 5;
    const u32 gl[6][2] = { { 0x008813C0u, 0x18 }, { 0x008813C4u, 0x1C }, { 0x008813E0u, 0x20 }, { 0x008813E4u, 0x24 },
                           { 0x00871410u, 0x30 }, { 0x00871414u, 0x34 } };
    const int same = rnd() % 2;
    for (int i = 0; i < 6; i++) M32(gl[i][0]) = same || rnd() % 3 ? M32(NODE2 + gl[i][1]) : FV;
    M32(0x008813D0u) = FV; M32(0x008813D4u) = FV;
    if (rnd() % 2) M32(NODE2 + 0x28) = fb(bf(M32(0x008813D0u)) * bf(M32(0x008813C0u)));
    if (rnd() % 2) M32(NODE2 + 0x2C) = fb(bf(M32(0x008813D4u)) * bf(M32(0x008813C4u)));
    const u32 k = rnd() % 4;
    g_f12 = k == 0 ? FV : k == 1 ? fb(-bf(FV)) : M32(NODE2 + 0xC);
    M32(ANIM2 + 0x24) = (u32)((int)(rnd() % 10) - 1); M32(ANIM2 + 0x28) = A28;
    M32(S3 + 4) = S3A; M32(FPB + 4) = FPA;
    M32(PAR + 0x7C) = rnd() & ~(rnd() % 2 ? 0x8000u : 0);
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_csdfast: cannot map the PS2 window\n"); return 2; }
    for (u32 seed = 1; seed <= 300000; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull + 5;
        fill();
        run(seed % 3, seed);
    }
    printf("test_csdfast: %ld calls of 0028B990 that change nothing\n", same_n);
    if (!same_n) fails++;
    printf("test_csdfast: 0028A0A0 %ld nodes (%ld callee calls), 0028C620 %ld nodes (%ld calls), 002896A0 %ld scenes (%ld "
           "calls), %s (%ld mismatches)\n", cases[0], calls[0], cases[1], calls[1], cases[2], calls[2],
           fails ? "FAIL" : "PASS", fails);
    return fails != 0;
}
