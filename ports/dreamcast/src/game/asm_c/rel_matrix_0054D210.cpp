/* func_0054D210 (d, a, b) -- (bin2asm, no decomp source): d = inverse(a) * b of two rigid matrices (rows of the rotation, translation at +0x30),
 * w column 0. The original copies a to its stack first; the translation part reads a and b again after the rotation is stored.
 * Verification: tests/asm_c/test_phys.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_0054D210(u32 d_, u32 a_, u32 b_) {   /* argmask: 3 0 0 - */
    f32 *d = (f32 *)(uintptr_t)d_; const f32 *a = (const f32 *)(uintptr_t)a_, *b = (const f32 *)(uintptr_t)b_;
    f32 a0 = a[0], a1 = a[1], a2 = a[2], a4 = a[4], a5 = a[5], a6 = a[6], a8 = a[8], a9 = a[9], a10 = a[10];
    for (int i = 8; i >= 0; i -= 4) {
        const f32 x = b[i], y = b[i + 1], z = b[i + 2];
        d[i] = x * a0 + y * a1 + z * a2;
        d[i + 1] = x * a4 + y * a5 + z * a6;
        d[i + 2] = x * a8 + y * a9 + z * a10;
        d[i + 3] = 0.0f;
    }
    if (d_ == a_) { a0 = d[0]; a1 = d[1]; a2 = d[2]; a4 = d[4]; a5 = d[5]; a6 = d[6]; a8 = d[8]; a9 = d[9]; a10 = d[10]; }   /* in place: as the original */
    const f32 x = b[12] - a[12], y = b[13] - a[13], z = b[14] - a[14];
    d[12] = x * a0 + y * a1 + z * a2;
    d[13] = x * a4 + y * a5 + z * a6;
    d[14] = x * a8 + y * a9 + z * a10;
    d[15] = 0.0f;
}
