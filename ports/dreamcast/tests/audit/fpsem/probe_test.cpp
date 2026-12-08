// Host test of tools/audit/fpsem/fpsem_probe.h (docs/ABI_AUDIT.md section 17): a fake SH-4 context drives pre()/post()
// with hand-made operands and the result flycast would produce; the event table must hold exactly the expected events.
// Built and run by tests/audit/fpsem/run.py (g++ -frounding-math, like tools/audit/fpsem/build_flycast.sh).
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <xmmintrin.h>
#include "fpsem_probe.h"

struct Ctx {
    float xf[16], fr[16]; uint32_t r[16]; uint32_t gbr, pr, fpul, pc;
    struct { uint32_t T; } sr; struct { uint32_t full; } fpscr;
};
static Ctx c;
static int fails;
static float F(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
static uint32_t B(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static unsigned long long count(uint32_t pc, int k) {
    auto it = fpsem::tab.find((unsigned long long)pc << 8 | k); return it == fpsem::tab.end() ? 0 : it->second.n;
}
static void check(const char *name, bool ok) { printf("%s %s\n", ok ? "ok  " : "FAIL", name); if (!ok) fails++; }
static uint32_t PC = 0x8c010000;
// run one opcode: operands set in fr before, result written by `sim` (what the emulator computes)
template <class S> static uint32_t run(uint16_t op, S sim) {
    PC += 2; c.pc = PC + 2;
    fpsem::pre(&c, op); sim(); fpsem::post(&c, op); return PC;
}
static uint16_t OP(unsigned n, unsigned m, unsigned lo) { return 0xF000 | n << 8 | m << 4 | lo; }

int main() {
    _mm_setcsr(0x1F80u | (3u << 13) | (1u << 15));   // flycast under the port's FPSCR: RZ + FTZ
    c.fpscr.full = 0x00040001;                        // DN=1, RM=01
    // 1 plain add: no event
    c.fr[1] = 1.5f; c.fr[2] = 2.25f;
    uint32_t p = run(OP(1, 2, 0), [] { c.fr[1] = c.fr[1] + c.fr[2]; });
    check("fadd of normals: exec only", count(p, fpsem::EXEC) == 1 && count(p, fpsem::D_RND) == 0 && count(p, fpsem::EMU) == 0);
    // 2 NaN operand: SH-4 NaN, EE +Fmax + 1 = Fmax -> d_nan, opnd_nan
    c.fr[1] = F(0x7FF38A00); c.fr[2] = 1.0f;
    p = run(OP(1, 2, 0), [] { c.fr[1] = c.fr[1] + c.fr[2]; });
    check("fadd NaN-pattern + 1: d_nan (hw NaN, ee 0x7F7FFFFF), opnd_nan",
          count(p, fpsem::D_NAN) == 1 && count(p, fpsem::OPND_NAN) == 1 && fpsem::tab[(unsigned long long)p << 8 | fpsem::D_NAN].b == 0x7F7FFFFF);
    // 3 inf * 0: SH-4 NaN, EE Fmax * 0 = 0
    c.fr[3] = F(0x7F800000); c.fr[4] = 0.0f;
    p = run(OP(3, 4, 2), [] { c.fr[3] = c.fr[3] * c.fr[4]; });
    check("fmul inf * 0: d_nan (ee +0), opnd_inf, res_nan (a NaN made from non-NaN operands)",
          count(p, fpsem::D_NAN) == 1 && count(p, fpsem::OPND_INF) == 1 && count(p, fpsem::RES_NAN) == 1 && fpsem::tab[(unsigned long long)p << 8 | fpsem::D_NAN].b == 0);
    // 4 x / 0: d_div, div0
    c.fr[5] = -3.0f; c.fr[6] = 0.0f;
    p = run(OP(5, 6, 3), [] { c.fr[5] = c.fr[5] / c.fr[6]; });
    check("fdiv -3 / +0: d_div (hw -inf, ee 0xFF7FFFFF), div0", count(p, fpsem::D_DIV) == 1 && count(p, fpsem::DIV0) == 1 &&
          fpsem::tab[(unsigned long long)p << 8 | fpsem::D_DIV].a == 0xFF800000 && fpsem::tab[(unsigned long long)p << 8 | fpsem::D_DIV].b == 0xFF7FFFFF);
    // 5 overflow under RZ: Fmax on both -> no d_*
    c.fr[1] = F(0x7F7FFFFF); c.fr[2] = 2.0f;
    p = run(OP(1, 2, 2), [] { c.fr[1] = c.fr[1] * c.fr[2]; });
    check("fmul Fmax * 2 under RZ: Fmax on both (no d_*, no res_inf)", count(p, fpsem::D_RND) == 0 && count(p, fpsem::RES_INF) == 0 && B(c.fr[1]) == 0x7F7FFFFF);
    // 6 fmac fused vs two-step: (1 + 2^-12)^2 - 1 = 2^-11 + 2^-24 exactly; the rounded product loses 2^-24
    c.fr[0] = F(0x3F800800); c.fr[7] = F(0x3F800800); c.fr[8] = -1.0f;
    p = run(OP(8, 7, 0xE), [] { c.fr[8] = fmaf(c.fr[0], c.fr[7], c.fr[8]); });
    check("fmac (1+2^-12)^2 - 1: d_fma (fused 2^-11+2^-24, two-step 2^-11)", count(p, fpsem::D_FMA) == 1 &&
          fpsem::tab[(unsigned long long)p << 8 | fpsem::D_FMA].b == 0x3A000000 && fpsem::tab[(unsigned long long)p << 8 | fpsem::D_FMA].a != 0x3A000000);
    // 7 fcmp/eq of two identical NaN patterns: EE true, SH-4 false
    c.fr[1] = F(0xFFFFFFFF); c.fr[2] = F(0xFFFFFFFF);
    p = run(OP(1, 2, 4), [] { c.sr.T = 0; });
    check("fcmp/eq -1 pattern == -1 pattern: d_cmp (hw 0, ee 1), cmp_nan", count(p, fpsem::D_CMP) == 1 && count(p, fpsem::CMP_NAN) == 1);
    // 8 fcmp/gt NaN vs 0: EE -Fmax > 0 false, SH-4 false -> no d_cmp
    c.fr[1] = F(0xFFB38A00); c.fr[2] = 0.0f;
    p = run(OP(1, 2, 5), [] { c.sr.T = 0; });
    check("fcmp/gt negative NaN pattern > 0: same outcome (no d_cmp), cmp_nan", count(p, fpsem::D_CMP) == 0 && count(p, fpsem::CMP_NAN) == 1);
    // 9 fcmp/gt positive NaN pattern > 1: EE true (Fmax > 1), SH-4 false
    c.fr[1] = F(0x7FF38A00); c.fr[2] = 1.0f;
    p = run(OP(1, 2, 5), [] { c.sr.T = 0; });
    check("fcmp/gt +NaN pattern > 1: d_cmp", count(p, fpsem::D_CMP) == 1);
    // 10 ftrc of a positive NaN pattern: EE 0x7FFFFFFF, SH-4 0x80000000
    c.fr[9] = F(0x7FC00001);
    p = run(0xF93D, [] { c.fpul = 0x80000000; });
    check("ftrc +NaN pattern: d_cvt (hw 0x80000000, ee 0x7FFFFFFF), ftrc_oor", count(p, fpsem::D_CVT) == 1 && count(p, fpsem::FTRC_OOR) == 1);
    // 11 ftrc 3e9: both saturate to 0x7FFFFFFF
    c.fr[9] = 3e9f;
    p = run(0xF93D, [] { c.fpul = 0x7FFFFFFF; });
    check("ftrc 3e9: saturates on both (no d_cvt)", count(p, fpsem::D_CVT) == 0 && count(p, fpsem::FTRC_OOR) == 1);
    // 12 fsqrt of a negative: SH-4 NaN, EE sqrt(|x|)
    c.fr[10] = -4.0f;
    p = run(0xFA6D, [] { c.fr[10] = F(0x7FBFFFFF); });
    check("fsqrt -4: d_sqrt (hw NaN, ee 2.0), sqrt_neg", count(p, fpsem::SQRT_NEG) == 1 &&
          count(p, fpsem::D_SQRT) == 1 && fpsem::tab[(unsigned long long)p << 8 | fpsem::D_SQRT].b == 0x40000000);
    // 13 denormal operand: hardware (DN=1) zero = EE zero; flycast computes it -> emu only
    c.fr[1] = F(0x00000003); c.fr[2] = 1073741824.0f;
    p = run(OP(1, 2, 2), [] { c.fr[1] = c.fr[1] * c.fr[2]; });   // host RZ+FTZ, no DAZ (flycast): 3*2^-149 * 2^30 != 0
    check("fmul denormal * 2^30: no d_den (hw and ee both 0), emu (flycast computes the denormal operand), opnd_den",
          count(p, fpsem::D_DEN) == 0 && count(p, fpsem::EMU) == 1 && count(p, fpsem::OPND_DEN) == 1);
    // 14 fmov load of a NaN pattern from @R4: load_nan with the address
    c.r[4] = 0x8c123450; c.fr[11] = 0;
    p = run(0xFB48, [] { c.fr[11] = F(0xFFFFFFFF); });
    check("fmov.s @R4,FR11 of 0xFFFFFFFF: load_nan, b = address", count(p, fpsem::LOAD_NAN) == 1 &&
          fpsem::tab[(unsigned long long)p << 8 | fpsem::LOAD_NAN].b == 0x8c123450);
    // 15 store watch: mov.l R3,@(8,R5) of a watched word
    fpsem::W[0] = 0x7FF38A00; fpsem::nw = 1;
    c.r[3] = 0x7FF38A00; c.r[5] = 0x8c200000; PC += 2; c.pc = PC + 2; c.pr = 0x8c0abcde;
    fpsem::st(&c, 0x1532);
    auto it = fpsem::tab.find((unsigned long long)PC << 8 | fpsem::STORE_W);
    check("store watch mov.l R3,@(8,R5): store_w value, address, caller",
          it != fpsem::tab.end() && it->second.a == 0x7FF38A00 && it->second.b == 0x8c200008 && it->second.c == 0x8c0abcde);
    // 16 RM != RZ is reported
    c.fpscr.full = 0x00040000; c.fr[1] = 1.0f; c.fr[2] = 1.0f;
    p = run(OP(1, 2, 0), [] { c.fr[1] = 2.0f; });
    check("arithmetic under RM=nearest: rm_near", count(p, fpsem::RM_NEAR) == 1);
    printf("probe_test: %d failures\n", fails);
    return fails != 0;
}
