/* func_0054F640 (d, m, v) -- (bin2asm, no decomp source): d = m * v + m's fourth row, d.w = 0 (0x1FA590's product in another order of the sum).
 * d over v is as in the original; d over m is not (the original reads the matrix column by column between its stores; no such call is known).
 * Verification: tests/asm_c/test_anim.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_0054F640(u32 d_, u32 m_, u32 v_) {   /* argmask: 3 0 0 - k */
    const f32 *m = (const f32 *)(uintptr_t)m_, *v = (const f32 *)(uintptr_t)v_; f32 *d = (f32 *)(uintptr_t)d_;
    const f32 x = v[0], y = v[1], z = v[2];
    f32 a = *m++, b = *m++, c = *m++; m++;
    a *= x; b *= x; c *= x;
    a += y * *m++; b += y * *m++; c += y * *m++; m++;
    a += z * *m++; b += z * *m++; c += z * *m++; m++;
    a += *m++; b += *m++; c += *m;
    d[0] = a; d[1] = b; d[2] = c; ((u32 *)d)[3] = 0;
}
