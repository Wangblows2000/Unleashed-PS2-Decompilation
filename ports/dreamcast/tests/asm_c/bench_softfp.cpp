/* SH-4 benchmark + on-target check of the soft-float replacements (tests/asm_c/sh4_bench_softfp.sh builds it with the
 * game's compile flags and boots it in flycast). Every routine and real game caller is called through the prototype
 * mips2c generates (sig_ref.h / sig_new.h, force-included): ref_ = the original fp-bit code translated, new_ =
 * src/game/asm_c/softfp_*.cpp. Times 256-operand sweeps (ns per call) and checks new_ == ref_ bit for bit on-target. */
#include <kos.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
typedef uint32_t u32; typedef int32_t s32; typedef uint64_t u64; typedef int64_t s64; typedef uint8_t u8; typedef float f32;
extern "C" {
volatile u32 dc_trace[32]; volatile u32 dc_trace_i; volatile u32 dc_mips_argsp; u32 dc_ee_sa;
void mips_bad_jump(const char *fn, u32 t) { printf("bad jump %s %08lx\n", fn, (unsigned long)t); }
void mips_trap_insn(const char *i, const char *fn) { printf("trap %s %s\n", i, fn); }
void dc_mips_cache_line(u32) {}
static u32 rec[3];   /* tail callee of func_006D9010 */
u32 func_006D9F80(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { rec[0] = a0; rec[1] = a1; rec[2] = a2; return 0; }
/* the double func_006D9010 loads from PS2 data 0x00837BD0 (sh4_bench_softfp.sh points the load here; value from PSDATA) */
u64 k837bd0 = K837;
}
#define LO(x) ((u32)(x))
#define HI(x) ((u32)((x) >> 32))
static u64 A[256], B[256], L[256]; static u32 I[256], F[256], S0[256];
static u64 rs = 0x9E3779B97F4A7C15ull;
static u64 rnd() { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static u64 U(double d) { u64 u; memcpy(&u, &d, 8); return u; }
static u32 FU(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static f32 UF(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static volatile u64 sink;
static u8 obj[0x500] __attribute__((aligned(16)));
static inline u32 c3CF(int side, int i) {   /* obj[0x1E8] = min-like update with |f| (extendsfdf2, fabs, truncdfsf2) */
    u32 o = (u32)(uintptr_t)obj; memcpy(obj + 0x1A4, &F[i], 4); memcpy(obj + 0x1E8, &S0[i], 4); u32 s1 = 0x3F000000; memcpy(obj + 0x1EC, &s1, 4); obj[0x1E4] = 0xAA;
    if (side) new_func_003CFDD0(o, 0, 0, 0, 0, 0, 0, 0); else ref_func_003CFDD0(o, 0, 0, 0, 0, 0, 0, 0);
    u32 r; memcpy(&r, obj + 0x1E8, 4); return r ^ obj[0x1E4];
}
static inline u32 c6D9(int side, int i) {
    u32 o = (u32)(uintptr_t)obj; memcpy(obj + 0x45C, &I[i], 4);
    if (side) new_func_006D9010(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); else ref_func_006D9010(o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return rec[1];
}
/* one expression per side; F(x) = ref_x or new_x, side = 0 / 1 */
#define OPS(X) \
    X(add,         F(func_00688A58)(LO(A[i]), HI(A[i]), LO(B[i]), HI(B[i]), 0, 0, 0, 0, 0, 0)) \
    X(sub,         F(func_00688AB0)(LO(A[i]), HI(A[i]), LO(B[i]), HI(B[i]), 0, 0, 0, 0, 0, 0)) \
    X(mul,         F(func_00688B18)(LO(A[i]), HI(A[i]), LO(B[i]), HI(B[i]), 0, 0, 0, 0, 0, 0)) \
    X(div,         F(func_00688D68)(LO(A[i]), HI(A[i]), LO(B[i]), HI(B[i]), 0, 0, 0, 0, 0, 0)) \
    X(cmp,         F(func_00688FB8)(LO(A[i]), HI(A[i]), LO(B[i]), HI(B[i]))) \
    X(floatsidf,   F(func_00689008)(I[i], 0, 0, 0, 0, 0, 0, 0)) \
    X(fixdfsi,     F(func_006890B8)(LO(A[i]), HI(A[i]))) \
    X(truncdfsf2,  FU(F(func_00689188)(LO(A[i]), HI(A[i]), 0, 0, 0, 0, 0, 0))) \
    X(extendsfdf2, F(func_00688688)(0, 0, 0, 0, 0, 0, 0, 0, UF(F[i]))) \
    X(floatdidf,   F(func_006863B0)(LO(L[i]), HI(L[i]), 0, 0, 0, 0, 0, 0, 0)) \
    X(caller_00539510, F(func_00539510)(I[i], 0, 0, 0, 0, 0, 0, 0)) \
    X(caller_005395E0, F(func_005395E0)(LO(A[i]), HI(A[i]), LO(B[i]), HI(B[i]))) \
    X(caller_006D9010, c6D9(side, i)) \
    X(caller_003CFDD0, c3CF(side, i))
static unsigned long tm(u64 (*f)(int), int reps) {
    uint64_t t0 = timer_ns_gettime64();
    for (int r = 0; r < reps; r++) for (int i = 0; i < 256; i++) sink += f(i);
    return (unsigned long)((timer_ns_gettime64() - t0) / (uint64_t)(reps * 256));
}
/* expanded once per side */
#define F(x) ref_##x
#define X(n, e) static u64 ref_##n(int i) { const int side = 0; (void)side; return (u64)(e); }
OPS(X)
#undef X
#undef F
#define F(x) new_##x
#define X(n, e) static u64 new_##n(int i) { const int side = 1; (void)side; return (u64)(e); }
OPS(X)
#undef X
#undef F
static u64 hw_add(int i) { double a, b; memcpy(&a, &A[i], 8); memcpy(&b, &B[i], 8); return U(a + b); }
int main(void) {
    /* the game's FPSCR (src/main.c): RM = round toward zero, DN = 1 -- the replacements' fast path runs under it */
    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));
    printf("BENCH FPSCR %08lx\n", (unsigned long)__builtin_sh_get_fpscr());
    for (int i = 0; i < 256; i++) {   /* game-like magnitudes: |x| in [1e-3, 1e4], mixed signs */
        double a = (double)(s32)(rnd() % 20000000 - 10000000) / 1000.0, b = (double)(s32)(rnd() % 2000000 - 1000000) / 997.0;
        if (b == 0) b = 0.5;
        A[i] = U(a); B[i] = U(b);
        I[i] = (u32)(s32)(rnd() % 200001 - 100000);
        F[i] = FU((f32)((double)(s32)(rnd() % 2000000 - 1000000) / 1000.0));
        S0[i] = FU((f32)((double)(rnd() % 100000) / 1000.0));
        s64 l = (s64)(rnd() >> (i & 31)); L[i] = (u64)((i & 1) ? -l : l);
    }
    static u32 argarea[64]; dc_mips_argsp = (u32)(uintptr_t)argarea;
    struct { const char *n; u64 (*r)(int); u64 (*w)(int); int rr; } ops[] = {
#define X(n, e) {#n, ref_##n, new_##n, 8},
        OPS(X)
#undef X
    };
    int bad = 0, tot = 0;
    for (auto &o : ops) for (int i = 0; i < 256; i++) {
        u64 r = o.r(i), w = o.w(i); tot++;
        if (r != w && bad++ < 8) printf("BENCH MISMATCH %s #%d: ref %08lx%08lx new %08lx%08lx\n", o.n, i, (unsigned long)HI(r), (unsigned long)LO(r), (unsigned long)HI(w), (unsigned long)LO(w));
    }
    printf("BENCH check: %d mismatches over %d on-target operations\n", bad, tot);
    for (auto &o : ops) {
        unsigned long tr = tm(o.r, o.rr), tw = tm(o.w, 40);
        printf("BENCH %s: original (translated) %lu ns, replacement %lu ns, x%lu.%lu\n", o.n, tr, tw, tw ? tr / tw : 0, tw ? (tr * 10 / tw) % 10 : 0);
    }
    printf("BENCH bare FPU add (no exactness logic) %lu ns\n", tm(hw_add, 40));
    printf("UNLEASHED-DC: exit\n");
    return 0;
}
