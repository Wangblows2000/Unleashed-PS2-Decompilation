/* Host part of tests/asm_c/test_hkasample.sh: src/platform/dc_hkasample.c against the translated original (bin2asm +
 * mips2c of SLUS_218.46 with the game's argmask rows: func_00543FF0). PS2 window 0x00700000-0x01100000 mapped at its
 * own address; the native runs on a stack inside the low 4 GiB (ucontext: its frame block / array addresses go to the
 * callees as u32). Callees are recording stubs: 0x543B80, 0x5432C0 / 0x5436F0 (log the block words, change pose and
 * weights), 0x54D3C0, 0x5483E0, 0x552AF0, the virtual calls (stack allocator alloc / free, two animation classes'
 * sample slots 0x14 / 0x18: fill the buffer) behind the resolvers, which log the address and upper halves; stubs change
 * state the caller reads after them. mfc0 traps (monitor stream on) log and leave the function (longjmp / setcontext).
 * Values come from a per-pass generator. Compared: the touched memory ranges, v0, the call logs. */
#include <setjmp.h>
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
#define CS    0x00900000u   /* control set: +0x10 controls, +0x14 count, +0x1C reference holder, +0x20 threshold */
#define CA    0x00900040u   /* control pointers */
#define RH    0x00900080u   /* +0x14 reference pose */
#define CTL   0x00901000u   /* controls, 0x80 apart */
#define BND   0x00901400u   /* bindings, 0x40 apart: +0 anim, +4, +0xC pass byte */
#define ANIM  0x00901800u   /* animations, 0x40 apart: +0 vtable, +0x10 bones */
#define VTA   0x00901A00u
#define VTB   0x00901A40u
#define ALLOC 0x00901C00u   /* +0 vtable, +0xC cur, +0x14 last, +0x18 end */
#define VTAL  0x00901C80u
#define MON   0x00901D00u   /* +4 cur, +0xC end */
#define MBUF  0x00901E00u
#define POSE  0x00980000u
#define REF   0x00A00000u
#define ARENA 0x00A80000u
#define SLOW  0x00B00000u
static const u32 rng[][2] = { { 0x00872F50u, 0x20 }, { CS, 0x2000 }, { POSE, 0x500 }, { REF, 0x500 }, { ARENA, 0x1000 },
                              { SLOW, 0x1000 } };
