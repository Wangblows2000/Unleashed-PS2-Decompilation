/* Host semantics test for the mwret eediv pass (tests/audit/eediv/run.py builds it):
 *   plug  = the plugin's own GIMPLE for sem.cpp, converted to C (sem_host.c, gimple2c.py)
 *   mips  = the dc_ee_divf / dc_ee_rsqrtf prelude tools/mips2c.py emits (prelude.h, extracted verbatim)
 *   ref   = the EE rules written out independently (PCSX2 pcsx2/FPU.cpp DIV_S / RSQRT_S / SQRT_S, docs/ABI_AUDIT.md 8)
 * plug == mips bit-exactly for every input (incl. inf/NaN/denormals) in four FPU modes; plug == ref for finite inputs
 * with DAZ/FTZ on (mirrors SH-4 FPSCR.DN = 1, the setting src/main.c uses). */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <fenv.h>
#include <xmmintrin.h>
#include "prelude.h"
#include "sem_host.c"

#define S 0x80000000u
#define FMAX 0x7F7FFFFFu
#define EXP 0x7F800000u
static uint32_t U(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float F(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static uint32_t ref_div(uint32_t a, uint32_t b) {
    if (!(b & EXP)) return ((a ^ b) & S) | FMAX;
    uint32_t q = U(F(a) / F(b));
    return (q & EXP) == EXP ? (q & S) | FMAX : q;
}
static uint32_t ref_rsq(uint32_t a, uint32_t x) {
    if (!(x & EXP)) return (a & S) | FMAX;
    uint32_t q = U(F(a) / sqrtf(fabsf(F(x))));
    return (q & EXP) == EXP ? (q & S) | FMAX : q;
}
static uint32_t ref_sqrt(uint32_t x) { return (x & EXP) ? U(sqrtf(fabsf(F(x)))) : 0u; }
static int finite_(uint32_t u) { return (u & EXP) != EXP; }

static const uint32_t SPEC[] = {0, S, 1, S | 1, 0x007FFFFF, 0x807FFFFF, 0x00800000, 0x80800000, 0x3F800000, 0xBF800000,
    0x40000000, 0x3F000000, 0x40400000, 0xC0800000, 0x7F7FFFFF, 0xFF7FFFFF, 0x7F000000, 0x00FFFFFF, 0x0DA24260, 0x72000000,
    0x7F800000, 0xFF800000, 0x7FC00000, 0xFFC00000, 0x7F800001};
#define NSPEC (sizeof SPEC / sizeof SPEC[0])
static uint64_t rs = 0x9E3779B97F4A7C15ull;
static uint32_t rnd(void) {
    rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17;
    uint32_t u = (uint32_t)rs;
    switch ((rs >> 40) & 7) {   /* bias towards the interesting exponents */
    case 0: return u & 0x807FFFFFu;                              /* zero / denormal */
    case 1: return (u & 0x807FFFFFu) | 0x7F000000u;              /* huge: overflow candidates */
    case 2: return (u & 0x807FFFFFu) | 0x00800000u;              /* tiny normal: underflow candidates */
    default: return u;
    }
}
static unsigned fails;
static void chk(const char *what, const char *mode, uint32_t a, uint32_t b, uint32_t got, uint32_t want) {
    if (got == want) return;
    if (fails++ < 20) printf("FAIL %s [%s] a=%08x b=%08x got=%08x want=%08x\n", what, mode, a, b, got, want);
}
static void run_mode(const char *mode, int rz, int daz) {
    fesetround(rz ? FE_TOWARDZERO : FE_TONEAREST);
    _mm_setcsr((_mm_getcsr() & ~0x8040u) | (daz ? 0x8040u : 0));   /* FTZ | DAZ */
    unsigned n = 0, before = fails;
    for (unsigned k = 0; k < NSPEC * NSPEC + (1u << 21); k++, n++) {
        uint32_t a = k < NSPEC * NSPEC ? SPEC[k / NSPEC] : rnd(), b = k < NSPEC * NSPEC ? SPEC[k % NSPEC] : rnd();
        uint32_t c = rnd();
        uint32_t pd = U(sem_div(F(a), F(b))), pr = U(sem_rsq(F(a), F(b))), ps = U(sem_sqrt(F(b)));
        chk("div plug==mips", mode, a, b, pd, U(dc_ee_divf(F(a), F(b))));
        chk("rsqrt plug==mips", mode, a, b, pr, U(dc_ee_rsqrtf(F(a), F(b))));
        chk("sqrt plug==sqrtf(fabsf)", mode, b, 0, ps, U(sqrtf(fabsf(F(b)))));
        chk("assign==div", mode, a, b, U(sem_assign(F(a), F(b))), pd);
        chk("nest==div(a,div(b,c))", mode, a, b, U(sem_nest(F(a), F(b), F(c))), U(sem_div(F(a), sem_div(F(b), F(c)))));
        chk("czero", mode, a, 0, U(sem_czero(F(a))), (a & S) | FMAX);
        if (finite_(a)) chk("cdiv untouched", mode, a, 4, U(sem_cdiv(F(a))), U(F(a) / 4.0f));
        if (daz && finite_(a) && finite_(b)) {
            chk("div==EE ref", mode, a, b, pd, ref_div(a, b));
            chk("rsqrt==EE ref", mode, a, b, pr, ref_rsq(a, b));
            chk("sqrt==EE ref", mode, b, 0, ps, ref_sqrt(b));
        }
    }
    static const int I[] = {0, 1, -1, 3, -7, 1 << 30, -2147483647 - 1, 2147483647, 16777217};
    for (unsigned k = 0; k < sizeof I / sizeof I[0]; k++) {
        chk("inv(i) (0xD9040 shape)", mode, (uint32_t)I[k], 0, U(sem_inv(I[k])), U(dc_ee_divf(1.0f, (float)I[k])));
        for (unsigned j = 0; j < NSPEC; j++) {
            int cnt = I[k]; uint32_t r = U(sem_side(&cnt, F(SPEC[j])));
            chk("side: operand evaluated once", mode, (uint32_t)I[k], SPEC[j], (uint32_t)(cnt - I[k]), 1u);
            chk("side: value", mode, (uint32_t)I[k], SPEC[j], r, U(dc_ee_divf((float)(int)((unsigned)I[k] + 1u), F(SPEC[j]))));
        }
    }
    printf("EEDIV-HOST mode %-10s %u vectors, %u failures\n", mode, n, fails - before);
}
int main(void) {
    run_mode("RZ+DAZ", 1, 1); run_mode("RN+DAZ", 0, 1); run_mode("RZ", 1, 0); run_mode("RN", 0, 0);
    fesetround(FE_TONEAREST); _mm_setcsr(_mm_getcsr() & ~0x8040u);
    chk("double untouched (IEEE inf)", "-", 0, 0, isinf(sem_ddiv(1.0, 0.0)) ? 1u : 0u, 1u);
    chk("0xD9040: 1/(float)0 = +Fmax", "-", 0, 0, U(sem_inv(0)), FMAX);
    chk("-1/0 = -Fmax", "-", 0, 0, U(sem_div(-1.0f, 0.0f)), S | FMAX);
    chk("1/-0 = -Fmax", "-", 0, 0, U(sem_div(1.0f, -0.0f)), S | FMAX);
    chk("-0/-0 = +Fmax", "-", 0, 0, U(sem_div(-0.0f, -0.0f)), FMAX);
    chk("rsqrt(-1, -0) = -Fmax", "-", 0, 0, U(sem_rsq(-1.0f, -0.0f)), S | FMAX);
    chk("rsqrt(1, -4) = 0.5", "-", 0, 0, U(sem_rsq(1.0f, -4.0f)), 0x3F000000u);
    chk("sqrt(-4) = 2", "-", 0, 0, U(sem_sqrt(-4.0f)), 0x40000000u);
    chk("Fmax/0.5 = +Fmax (RN overflow saturates)", "-", 0, 0, U(sem_div(F(FMAX), 0.5f)), FMAX);
    printf("EEDIV-HOST DONE %u failures\n", fails);
    return fails != 0;
}
