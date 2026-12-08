/* Differential test: src/game/asm_c/softfp_*.cpp replacements (new_) vs the mips2c translation of the original PS2 fp-bit
 * code (ref_), through the generated prototypes (sig_ref.h / sig_new.h, force-included by run_softfp.sh), plus real
 * game callers translated from the binary and linked against each side, and the tree translator's output for f0
 * returns (tree_). Operands: random bit patterns, random normals, close exponents (cancellation / rounding ties),
 * underflow and overflow boundaries, game-like decimals, and the special values crossed with each other. Translated
 * code dereferences 32-bit addresses, so the test runs on a MAP_32BIT stack like tests/asm_c/test_sq_asm_c.cpp. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/mman.h>
#include <fenv.h>
typedef uint8_t u8; typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64; typedef float f32;

extern "C" {
volatile u32 dc_trace[32]; volatile u32 dc_trace_i; volatile u32 dc_mips_argsp; u32 dc_ee_sa;
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08x\n", fn, t); exit(2); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s in %s\n", i, fn); exit(2); }
void dc_mips_cache_line(u32) {}
/* tail callee of func_006D9010: records its arguments */
static u32 rec[3];
u32 func_006D9F80(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    rec[0] = a0; rec[1] = a1; rec[2] = a2; return 0;
}
}

