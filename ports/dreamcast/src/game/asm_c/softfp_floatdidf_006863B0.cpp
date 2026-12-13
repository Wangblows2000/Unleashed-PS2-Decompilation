/* __floatdidf(long long x) -- original 0x006863B0 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: floatsidf(hi) * 65536 * 65536 + (double)(unsigned)lo with the truncating fp-bit add, i.e. the exact
 * value rounded toward zero (exact below 2^53; the add's sticky bit cannot move a truncation boundary).
 * Replacement: integer normalisation with truncation (exact, no FPU). Verification: tests/asm_c/run_softfp.sh.
 * The leading-one search counts leading zeros per 32-bit half (one libgcc __clzsi2 call); it was a loop of 64-bit
 * variable shifts, one __lshrdi3 call per bit (b52 PROF: 445 samples, build-xlate/REVIEW.md B56-F). */
#include "softfp.h"
extern "C" u64 func_006863B0(u32 a_lo, u32 a_hi, u32 a1_, u32 a2_, u32 a3_, u32 t0_, u32 t1_, u32 t2_, u32 t3_) {   /* argmask: 8 0 0 a0 w */
    (void)a1_; (void)a2_; (void)a3_; (void)t0_; (void)t1_; (void)t2_; (void)t3_;
    u64 x = sf_join(a_lo, a_hi), s = x & 0x8000000000000000ull, m = s ? 0 - x : x;
    if (!m) return 0;
    u32 h = (u32)(m >> 32);                                /* leading one at bit p (m != 0) */
    u32 p = h ? 63 - (u32)__builtin_clz(h) : 31 - (u32)__builtin_clz((u32)m);
    u64 f = p > 52 ? m >> (p - 52) : m << (52 - p);         /* truncation toward zero */
    return s | ((u64)(p + 1023u) << 52) | (f & 0xFFFFFFFFFFFFFull);
}