#define NR (sizeof rng / sizeof rng[0])
extern "C" {
volatile u32 dc_mips_argsp, dc_trace[32], dc_trace_i;
static u8 h_stack[1 << 20] __attribute__((aligned(16))); u32 h_sp;
u8 *h_frame(unsigned n) { h_sp = (h_sp + n + 15) & ~15u; if (h_sp > sizeof h_stack) abort(); return h_stack + sizeof h_stack - h_sp; }
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); abort(); }
void dc_mips_cache_line(u32) {}
u32 func_00543FF0(FA); u32 __wrap_func_00543FF0(FA);
}
static u64 rs = 0x9E3779B97F4A7C15ull;
static u32 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return (u32)(rs >> 16); }
static u64 ps;
static u32 prnd(void) { ps ^= ps << 13; ps ^= ps >> 7; ps ^= ps << 17; return (u32)(ps >> 16); }
static u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 bf(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static u32 frw(u32 r) {   /* 0 or +-[2^-15, 2) */
    return r % 16 == 0 ? 0 : (r << 8 & 0x80000000u) | (0x70u + (r >> 4) % 16) << 23 | (r * 0x9E3779B1u & 0x7FFFFFu);
}

#define LOGN 512
static u32 lg[2][LOGN][8], nlg[2], pass_, lost;
static void logc(u32 id, u32 a = 0, u32 b = 0, u32 c = 0, u32 d = 0, u32 e = 0, u32 f = 0, u32 g = 0) {
    if (nlg[pass_] >= LOGN) { lost++; return; }
    u32 *L = lg[pass_][nlg[pass_]++];
    L[0] = id; L[1] = a; L[2] = b; L[3] = c; L[4] = d; L[5] = e; L[6] = f; L[7] = g;
}
static u32 fh(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h) {
    return fb(a) ^ fb(b) * 3u ^ fb(c) * 5u ^ fb(d) * 7u ^ fb(e) * 11u ^ fb(f) * 13u ^ fb(g) * 17u ^ fb(h) * 19u;
}
static u32 sh(const char *s) { u32 h = 5381; while (*s) h = h * 33u + (u8)*s++; return h; }
static void poke(void) {   /* state the caller must read after a call */
    const u32 r = prnd() % 24;
    if (r == 0) M32(CS + 0x14) = prnd() % 7;
    else if (r == 1) M32(CS + 0x20) = prnd() % 3 ? frw(prnd()) & 0x7FFFFFFFu : frw(prnd());
    else if (r == 2) M32(ALLOC + 0x14) = M32(ALLOC + 0xC);
    else if (r == 3) M32(ALLOC + 0x18) = M32(ALLOC + 0xC) + prnd() % 0x400;
    else if (r == 4) M32(ANIM + 0x40 * (prnd() % 3) + 0x10) = prnd() % 13;
    else if (r == 5) M32(CTL + 0x80 * (prnd() % 6) + 8) = frw(prnd());
    else if (r == 6) M32(CTL + 0x80 * (prnd() % 6) + 0xC) = frw(prnd());
    else if (r == 7) M8(BND + 0x40 * (prnd() % 6) + 0xC) = prnd() % 2;
    else if (r == 8 && prnd() % 4 == 0) M32(MON + 0xC) = MBUF + 0x80;   /* monitor on: the next timer traps */
    else if (r == 9) M32(RH + 0x14) = REF + (prnd() % 2) * 0x30;
}
static void fillbuf(u32 b, u32 n) { for (u32 k = 0; k < n * 12 && k < 0x100; k++) M32(b + 4 * k) = frw(prnd()); }
extern "C" {
static u32 v_alloc(FA);
static u32 v_free(FA);
#define VSAMP(nm, id, bufarg) \
static u32 nm(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, \
              f32 f16, f32 f17, f32 f18, f32 f19) { \
    logc(id, a0, a1, a2, a3, t0, t1 ^ t2 * 3u ^ t3 * 5u, fh(f12, f13, f14, f15, f16, f17, f18, f19)); \
    fillbuf(bufarg, M32(a0 + 0x10)); poke(); return prnd(); }
VSAMP(v_s14a, 22, a1) VSAMP(v_s18a, 23, a2) VSAMP(v_s14b, 24, a1) VSAMP(v_s18b, 25, a2)
static u32 v_alloc(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                   f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(20, a0, a1, a2, a3, t0, t1 ^ t2 * 3u ^ t3 * 5u, fh(f12, f13, f14, f15, f16, f17, f18, f19));
    poke();
    return SLOW + (prnd() % 4) * 0x400;
}
static u32 v_free(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15,
                  f32 f16, f32 f17, f32 f18, f32 f19) {
    logc(21, a0, a1, a2, a3, t0, t1 ^ t2 * 3u ^ t3 * 5u, fh(f12, f13, f14, f15, f16, f17, f18, f19));
    poke();
    return prnd();
}
static void *target(u32 a) {
    switch (a) {
    case 0x00F00014u: return (void *)v_s14a; case 0x00F00018u: return (void *)v_s18a;
    case 0x00F00114u: return (void *)v_s14b; case 0x00F00118u: return (void *)v_s18b;
    case 0x00F0001Cu: return (void *)v_alloc; case 0x00F00020u: return (void *)v_free;
    }
    printf("test_hkasample: computed call to %08x\n", a); abort();
}
void *mips_resolve(u32 a) { logc(8, a); return target(a); }
void *mips_resolve_w(u32 a, u32 h1, u32 h2, u32 h3) { logc(8, a, h1, h2, h3); return target(a); }
void *dc_ic_miss(void *, u32 a) { logc(8, a); return target(a); }
void *dc_ic_miss_w(void *, u32 a, u32 h1, u32 h2, u32 h3) { logc(8, a, h1, h2, h3); return target(a); }
u32 func_00543B80(u32 a0, u32 a1, u32 a2, u32 a3) { logc(26, a0, a1, a2, a3); poke(); return prnd() % 6; }
u32 func_005432C0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1) {
    logc(27, M32(a0), M32(a0 + 4), M32(a0 + 8), M32(a0 + 12), M32(a0 + 16), M32(a0 + 20));
    logc(28, a1, a2, a3, t0, t1);
    const u32 n = M32(a0 + 8) < 25 ? M32(a0 + 8) : 0;
    for (u32 k = 0; k < n; k++) {
        if (prnd() % 2) M32(a2 + 4 * k) = prnd() % 4 ? (prnd() & 0x3FFFFFFFu) : 0;   /* weight in [0, 2) */
        if (prnd() % 2) M32(a1 + 48 * k + 4 * (prnd() % 12)) = frw(prnd());
    }
    poke();
    return prnd();
}
u32 func_005436F0(u32 a0, u32 a1) {
    logc(29, M32(a0), M32(a0 + 4), M32(a0 + 8), M32(a0 + 12), M32(a0 + 16), M32(a0 + 20));
    logc(30, a1);
    const u32 n = M32(a0 + 8) < 25 ? M32(a0 + 8) : 0;
    for (u32 k = 0; k < n; k++) if (prnd() % 2) M32(a1 + 48 * k + 4 * (prnd() % 12)) = frw(prnd());
    poke();
    return prnd();
}
u32 func_0054D3C0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0) {
    u32 h = 0;
    for (u32 k = 0; k < a2 && k < 25; k++) h = h * 31u + M32(a1 + 4 * k);
    logc(31, a0, a1, a2, a3, t0, h);
    poke();
    return prnd();
}
u32 func_005483E0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32, u32, u32, f32 f12, f32, f32, f32, f32, f32, f32, f32) {
    logc(32, M32(a0), M32(a0 + 4), M32(a0 + 8), a1, a2, a3 ^ t0, fb(f12)); return prnd();
}
u32 func_00552AF0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32, u32, u32, f32 f12, f32, f32, f32, f32, f32, f32, f32) {
    logc(33, a0, a1, a2, a3, t0, fb(f12)); return prnd();
}
}