static u64 rs = 0x9E3779B97F4A7C15ull;
static u64 rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static double D(u64 u) { double d; memcpy(&d, &u, 8); return d; }
static u64 U(double d) { u64 u; memcpy(&u, &d, 8); return u; }
static u32 FU(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 UF(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static u32 bitsof(f32 f) { return FU(f); }   /* tree_ return: f32 (float-return aware translator) or u32 */
static u32 bitsof(u32 u) { return u; }
static const char *rm_name() { const char *r = getenv("SOFTFP_RM"); return r && !strcmp(r, "rz") ? "toward zero" : "nearest"; }
static int normal(u64 x) { u32 e = (u32)(x >> 52) & 0x7FF; return e && e != 0x7FF; }
static u64 mk(u32 sign, u32 e, u64 m) { return ((u64)sign << 63) | ((u64)(e & 0x7FF) << 52) | (m & 0xFFFFFFFFFFFFFull); }
#define LO(x) ((u32)(x))
#define HI(x) ((u32)((x) >> 32))

static const u64 SPECIAL[] = {
    0, 1ull << 63, 1, 0x000FFFFFFFFFFFFFull, 0x8000000000000001ull, 0x0010000000000000ull, 0x8010000000000000ull,
    0x7FEFFFFFFFFFFFFFull, 0xFFEFFFFFFFFFFFFFull, 0x7FF0000000000000ull, 0xFFF0000000000000ull, 0x7FF8000000000000ull,
    0x7FF0000000000001ull, 0xFFF8000000000001ull, 0x3FF0000000000000ull, 0xBFF0000000000000ull, 0x3FE0000000000000ull,
    0x3FF0000000000001ull, 0x3CA0000000000000ull, 0x3CB0000000000000ull, 0x4330000000000000ull, 0x4030999999999999ull,
    0x0020000000000000ull, 0x001FFFFFFFFFFFFFull, 0x3FFFFFFFFFFFFFFFull, 0x4000000000000000ull, 0x7FE0000000000000ull,
    0x41DFFFFFFFC00000ull, 0x41E0000000000000ull, 0xC1E0000000000000ull, 0xC1E0000000200000ull, 0x47EFFFFFE0000000ull,
    0x47F0000000000000ull, 0x4800000000000000ull, 0x380FFFFFFFFFFFFFull, 0x3810000000000000ull, 0x36A0000000000000ull};
enum { NSPECIAL = sizeof SPECIAL / sizeof *SPECIAL };

static long n_bad, n_fast, n_tot, n_unary;
static char bad_op[32][24]; static long bad_n[32];
static void badop(const char *line) {   /* count per operation; print the first 3 of each */
    char op[24] = "?"; sscanf(line, "MISMATCH %23s", op);
    if (!strcmp(op, "caller")) sscanf(line, "MISMATCH caller %23s", op);
    int k = 0; while (k < 31 && bad_op[k][0] && strcmp(bad_op[k], op)) k++;
    if (!bad_op[k][0]) strcpy(bad_op[k], op);
    if (bad_n[k]++ < 3) fputs(line, stdout);
    n_bad++;
}
#define BAD(...) do { char b_[256]; snprintf(b_, sizeof b_, __VA_ARGS__); badop(b_); } while (0)

static void pair(u64 a, u64 b) {
    u32 al = LO(a), ah = HI(a), bl = LO(b), bh = HI(b);
    u64 r, n;
    r = ref_func_00688A58(al, ah, bl, bh, 0, 0, 0, 0, 0, 0); n = new_func_00688A58(al, ah, bl, bh, 0, 0, 0, 0, 0, 0);
    if (r != n) BAD("MISMATCH add %016llx %016llx: ref %016llx new %016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)r, (unsigned long long)n);
    if (normal(a) && normal(b) && normal(U(D(a) + D(b)))) n_fast++;
    r = ref_func_00688AB0(al, ah, bl, bh, 0, 0, 0, 0, 0, 0); n = new_func_00688AB0(al, ah, bl, bh, 0, 0, 0, 0, 0, 0);
    if (r != n) BAD("MISMATCH sub %016llx %016llx: ref %016llx new %016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)r, (unsigned long long)n);
    if (normal(a) && normal(b) && normal(U(D(a) - D(b)))) n_fast++;
    r = ref_func_00688B18(al, ah, bl, bh, 0, 0, 0, 0, 0, 0); n = new_func_00688B18(al, ah, bl, bh, 0, 0, 0, 0, 0, 0);
    if (r != n) BAD("MISMATCH mul %016llx %016llx: ref %016llx new %016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)r, (unsigned long long)n);
    if (normal(a) && normal(b) && normal(U(D(a) * D(b)))) n_fast++;
    r = ref_func_00688D68(al, ah, bl, bh, 0, 0, 0, 0, 0, 0); n = new_func_00688D68(al, ah, bl, bh, 0, 0, 0, 0, 0, 0);
    if (r != n) BAD("MISMATCH div %016llx %016llx: ref %016llx new %016llx\n", (unsigned long long)a, (unsigned long long)b, (unsigned long long)r, (unsigned long long)n);
    if (normal(a) && normal(b) && normal(U(D(a) / D(b)))) n_fast++;
    u32 cr = ref_func_00688FB8(al, ah, bl, bh), cn = new_func_00688FB8(al, ah, bl, bh);
    if (cr != cn) BAD("MISMATCH cmp %016llx %016llx: ref %d new %d\n", (unsigned long long)a, (unsigned long long)b, (s32)cr, (s32)cn);
    /* real caller: func_005395E0(x, y) = compare(x, y) > 0 */
    u32 qr = ref_func_005395E0(al, ah, bl, bh), qn = new_func_005395E0(al, ah, bl, bh);
    if (qr != qn) BAD("MISMATCH caller 005395E0 %016llx %016llx: ref %u new %u\n", (unsigned long long)a, (unsigned long long)b, qr, qn);
    n_tot += 6;
}

static void unary(u64 a) {   /* double -> float / int */
    u32 al = LO(a), ah = HI(a);
    u32 r = ref_func_006890B8(al, ah), n = new_func_006890B8(al, ah);
    if (r != n) BAD("MISMATCH fixdfsi %016llx: ref %08x new %08x\n", (unsigned long long)a, r, n);
    u32 fr = FU(ref_func_00689188(al, ah, 0, 0, 0, 0, 0, 0)), fn = FU(new_func_00689188(al, ah, 0, 0, 0, 0, 0, 0));
    if (fr != fn) BAD("MISMATCH truncdfsf2 %016llx: ref %08x new %08x\n", (unsigned long long)a, fr, fn);
    n_tot += 2; n_unary += 2;
}
static void unary_ll(u64 x) {   /* long long -> double */
    u64 r = ref_func_006863B0(LO(x), HI(x), 0, 0, 0, 0, 0, 0, 0), n = new_func_006863B0(LO(x), HI(x), 0, 0, 0, 0, 0, 0, 0);
    if (r != n) BAD("MISMATCH floatdidf %016llx: ref %016llx new %016llx\n", (unsigned long long)x, (unsigned long long)r, (unsigned long long)n);
    n_tot++; n_unary++;
}
static void unary_i(u32 v) {   /* int -> double, real callers 00539510 and 006D9010 */
    u64 r = ref_func_00689008(v, 0, 0, 0, 0, 0, 0, 0), n = new_func_00689008(v, 0, 0, 0, 0, 0, 0, 0);
    if (r != n) BAD("MISMATCH floatsidf %d\n", (s32)v);
    r = ref_func_00539510(v, 0, 0, 0, 0, 0, 0, 0); n = new_func_00539510(v, 0, 0, 0, 0, 0, 0, 0);
    if (r != n || D(r) != (double)v) BAD("MISMATCH caller 00539510 %u: ref %016llx new %016llx\n", v, (unsigned long long)r, (unsigned long long)n);
    n_tot += 2; n_unary += 2;
}
static u8 *obj;   /* 32-bit addressable game object for the real callers */
static void caller_6D9010(s32 v) {
    u32 o = (u32)(uintptr_t)obj; memcpy(obj + 0x45C, &v, 4);
    ref_func_006D9010(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); u32 r = rec[1];
    new_func_006D9010(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); u32 n = rec[1];
    if (r != n || rec[0] != o || rec[2] != (u32)v) BAD("MISMATCH caller 006D9010 %d: ref %08x new %08x\n", v, r, n);
    n_tot++;
}
static long tree_bad, tree_tot;
static void caller_3CFDD0(u32 f, u32 s0, u32 s1) {   /* obj[0x1E8] = min-like update with |f| (extendsfdf2, fabs, truncdfsf2) */
    u32 o = (u32)(uintptr_t)obj, out[3][2];
    for (int k = 0; k < 3; k++) {
        memcpy(obj + 0x1A4, &f, 4); memcpy(obj + 0x1E8, &s0, 4); memcpy(obj + 0x1EC, &s1, 4); obj[0x1E4] = 0xAA;
        if (k == 0) ref_func_003CFDD0(o, 0, 0, 0, 0, 0, 0, 0);
        else if (k == 1) new_func_003CFDD0(o, 0, 0, 0, 0, 0, 0, 0);
        else tree_func_003CFDD0(o, 0, 0, 0, 0, 0, 0, 0);
        memcpy(&out[k][0], obj + 0x1E8, 4); out[k][1] = obj[0x1E4];
    }
    if (out[0][0] != out[1][0] || out[0][1] != out[1][1])
        BAD("MISMATCH caller 003CFDD0 f %08x: ref %08x/%u new %08x/%u\n", f, out[0][0], out[0][1], out[1][0], out[1][1]);
    tree_tot++; if (out[2][0] != out[0][0] || out[2][1] != out[0][1]) tree_bad++;
    n_tot++;
}

static void *run(void *arg) {
    long N = *(long *)arg;
    /* SOFTFP_RM=rz: the game's FPSCR (src/main.c sets RM = round toward zero, EE semantics, before any thread): the
     * replacements' FPU fast path must stay exact under it. Per thread (MXCSR), so set here. */
    const char *rm = getenv("SOFTFP_RM");
    if (rm && !strcmp(rm, "rz") && fesetround(FE_TOWARDZERO)) { printf("fesetround failed\n"); exit(2); }
    static u32 argarea[64]; dc_mips_argsp = (u32)(uintptr_t)argarea;   /* incoming stack-arg area for 006D9010 */
    for (int i = 0; i < NSPECIAL; i++) for (int j = 0; j < NSPECIAL; j++) pair(SPECIAL[i], SPECIAL[j]);
    for (long i = 0; i < N; i++) {
        u64 a, b, m = rnd();
        switch (i % 7) {
        case 0: a = rnd(); b = rnd(); break;                                              /* any bits */
        case 1: a = mk(m & 1, 1 + rnd() % 2046, rnd()); b = mk(m >> 1 & 1, 1 + rnd() % 2046, rnd()); break;
        case 2: { u32 e = 1 + rnd() % 2046; a = mk(m & 1, e, rnd()); b = mk(m >> 1 & 1, e + (u32)(rnd() % 5) - 2, rnd()); break; }
        case 3: { u64 x = mk(0, 1 + rnd() % 2046, rnd()); a = x; b = mk(1, (u32)(x >> 52), (x ^ (rnd() & 0xF)) & 0xFFFFFFFFFFFFFull); break; }
        case 4: a = mk(m & 1, 1 + rnd() % 64, rnd()); b = mk(m >> 1 & 1, 960 + rnd() % 128, rnd()); break;   /* underflow edge */
        case 5: a = mk(m & 1, 1980 + rnd() % 66, rnd()); b = mk(m >> 1 & 1, 1000 + rnd() % 60, rnd()); break; /* overflow edge */
        default: a = U((double)(s32)(rnd() % 2001 - 1000) / (double)(1 + rnd() % 100)); b = U((double)(s32)(rnd() % 200 - 100) * 0.1); break;
        }
        if (m & 0x100) { u64 t = a; a = b; b = t; }
        if ((m & 0xE00) == 0xE00) b = SPECIAL[rnd() % NSPECIAL];
        pair(a, b);
    }
    /* double -> float / int: specials, every exponent, float and int boundaries, random */
    for (int i = 0; i < NSPECIAL; i++) unary(SPECIAL[i]);
    for (u32 e = 0; e < 2048; e++) for (int k = 0; k < 64; k++) unary(mk(k & 1, e, k < 4 ? (k < 2 ? 0 : 0xFFFFFFFFFFFFFull) : rnd()));
    for (long i = 0; i < N; i++) {
        u64 a = i % 3 == 0 ? rnd() : i % 3 == 1 ? mk(rnd() & 1, 1023 - 140 + rnd() % 300, rnd())
                                                : U((double)(s32)rnd() + (double)(rnd() % 1000) / 1000.0);
        unary(a);
    }
    /* long long -> double */
    static const u64 L[] = {0, 1, ~0ull, 0x8000000000000000ull, 0x7FFFFFFFFFFFFFFFull, 1ull << 53, (1ull << 53) + 1, (1ull << 53) - 1,
                            0ull - (1ull << 53) - 1, 0xFFFFFFFFull, 0x100000000ull, 0xFFFFFFFF00000000ull, 0x80000000ull};
    for (u64 v : L) unary_ll(v);
    for (long i = 0; i < N; i++) { u64 v = rnd() >> (rnd() % 64); unary_ll(i & 1 ? 0 - v : v); }
    /* int -> double (floatsidf; real caller 00539510) */
    static const s32 I[] = {0, 1, -1, 2, 0x7FFFFFFF, (s32)0x80000000, 0x40000000, -0x40000000, 16777217, 1000000};
    for (s32 v : I) unary_i((u32)v);
    for (long i = 0; i < N; i++) unary_i((u32)rnd());
    /* float -> double: every exponent with edge and random mantissas, then random bits */
    for (u32 e = 0; e < 256; e++) for (int k = 0; k < 256; k++) {
        u32 x = (k & 1) << 31 | e << 23 | (k < 4 ? (k < 2 ? 0 : 0x7FFFFF) : (u32)rnd() & 0x7FFFFF);
        u64 r = ref_func_00688688(0, 0, 0, 0, 0, 0, 0, 0, UF(x)), n = new_func_00688688(0, 0, 0, 0, 0, 0, 0, 0, UF(x));
        if (r != n) BAD("MISMATCH extendsfdf2 %08x: ref %016llx new %016llx\n", x, (unsigned long long)r, (unsigned long long)n);
        n_tot++; n_unary++;
    }
    for (long i = 0; i < N; i++) {
        u32 x = (u32)rnd();
        u64 r = ref_func_00688688(0, 0, 0, 0, 0, 0, 0, 0, UF(x)), n = new_func_00688688(0, 0, 0, 0, 0, 0, 0, 0, UF(x));
        if (r != n) BAD("MISMATCH extendsfdf2 %08x: ref %016llx new %016llx\n", x, (unsigned long long)r, (unsigned long long)n);
        n_tot++; n_unary++;
    }
    /* real callers with object state */
    static const s32 V[] = {0, 1, -1, 100, -100, 0x7FFFFFFF, (s32)0x80000000, 12345678};
    for (s32 v : V) caller_6D9010(v);
    for (long i = 0; i < N / 16; i++) caller_6D9010((s32)rnd());
    for (long i = 0; i < N / 16; i++) {
        u32 f = (u32)rnd(), s0 = (u32)rnd() >> 1 & 0x47FFFFFF, s1 = (u32)rnd() >> 1 & 0x47FFFFFF;   /* finite sums */
        if (i % 4 == 0) f = (f & 0x807FFFFF) | ((1 + (u32)rnd() % 254) << 23);
        caller_3CFDD0(f, s0, s1);
    }
    /* the tree translator (tools/mips2c.py) on __truncdfsf2 itself; its definition is u32 (f0 dropped) or f32 */
    for (int i = 0; i < 1000; i++) {
        u64 a = U((double)(s32)rnd() / 1024.0);
        tree_tot++; if (FU(ref_func_00689188(LO(a), HI(a), 0, 0, 0, 0, 0, 0)) != bitsof(tree_func_00689188(LO(a), HI(a), 0, 0, 0, 0, 0, 0))) tree_bad++;
    }
    return 0;
}

int main(int argc, char **argv) {
    long N = argc > 1 ? atol(argv[1]) : 2000000;
    /* fp-bit returns pointers to static fp_numbers in PS2 data (e.g. the NaN for inf - inf at 0x0082E7C8), 006D9010
     * reads a constant at 0x00837BD0: map the PS2 data window [0x600000, 0x9A6980) from PSDATA.BIN at its original
     * address, as dc_psmem.c does on the DC */
    const char *pd = argc > 2 ? argv[2] : "build/psdata.bin";   /* raw window (the disc copy is DCZ1) */
    void *win = mmap((void *)0x600000, 0x3A7000, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    FILE *f = fopen(pd, "rb");
    if (win == MAP_FAILED || !f || fread(win, 1, 0x3A6980, f) != 0x3A6980) { printf("cannot map %s\n", pd); return 1; }
    fclose(f);
    size_t ss = 16 << 20;
    void *stk = mmap(0, ss, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    obj = (u8 *)mmap(0, 1 << 16, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_32BIT, -1, 0);
    if (stk == MAP_FAILED || obj == MAP_FAILED) { perror("mmap"); return 1; }
    pthread_attr_t at; pthread_attr_init(&at); pthread_attr_setstack(&at, stk, ss);
    pthread_t t; pthread_create(&t, &at, run, &N); pthread_join(t, 0);
    printf("softfp: rounding mode %s\n", rm_name());
    printf("softfp: %ld comparisons (%ld unary conversions), %ld mismatches; %.1f%% of add/sub/mul/div cases on the FPU fast path\n",
           n_tot, n_unary, n_bad, 100.0 * n_fast / (4.0 * (NSPECIAL * NSPECIAL + N)));
    for (int k = 0; k < 32 && bad_op[k][0]; k++) printf("  mismatches %-12s %ld\n", bad_op[k], bad_n[k]);
    printf("tree translator (tools/mips2c.py, generated callers 003CFDD0 + 00689188): %ld of %ld f0-return results differ from the original\n", tree_bad, tree_tot);
    return n_bad != 0;
}
