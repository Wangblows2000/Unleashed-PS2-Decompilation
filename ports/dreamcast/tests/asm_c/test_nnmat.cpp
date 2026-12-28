/* Host part of tests/asm_c/test_nnmat.sh: src/platform/dc_nnmat.c against the translated original (bin2asm + mips2c of
 * SLUS_218.46 with the game's argmask rows: func_0052AF30 with 0x538270 / 0x5381A0 / 0x5363E0 / 0x51E4D0 translated).
 * PS2 window 0x00700000-0x01100000 mapped at its own address; the native runs on a stack inside the low 4 GiB
 * (ucontext: its GS state block's address goes to 0x536410 as a u32). The other callees are recording stubs that log
 * their arguments (0x536410: the block's words; 0x538210: the packet) and change state the caller reads after them
 * (packet index / pointer words, GS state globals, the material block). Values come from a per-pass generator.
 * Inputs: mode byte, object / material flags, blend modes, the 0x400 / 0x800 / default material paths. Compared: the
 * touched memory ranges, v0, the call logs. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#define FA u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32
#define OBJ  0x00900000u
#define MB   0x00900100u   /* material block {flags, material} */
#define MAT  0x00900200u   /* material (two layers: +0x70) */
#define MAT2 0x00900400u
#define VEC  0x00900600u   /* 0x5363B0's result */
static const u32 rng[][2] = { { 0x00873C80u, 0x220 }, { 0x0089C680u, 0x450 }, { 0x0089EB80u, 0x110 },
                              { 0x008728C0u, 0x10 }, { 0x0076B650u, 0x100 }, { 0x00768C80u, 0x40 }, { 0x008A41C0u, 0x40 }, { 0x0089EB00u, 0x80 }, { OBJ, 0x800 } };
#define NR (sizeof rng / sizeof rng[0])
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_0052AF30(FA); u32 __wrap_func_0052AF30(FA); u32 func_005246B0(FA); u32 __wrap_func_005246B0(FA); void func_00523BC0(void); void nat_00523BC0(void);
u32 func_00528130(u32), func_00527F50(u32, u32, u32, u32), func_00527EB0(u32), __wrap_func_00528130(u32), __wrap_func_00527F50(u32, u32, u32, u32), __wrap_func_00527EB0(u32);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u64 ps;
static u32 prnd(void) { ps ^= ps << 13; ps ^= ps >> 7; ps ^= ps << 17; return (u32)(ps >> 16); }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 bf(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }

