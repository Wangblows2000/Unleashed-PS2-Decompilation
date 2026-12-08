/* __floatsidf(int i) -- original 0x00689008 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: builds an fp_number from the int (INT_MIN special case) and packs it.
 * Replacement: SH-4 double FPU for normal operands with a normal result, otherwise the original fp-bit path
 * (softfp.h). Verification: tests/asm_c/run_softfp.sh (host differential test vs the mips2c translation).
 * Requires the wide 64-bit argument/return ABI (softfp.h); kept in asm_c/softfp/ (gamelink does not pick it up) until that ABI fix lands. */
#include "softfp.h"
/* every 32-bit integer is exact in a double: the conversion has one correct result */
extern "C" u64 func_00689008(u32 i, u32 a1_, u32 a2_, u32 a3_, u32 t0_, u32 t1_, u32 t2_, u32 t3_) {   /* argmask: 8 0 0 - w */
    (void)a1_; (void)a2_; (void)a3_; (void)t0_; (void)t1_; (void)t2_; (void)t3_;
    sf_dbits r; r.d = (double)(s32)i; return r.u;
}
