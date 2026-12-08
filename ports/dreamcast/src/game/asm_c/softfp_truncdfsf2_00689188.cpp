/* __truncdfsf2(double d) -> float in f0 -- original 0x00689188 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: unpack_d (zero / denormal -> +-0), make_fp 0x00688658 -> pack_f 0x00688548: the 7 guard bits are dropped
 * (round toward zero), exponents below -126 flush to +-0, exponent 128 still packs (e = 255: a PS2 float), larger
 * exponents, infinities and NaNs give sign | 0x7FFFFFFF (the PS2 maximum).
 * Replacement: the same mapping on the bits (exact, no FPU).
 * Returns f32 (the original returns in f0). Needs the float-return translation (src/prof/patches/float_return.md):
 * without it mips2c defines 0x00689188 with a u32 return and callers that read f0 get a stale register.
 * Verification: tests/asm_c/run_softfp.sh (host differential test vs the mips2c translation). */
#include "softfp.h"
#include <string.h>
extern "C" f32 func_00689188(u32 a_lo, u32 a_hi, u32 a1_, u32 a2_, u32 a3_, u32 t0_, u32 t1_, u32 t2_) {   /* argmask: 7 0 0 a0 f */
    (void)a1_; (void)a2_; (void)a3_; (void)t0_; (void)t1_; (void)t2_;
    u32 s = a_hi & 0x80000000u, e = (a_hi >> 20) & 0x7FFu, r;
    if (e == 0) r = 0;                                    /* zero, denormal */
    else if (e == 0x7FFu) r = 0x7FFFFFFFu;                /* inf, NaN */
    else {
        s32 x = (s32)e - 1023;
        if (x < -126) r = 0;
        else if (x > 128) r = 0x7FFFFFFFu;
        else r = ((u32)(x + 127) << 23) | ((a_hi & 0xFFFFFu) << 3) | (a_lo >> 29);   /* mantissa >> 29 */
    }
    r |= s;
    f32 f; memcpy(&f, &r, 4); return f;
}