#define LOGN 256
static u32 lg[2][LOGN][8], nlg[2], pass_, lost;
static void logc(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0, u32 f = 0, u32 g = 0) {
    if (nlg[pass_] >= LOGN) { lost++; return; }
    u32 *L = lg[pass_][nlg[pass_]++];
    L[0] = id; L[1] = a; L[2] = b; L[3] = c; L[4] = d; L[5] = e; L[6] = f; L[7] = g;
}
static u32 fh(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    return fb(a) ^ fb(b) * 3u ^ fb(c) * 5u ^ fb(d) * 7u ^ fb(e) * 11u ^ fb(f) * 13u ^ fb(g) * 17u ^ fb(h) * 19u;
}
static void poke(void) {   /* state the caller must read after a call */
    const u32 r = prnd() % 10;
    if (r == 0) M32(0x0089C930u) = prnd() % 4 ? prnd() & 0xFF : prnd();
    else if (r == 1) M32(0x00873D18u) = prnd() & 0x30;
    else if (r == 2) M32(0x00873D14u) = prnd() | 0xFFFF0000u;
    else if (r == 3) M32(0x0089C97Cu) = prnd() % 2 ? M32(0x0089C97Cu) ^ 1 : M32(0x0089C97Cu);
    else if (r == 4) M32(0x00873D44u) = M32(0x00873D44u) + prnd() % 3;
    else if (r == 5) M32(0x0089C938u) = M32(0x0089C938u) ^ (prnd() & 0x1F);
    else if (r == 6) M32(0x00873D10u) = prnd();
}
extern "C" {
u32 func_00531770(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) {
    logc(1, a0, a1, a2, a3, t0, t1 ^ t2 * 3u ^ t3 * 5u);
    if (prnd() % 2) M32(0x008728C4u) = prnd() % 2 ? MAT : MAT2;
    if (prnd() % 4 == 0) M32(0x008728C0u) = prnd();
    return prnd();
}
u32 func_00529DB0(u32 a0) { logc(2, a0); poke(); return prnd(); }
u32 func_00529C50(f32 f12, f32 f13, f32 f14, f32 f15) { logc(3, fb(f12), fb(f13), fb(f14), fb(f15)); poke(); return prnd(); }
u32 func_00536420(u32 a0) { logc(20, a0); poke(); return prnd(); }
u32 func_00520B00(u32 a0) { logc(22, a0); if (prnd() % 2) M32(0x0089C91Cu) = prnd() % 4; return prnd(); }
u32 func_00536940(void) { logc(23, M32(0x008A41D0u), M32(0x008A41D4u), M32(0x008A41D8u), M32(0x008A41DCu)); poke(); return prnd(); }
u32 func_00524A50(u32 a0, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) { logc(24, a0, fh(f12, f13, f14, f15, f16, f17, f18, f19)); poke(); return prnd(); }
u32 func_005242A0(u32 a0) {
    logc(25, a0, M32(0x00873D44u));
    if (prnd() % 2) { const u32 e = M32(0x00873D40u) + (M32(0x00873D44u) << 4); M32(e + 0x10) = prnd(); M32(0x00873D44u) = M32(0x00873D44u) + 1; }
    if (prnd() % 8 == 0) M32(a0) = prnd();
    poke();
    return prnd();
}
u32 func_00536390(u32 a0) { logc(6, a0); poke(); return prnd(); }
u32 func_005363A0(u32 a0) { logc(7, a0); return prnd(); }
u32 func_005363B0(void) { logc(8); for (u32 k = 0; k < 12; k += 4) M32(VEC + k) = prnd(); return VEC; }
/* dc_gspacket.c sends the lit copy at once; here as the original does it: the colours, then the packet's first row moved to the second */
void dc_gp_lit(u32 k, u32 m) {
    if (k) func_005363A0(m); else func_00536390(m);
    const u32 v = func_005363B0(), x = M32(v), y = M32(v + 4), z = M32(v + 8);
    M32(v + 16) = x; M32(v + 20) = y; M32(v + 24) = z; M32(v) = 0; M32(v + 4) = 0; M32(v + 8) = 0;
}
u32 func_005363C0(u32 a0) { logc(9, a0); poke(); return prnd(); }
u32 func_005363D0(u32 a0) { logc(10, a0); return prnd(); }
u32 func_00536410(u32 a0) {
    logc(11, M32(a0), M32(a0 + 4), M32(a0 + 8) ^ M32(a0 + 12) * 3u, M32(a0 + 16), M32(a0 + 20), M32(a0 + 24) ^ M32(a0 + 28) * 3u);
    poke();
    return prnd();
}
u32 func_00538210(u32 a0) {
    u32 h = 0;
    for (u32 k = 0; a0 && k < 0x100; k += 4) h = h * 31u + M32(a0 + k);
    logc(12, a0, h, M32(0x00873D44u));
    return prnd();
}
u32 func_0052AAC0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(13, a0, a1, a2, a3, t0, t1 ^ t2 * 3u ^ t3 * 5u, fh(f12, f13, f14, f15, f16, f17, f18, f19));
    if (prnd() % 2) {   /* appends packet entries */
        const u32 n = prnd() % 3, i = M32(0x00873D44u);
        for (u32 k = 0; k < n; k++) { const u32 e = M32(0x00873D40u) + ((i + k) << 4); M32(e + 0x10) = prnd(); M32(e + 0x18) = 0x50 + k; }
        M32(0x00873D44u) = i + n;
    }
    poke();
    return prnd();
}
u32 func_0052A450(u32 a0, u32 a1, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(14, a0, a1, fh(f12, f13, f14, f15, f16, f17, f18, f19));
    if (prnd() % 2) M32(0x00873D44u) = M32(0x00873D44u) + prnd() % 3;
    poke();
    return prnd();
}
}