static ucontext_t uc_main, uc_nat;
static jmp_buf jb;
extern "C" void mips_trap_insn(const char *i, const char *fn) {
    logc(34, sh(i), sh(fn));
    if (pass_ == 0) longjmp(jb, 1);
    setcontext(&uc_main);
}
static u8 nat_stack[1 << 18] __attribute__((aligned(16)));
static u32 nat_a[8]; static volatile u32 nat_ret; static f32 nat_f[8];
static void nat_tramp(void) {
    nat_ret = __wrap_func_00543FF0(nat_a[0], nat_a[1], nat_a[2], nat_a[3], nat_a[4], nat_a[5], nat_a[6], nat_a[7], nat_f[0],
                                   nat_f[1], nat_f[2], nat_f[3], nat_f[4], nat_f[5], nat_f[6], nat_f[7]);
}
static u32 call_native(const u32 *a, const f32 *f) {
    memcpy(nat_a, a, sizeof nat_a); memcpy(nat_f, f, sizeof nat_f);
    nat_ret = 0xDEADDEADu;
    getcontext(&uc_nat);
    uc_nat.uc_stack.ss_sp = nat_stack; uc_nat.uc_stack.ss_size = sizeof nat_stack; uc_nat.uc_link = &uc_main;
    makecontext(&uc_nat, nat_tramp, 0);
    swapcontext(&uc_main, &uc_nat);
    return nat_ret;
}

