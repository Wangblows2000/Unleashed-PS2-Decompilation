/* __subdf3(double a, double b) -- original 0x00688AB0 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: unpack_d(a), unpack_d(b), b.sign ^= 1, _fpadd_parts 0x00688830, pack_d.
 * Replacement: SH-4 double FPU + exact truncation (softfp.h) in the middle range, otherwise the original fp-bit
 * path. Verification: tests/asm_c/run_softfp.sh (host differential test vs the mips2c translation).
 * Requires the wide 64-bit argument/return ABI (softfp.h); kept in asm_c/softfp/ (gamelink does not pick it up) until that ABI fix lands. */
#include "softfp.h"
extern "C" u32 func_00688830(u32, u32, u32);
extern "C" u64 func_00688AB0(u32 a_lo, u32 a_hi, u32 b_lo, u32 b_hi, u32 a2_, u32 a3_, u32 t0_, u32 t1_, u32 t2_, u32 t3_) {   /* argmask: 8 0 0 a0,a1 w */
    (void)a2_; (void)a3_; (void)t0_; (void)t1_; (void)t2_; (void)t3_;
    sf_dbits a, b; a.u = sf_join(a_lo, a_hi); b.u = sf_join(b_lo, b_hi);
    u64 r;
    if (sf_mid(a.u) && sf_mid(b.u) && sf_fast_add(a.d, -b.d, &r)) return r;
    return sf_slow2(a.u, b.u, func_00688830, 1);
}