static ucontext_t uc_main, uc_nat;
static u8 nat_stack[1 << 18] __attribute__((aligned(16)));
static u32 nat_a[8], nat_ret; static f32 nat_f[8];
static int fn;   /* 0: 0x52AF30, 1: 0x5246B0, 2: 0x523BC0, 3-5: 0x528130, 0x527F50, 0x527EB0 */
static u32 pairs(int nat, const u32 *a) {   /* (what they return is what 0x538210 does: nobody reads it) */
    if (fn == 3) (nat ? __wrap_func_00528130 : func_00528130)(a[1]);
    else if (fn == 4) (nat ? __wrap_func_00527F50 : func_00527F50)(a[1], a[2], a[3], a[4]);
    else (nat ? __wrap_func_00527EB0 : func_00527EB0)(a[1] & 1);
    return 0;
}
static void nat_tramp(void) {
    if (fn == 2) { nat_00523BC0(); nat_ret = 0; return; }
    if (fn > 2) { nat_ret = pairs(1, nat_a); return; }
    nat_ret = (fn ? __wrap_func_005246B0 : __wrap_func_0052AF30)(nat_a[0], nat_a[1], nat_a[2], nat_a[3], nat_a[4], nat_a[5], nat_a[6], nat_a[7], nat_f[0],
                                   nat_f[1], nat_f[2], nat_f[3], nat_f[4], nat_f[5], nat_f[6], nat_f[7]);
}
static u32 call_native(const u32 *a, const f32 *f) {
    memcpy(nat_a, a, sizeof nat_a); memcpy(nat_f, f, sizeof nat_f);
    getcontext(&uc_nat);
    uc_nat.uc_stack.ss_sp = nat_stack; uc_nat.uc_stack.ss_size = sizeof nat_stack; uc_nat.uc_link = &uc_main;
    makecontext(&uc_nat, nat_tramp, 0);
    swapcontext(&uc_main, &uc_nat);
    return nat_ret;
}

