/* __fixdfsi(double d) -> int -- original 0x006890B8 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: unpack_d; NaN, zero (denormals read as zero) and |d| < 1 -> 0; infinity and |d| >= 2^31 -> INT_MIN /
 * INT_MAX by sign; otherwise the fraction shifted down (truncation toward zero), negated for negative d.
 * Replacement: the same on the bits (exact, no FPU). Verification: tests/asm_c/run_softfp.sh. */
#include "softfp.h"
extern "C" u32 func_006890B8(u32 a_lo, u32 a_hi) {   /* argmask: 1 0 0 a0 */
    u32 s = a_hi >> 31, e = (a_hi >> 20) & 0x7FFu;
    if (e == 0) return 0;
    if (e == 0x7FFu) return ((a_hi & 0xFFFFFu) | a_lo) ? 0u : s ? 0x80000000u : 0x7FFFFFFFu;
    s32 x = (s32)e - 1023;
    if (x < 0) return 0;
    if (x >= 31) return s ? 0x80000000u : 0x7FFFFFFFu;
    u32 t = (u32)((sf_join(a_lo, (a_hi & 0xFFFFFu) | 0x100000u)) >> (52 - x));
    return s ? 0u - t : t;
}
