/* __extendsfdf2(float f) -- original 0x00688688 (PS2 libgcc fp-bit, bin2asm; no decomp source)
 * Original: unpack_f 0x00688600 (exponent field 0 -> zero, keeping the sign; ANY other exponent, 255 included, is a
 * number 1.m * 2^(e-127): PS2 floats have no inf/NaN), make_dp 0x00689158 -> pack_d.
 * Replacement: the same mapping on the bits (exact, no FPU): sign | (e - 127 + 1023) << 52 | m << 29, or +-0.
 * Verification: tests/asm_c/run_softfp.sh (host differential test vs the mips2c translation). */
#include "softfp.h"
#include <string.h>
extern "C" u64 func_00688688(u32 a0_, u32 a1_, u32 a2_, u32 a3_, u32 t0_, u32 t1_, u32 t2_, u32 t3_, f32 f12_) {   /* argmask: 8 1 0 - w */
    (void)a0_; (void)a1_; (void)a2_; (void)a3_; (void)t0_; (void)t1_; (void)t2_; (void)t3_;
    u32 x; memcpy(&x, &f12_, 4);
    u64 s = (u64)(x >> 31) << 63;
    u32 e = (x >> 23) & 0xFFu;
    if (e == 0) return s;
    return s | ((u64)(e - 127u + 1023u) << 52) | ((u64)(x & 0x7FFFFFu) << 29);
}