static u8 s0[NR][0x800], s1[NR][0x800];
static void snap(u8 (*s)[0x800]) { for (u32 i = 0; i < NR; i++) memcpy(s[i], (void *)(uintptr_t)rng[i][0], rng[i][1]); }
static void put(u8 (*s)[0x800]) { for (u32 i = 0; i < NR; i++) memcpy((void *)(uintptr_t)rng[i][0], s[i], rng[i][1]); }
static long fails, cases, calls, ret1;
static void run(u32 seed) {
    u32 a[8]; f32 f[8];
    for (int i = 0; i < 8; i++) { a[i] = rnd(); f[i] = bf(rnd() & 0xBFFFFFFFu); }
    a[0] = OBJ;
    M32(0x00873CC8u) = rnd() % 4 ? OBJ + 0x7F0 : 0;   /* the texture list: only looked up for a prefetch */
    snap(s0);
    u32 r[2];
    for (int p = 0; p < 2; p++) {
        put(s0);
        pass_ = p; nlg[p] = 0; ps = seed * 0x2545F4914F6CDD1Dull + 11; h_sp = 0;
        r[p] = p ? call_native(a, f)
                 : fn == 2 ? (func_00523BC0(), 0) : fn > 2 ? pairs(0, a) : (fn ? func_005246B0 : func_0052AF30)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
        if (!p) snap(s1);
    }
    cases++; calls += nlg[0]; ret1 += r[0] == 1;
    int dm = 0; u32 at = 0, x0 = 0, x1 = 0;
    for (u32 i = 0; i < NR && !dm; i++)
        for (u32 k = 0; k < rng[i][1]; k += 4)
            if (memcmp(s1[i] + k, (void *)(uintptr_t)(rng[i][0] + k), 4)) {
                dm = 1; at = rng[i][0] + k; memcpy(&x0, s1[i] + k, 4); x1 = M32(at); break;
            }
    const int dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
    if ((dm || dl || r[0] != r[1]) && fails++ < 12) {
        printf("test_nnmat: MISMATCH seed %u: memory %d, calls %u / %u%s, v0 %08x / %08x\n", seed, dm, nlg[0], nlg[1],
               dl ? " (differ)" : "", r[0], r[1]);
        if (dm) printf("  first difference at %08x: %08x / %08x\n", at, x0, x1);
        for (u32 k = 0; dl && k < nlg[0] && k < nlg[1]; k++)
            if (memcmp(lg[0][k], lg[1][k], sizeof lg[0][k])) {
                printf("  call %u: %x %08x %08x %08x %08x %08x / %x %08x %08x %08x %08x %08x\n", k, lg[0][k][0], lg[0][k][1],
                       lg[0][k][2], lg[0][k][3], lg[0][k][4], lg[0][k][5], lg[1][k][0], lg[1][k][1], lg[1][k][2],
                       lg[1][k][3], lg[1][k][4], lg[1][k][5]);
                break;
            }
    }
}
static u32 blend(void) { static const u32 b[7] = { 0x4000, 0x1000, 0x800, 0x2000, 0x400, 0x200, 0x100 }; return b[rnd() % 7] | (rnd() & 0x80FF); }
static void material(u32 m) {
    for (u32 l = 0; l < 2; l++) {
        const u32 e = m + 0x70 * l;
        M32(e + 0x40) = (rnd() % 16 == 0 ? 0x10 : 0) | (rnd() % 2 ? 8 : 0) | (rnd() % 4 == 0 ? 0x40000000u : 0) |
                        (rnd() % 2) | (rnd() % 2 ? 0x1000000u : 0) | (rnd() % 2 ? 0x20 : 0) | (rnd() % 2 ? 0x10000u : 0);
        M32(e + 0x44) = (rnd() % 2 ? 0x40 : 0) | (rnd() % 2 ? 0x10 : 0) | (rnd() & 0x3000);
        M32(e + 0x50) = blend();
    }
    M32(m + 0xC0) = blend();
    M32(m + 0xB4) = rnd() & 0x0F0F;
}
static void fill(void) {
    for (u32 i = 0; i < NR; i++) for (u32 k = 0; k < rng[i][1]; k += 4) M32(rng[i][0] + k) = rnd();
    static const u8 modes[10] = { 0, 0x80, 0x10, 8, 0x40, 4, 0x20, 2, 1, 3 };
    M8(0x0089C924u) = rnd() % 3 ? 0 : modes[rnd() % 10];
    M32(OBJ + 0x34) = rnd() % 4 == 0 ? 0x00100000u : rnd() & 0x000FFFFFu;
    M32(OBJ + 0x38) = rnd() % 2; M32(OBJ + 0x1C) = MB;
    if (rnd() % 2) M32(OBJ + 4) = M32(OBJ);
    M32(MB) = (rnd() % 3 == 0 ? 0x400 : 0) | (rnd() % 2 ? 0x800 : 0) | (rnd() & 0x30);
    M32(MB + 4) = rnd() % 2 ? MAT : MAT2;
    M32(0x008728C0u) = (rnd() % 2 ? 0x400 : 0x800) | (rnd() & 0x10); M32(0x008728C4u) = MAT;
    material(MAT); material(MAT2); material(0x0076B650u);
    M32(0x0089C914u) = rnd() % 2; M32(0x0089C910u) = rnd() % 2; M32(0x0089C91Cu) = rnd() % 4;
    M32(0x00768C84u) = rnd() % 2; M32(0x00873E88u) = rnd() % 2;
    M32(0x00873E94u) = fb(bf(rnd() & 0xBFFFFFFFu));
    M32(0x00873D24u) = rnd() % 2; M32(0x0089C8F0u) = rnd() % 2; M32(0x0089C8F4u) = rnd() % 3 == 0; M32(0x0089C920u) = rnd() % 2; M32(0x00873D1Cu) = rnd() % 2;
    M32(0x0089C958u) = rnd() % 3; M32(0x0089C960u) = rnd() % 2; M32(0x0089C95Cu) = rnd() % 4; M32(0x0089C69Cu) = rnd() % 2;
    if (rnd() % 2) M32(0x0089C97Cu) = 0;   /* often equal to the computed state word (no write) */
    M32(0x0089C930u) = rnd() % 2 ? 0 : rnd() & 0xFF; M32(0x00873E24u) = rnd() % 2 ? 0 : rnd() & 0x23;
    M32(0x00873D18u) = 0; M32(0x00873D14u) = 0xFFFFFFFFu;
}
int main(int argc, char **argv) {   /* [rounds] */
    const u32 rounds = argc > 1 ? strtoul(argv[1], 0, 0) : 20000;
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_nnmat: cannot map the PS2 window\n"); return 2; }
    if ((uintptr_t)nat_stack >> 32) { printf("test_nnmat: native stack above 4 GiB\n"); return 2; }
    for (u32 seed = 1; seed <= rounds; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull + 5;
        fill();
        run(seed);
        fn = 1; fill(); if (seed % 2) M32(MB) = M32(MB) & ~0x800u; run(seed); for (fn = 2; fn < 6; fn++) { fill(); run(seed); }
        fn = 0;
    }
    printf("test_nnmat: 0052AF30, 005246B0, 00523BC0, 00528130, 00527F50, 00527EB0 %ld draws (%ld callee calls, %ld returned 1), %s (%ld mismatches%s)\n", cases, calls,
           ret1, fails || lost ? "FAIL" : "PASS", fails, lost ? ", call log overflow" : "");
    return fails != 0 || lost;
}