static u8 s0[NR][0x2000], s1[NR][0x2000];
static void snap(u8 (*s)[0x2000]) { for (u32 i = 0; i < NR; i++) memcpy(s[i], (void *)(uintptr_t)rng[i][0], rng[i][1]); }
static void put(u8 (*s)[0x2000]) { for (u32 i = 0; i < NR; i++) memcpy((void *)(uintptr_t)rng[i][0], s[i], rng[i][1]); }
static long fails, cases, calls, traps, samples;
static u32 trans_call(const u32 *a, const f32 *f) {
    if (setjmp(jb)) return 0xDEADDEADu;
    return func_00543FF0(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], f[0], f[1], f[2], f[3], f[4], f[5], f[6], f[7]);
}
static void run(u32 seed, const u32 *a, const f32 *f) {
    snap(s0);
    u32 r[2];
    for (int p = 0; p < 2; p++) {
        put(s0);
        pass_ = p; nlg[p] = 0; ps = seed * 0x2545F4914F6CDD1Dull + 11; h_sp = 0;
        r[p] = p ? call_native(a, f) : trans_call(a, f);
        if (!p) snap(s1);
    }
    for (u32 k = 0; k < nlg[0]; k++) samples += lg[0][k][0] >= 22 && lg[0][k][0] <= 25;
    cases++; calls += nlg[0]; traps += r[0] == 0xDEADDEADu;
    int dm = 0; u32 at = 0, x0 = 0, x1 = 0;
    for (u32 i = 0; i < NR && !dm; i++)
        for (u32 k = 0; k < rng[i][1]; k += 4)
            if (memcmp(s1[i] + k, (void *)(uintptr_t)(rng[i][0] + k), 4)) {
                dm = 1; at = rng[i][0] + k; memcpy(&x0, s1[i] + k, 4); x1 = M32(at); break;
            }
    const int dl = nlg[0] != nlg[1] || memcmp(lg[0], lg[1], sizeof lg[0][0] * nlg[0]);
    if ((dm || dl || r[0] != r[1]) && fails++ < 12) {
        printf("test_hkasample: MISMATCH seed %u: memory %d, calls %u / %u%s, v0 %08x / %08x\n", seed, dm, nlg[0], nlg[1],
               dl ? " (differ)" : "", r[0], r[1]);
        if (dm) printf("  first difference at %08x: %08x / %08x\n", at, x0, x1);
        for (u32 k = 0; dl && k < nlg[0] && k < nlg[1]; k++)
            if (memcmp(lg[0][k], lg[1][k], sizeof lg[0][k])) {
                printf("  call %u: %x %08x %08x %08x %08x %08x %08x %08x / %x %08x %08x %08x %08x %08x %08x %08x\n", k,
                       lg[0][k][0], lg[0][k][1], lg[0][k][2], lg[0][k][3], lg[0][k][4], lg[0][k][5], lg[0][k][6],
                       lg[0][k][7], lg[1][k][0], lg[1][k][1], lg[1][k][2], lg[1][k][3], lg[1][k][4], lg[1][k][5],
                       lg[1][k][6], lg[1][k][7]);
                break;
            }
    }
}
static void fill(u32 *a, f32 *f) {
    for (u32 i = 0; i < NR; i++) for (u32 k = 0; k < rng[i][1]; k += 4) M32(rng[i][0] + k) = frw(rnd());
    const u32 nb = rnd() % 8 == 0 ? 0 : rnd() % 25;
    M32(0x00872F58u) = ALLOC; M32(0x00872F68u) = MON;
    M32(CS + 0x10) = CA; M32(CS + 0x14) = rnd() % 7; M32(CS + 0x1C) = RH;
    M32(CS + 0x20) = rnd() % 4 == 0 ? frw(rnd()) : frw(rnd()) & 0x7FFFFFFFu;
    M32(RH + 0x14) = REF;
    for (u32 i = 0; i < 6; i++) {
        M32(CA + 4 * i) = CTL + 0x80 * (rnd() % 6);
        const u32 c = CTL + 0x80 * i, b = BND + 0x40 * i;
        M32(c + 0xC) = rnd() % 6 == 0 ? 0 : rnd() % 6 == 0 ? 0x3F800000u : frw(rnd()) & (rnd() % 8 ? 0x7FFFFFFFu : 0xFFFFFFFFu);
        M32(c + 0x2C) = rnd() % 8 == 0 ? 0x34000000u : rnd() % 8 == 0 ? 0x33FFFFFFu : frw(rnd()) & 0x7FFFFFFFu;
        M32(c + 0x10) = rnd();
        M32(c + 0x1C) = rnd() % 8 == 0 ? 0 : b;
        M32(b) = ANIM + 0x40 * (rnd() % 3); M32(b + 4) = rnd();
        M8(b + 0xC) = rnd() % 8 == 0 ? (rnd() % 2 ? 2 : 0xFF) : rnd() % 2;
    }
    for (u32 j = 0; j < 3; j++) { M32(ANIM + 0x40 * j) = j == 2 ? VTB : VTA; M32(ANIM + 0x40 * j + 0x10) = rnd() % 13; }
    M32(VTA + 0x14) = 0x00F00014u; M32(VTA + 0x18) = 0x00F00018u;
    M32(VTB + 0x14) = 0x00F00114u; M32(VTB + 0x18) = 0x00F00118u;
    M32(ALLOC) = VTAL; M32(VTAL + 0x1C) = 0x00F0001Cu; M32(VTAL + 0x20) = 0x00F00020u;
    const u32 cur = ARENA + (rnd() % 16) * 16, wsz = (nb * 4 + 16) & ~15u;
    M32(ALLOC + 0xC) = cur;
    M32(ALLOC + 0x18) = rnd() % 4 ? cur + 0xC00 : cur + rnd() % 0x300;
    const u32 l = rnd() % 3; M32(ALLOC + 0x14) = l == 0 ? cur : l == 1 ? cur + wsz : rnd();
    M32(MON + 4) = MBUF; M32(MON + 0xC) = rnd() % 32 == 0 ? MBUF + 0x80 : MBUF - 4 * (rnd() % 2);
    for (int i = 0; i < 8; i++) { a[i] = rnd(); f[i] = bf(frw(rnd())); }
    a[0] = CS; a[1] = POSE; a[2] = nb; a[4] = rnd() % 2 ? rnd() & ~0xFFu : rnd();
}
int main(void) {
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0)
        != (void *)(uintptr_t)WLO) { printf("test_hkasample: cannot map the PS2 window\n"); return 2; }
    if ((uintptr_t)nat_stack >> 32 || (uintptr_t)h_stack >> 32) { printf("test_hkasample: stack above 4 GiB\n"); return 2; }
    for (u32 seed = 1; seed <= 200000; seed++) {
        rs = seed * 0x9E3779B97F4A7C15ull + 5;
        u32 a[8]; f32 f[8];
        fill(a, f);
        run(seed, a, f);
    }
    printf("test_hkasample: 00543FF0 %ld cases (%ld callee calls, %ld samples, %ld trapped), %s (%ld mismatches%s)\n",
           cases, calls, samples, traps, fails || lost ? "FAIL" : "PASS", fails, lost ? ", call log overflow" : "");
    return fails != 0 || lost;
}
