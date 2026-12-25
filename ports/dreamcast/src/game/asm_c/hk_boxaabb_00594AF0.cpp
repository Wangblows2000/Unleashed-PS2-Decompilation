/* func_00594AF0 (box, matrix, out, margin) -- Havok, hkpBoxShape::getAabb: bounds of a box (half sizes +0x20, radius +0x10) under a matrix.
 * Same sums as the original, which keeps each value on its stack in between.
 * Verification: tests/asm_c/test_hkbox.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_vu.h"
extern "C" void func_00594AF0(u32 s, u32 m_, u32 out, f32 margin) {   /* argmask: 3 1 0 - */
    const f32 r = margin + *FP(s + 0x10), h0 = *FP(s + 0x20), h1 = *FP(s + 0x24), h2 = *FP(s + 0x28);
    const f32 *a = FP(m_), *b = at(a, 4), *c = at(a, 8), *t = at(a, 12); f32 *lo = FP(out), *hi = FP(out + 16);
    for (int k = 4; k; k--) {
        const f32 e = (fabsf(h0 * ld(a)) + fabsf(h1 * ld(b))) + (fabsf(h2 * ld(c)) + r), p = ld(t);
        st(hi, e + p); st(lo, p - e);
    }
}
