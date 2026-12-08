/* double compare (a, b) -> -1 / 0 / 1 (NaN: __fpcmp_parts_d result) -- original 0x00688FB8 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: unpack_d(a), unpack_d(b), return __fpcmp_parts_d 0x00688EB8 (no NaN special case in the wrapper).
 * Replacement: SH-4 double FPU for normal operands with a normal result, otherwise the original fp-bit path
 * (softfp.h). Verification: tests/asm_c/run_softfp.sh (host differential test vs the mips2c translation).
 * Requires the wide 64-bit argument/return ABI (softfp.h); kept in asm_c/softfp/ (gamelink does not pick it up) until that ABI fix lands. */
#include "softfp.h"
static inline int sf_cmp_ok(u64 x) { return sf_normal(x) || (x << 1) == 0; }   /* normal or +-0 */
extern "C" u32 func_00688FB8(u32 a_lo, u32 a_hi, u32 b_lo, u32 b_hi) {   /* argmask: 2 0 0 a0,a1 */
    sf_dbits a, b; a.u = sf_join(a_lo, a_hi); b.u = sf_join(b_lo, b_hi);
    if (sf_cmp_ok(a.u) && sf_cmp_ok(b.u)) return (u32)(a.d < b.d ? -1 : a.d > b.d ? 1 : 0);
    sf_frame f; f.va = a.u; f.vb = b.u;
    func_006887A0(SF_P(&f.va), SF_P(&f.a));
    func_006887A0(SF_P(&f.vb), SF_P(&f.b));
    return func_00688EB8(SF_P(&f.a), SF_P(&f.b));   /* -1 / 0 / 1 as the translated v0 low word */
}
