/* Shared declarations for the soft-float replacements (softfp_*_<ADDR>.cpp).
 *
 * The PS2 EE has no double-precision FPU: the game links GCC's soft-float library (libgcc fp-bit) at 0x00686000-
 * 0x0068A000 and gameplay code calls it wherever a double appears (camera, player, enemies, bosses: >300 call sites).
 * MIPS ABI of these entry points: a double travels in ONE 64-bit GPR (a0, a1; result in v0).
 *
 * This fp-bit build does NOT round to nearest: pack_d (0x006886C8) drops the 8 guard bits (truncation, i.e. round
 * toward zero of the exact result), flushes results below 2^-1022 to +-0 and turns exponent overflow into +-inf;
 * unpack_d reads denormal inputs as +-0. The replacements reproduce that bit for bit: the SH-4 FPU computes the
 * round-to-nearest result, an error-free transformation (TwoSum / Dekker TwoProduct / exact division remainder, all in
 * round-to-nearest, so emulators that ignore FPSCR.RM agree with the hardware) gives the exact rounding error, and the
 * result moves one ulp toward zero when rounding went away from zero (addition of operands whose exponents differ by
 * 64 or more returns the larger one unchanged, as _fpadd_parts does). Operands and results outside the middle range
 * 2^-895 .. 2^897 (exponent field 128 .. 1920: keeps every intermediate normal, never overflowing, and denormal-free
 * under KOS's FPSCR.DN = 1), zeros, infinities and NaNs take the ORIGINAL fp-bit path instead (unpack_d 0x006887A0,
 * the *_parts routine, pack_d), exactly as the original wrapper did. Verified bit-exact against the translation of
 * the original by tests/asm_c/run_softfp.sh.
 *
 * ABI: 64-bit values as (lo, hi) argument slot pairs and u64 returns (argmask.py wide args + column 6 'w', mips2c
 * WRET). Each replacement's definition is exactly the prototype mips2c emits for its address from argmask; callees
 * (fp-bit internals) are declared with a prefix of their translated parameter list, which is ABI-compatible.
 * tests/asm_c/run_softfp.sh compiles every replacement against the generated declaration, so a mask change that
 * alters a prototype fails the test. */
#ifndef DC_SOFTFP_H
#define DC_SOFTFP_H
#include "common.h"
#include <stdint.h>

typedef union { double d; u64 u; } sf_dbits;
struct sf_fp_number { s32 cls; s32 sign; s32 normal_exp; s32 pad; u64 fraction; };   /* unpack_d output, 24 bytes */
struct sf_frame { sf_fp_number a; u64 pa; sf_fp_number b; u64 pb; sf_fp_number tmp; u64 pt; u64 va, vb; };

extern "C" u32 func_006887A0(u32 src, u32 dst);             /* unpack_d(const double *, fp_number *) */
extern "C" u64 func_006886C8(u32 src);                       /* pack_d(const fp_number *) -> double bits */
extern "C" u32 func_00688EB8(u32 a, u32 b);                  /* __fpcmp_parts_d(a, b): -1 / 0 / 1 */

#define SF_P(x) ((u32)(uintptr_t)(x))
static inline u64 sf_join(u32 lo, u32 hi) { return (u64)lo | ((u64)hi << 32); }
/* exponent field neither 0 (zero / denormal) nor 0x7FF (infinity / NaN) */
static inline int sf_normal(u64 x) { u32 e = (u32)(x >> 52) & 0x7FFu; return e != 0 && e != 0x7FFu; }
/* exponent field in the fast-path range (see above) */
static inline int sf_mid(u64 x) { u32 e = (u32)(x >> 52) & 0x7FFu; return e >= 128u && e <= 1920u; }
static inline u64 sf_bits(double d) { sf_dbits b; b.d = d; return b.u; }
/* r = round-to-nearest(x), err = x - r exactly: the truncated (round-toward-zero) result */
static inline u64 sf_trunc(double r, double err) {
    u64 u = sf_bits(r);
    if (err != 0 && ((err < 0) != (r < 0))) u -= 1;   /* |r| > |x|: one ulp toward zero (magnitude bits - 1) */
    return u;
}
/* Dekker / Veltkamp: p + e == a * b exactly (no overflow / underflow in the middle range) */
static inline double sf_two_prod(double a, double b, double *e) {
    const double C = 134217729.0;   /* 2^27 + 1 */
    double p = a * b;
    double t = C * a, ah = t - (t - a), al = a - ah;
    t = C * b; double bh = t - (t - b), bl = b - bh;
    *e = ((ah * bh - p) + ah * bl + al * bh) + al * bl;
    return p;
}
static inline int sf_fast_add(double a, double b, u64 *out) {   /* a + b truncated; b = -b for subtraction */
    /* _fpadd_parts: exponents 64 or more apart return the larger operand unchanged (no sticky contribution) */
    s32 d = (s32)((u32)(sf_bits(a) >> 52) & 0x7FFu) - (s32)((u32)(sf_bits(b) >> 52) & 0x7FFu);
    if (d >= 64) { *out = sf_bits(a); return 1; }
    if (d <= -64) { *out = sf_bits(b); return 1; }
    double s = a + b;
    if (!sf_mid(sf_bits(s))) return 0;
    double bb = s - a, e = (a - (s - bb)) + (b - bb);          /* TwoSum */
    u64 u = sf_trunc(s, e);
    if (!sf_mid(u)) return 0;
    *out = u; return 1;
}
static inline int sf_fast_mul(double a, double b, u64 *out) {
    double e, p = sf_two_prod(a, b, &e);
    if (!sf_mid(sf_bits(p))) return 0;
    u64 u = sf_trunc(p, e);
    if (!sf_mid(u)) return 0;
    *out = u; return 1;
}
static inline int sf_fast_div(double a, double b, u64 *out) {
    double q = a / b;
    if (!sf_mid(sf_bits(q))) return 0;
    double pe, p = sf_two_prod(q, b, &pe);
    double rem = (a - p) - pe;                                  /* exact remainder a - q*b */
    u64 u = sf_bits(q);
    if (rem != 0 && ((rem < 0) != (a < 0))) u -= 1;             /* |q| > |a / b| */
    if (!sf_mid(u)) return 0;
    *out = u; return 1;
}

/* the original wrapper body: unpack both operands into the frame, optionally flip b's sign (__subdf3), run the
 * parts routine, pack its result */
static inline u64 sf_slow2(u64 a, u64 b, u32 (*parts)(u32, u32, u32), int negb) {
    sf_frame f;
    f.va = a; f.vb = b;
    func_006887A0(SF_P(&f.va), SF_P(&f.a));
    func_006887A0(SF_P(&f.vb), SF_P(&f.b));
    if (negb) f.b.sign ^= 1;
    return func_006886C8(parts(SF_P(&f.a), SF_P(&f.b), SF_P(&f.tmp)));
}
#endif
