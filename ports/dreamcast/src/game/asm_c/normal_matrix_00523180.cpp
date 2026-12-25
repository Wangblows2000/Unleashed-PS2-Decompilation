/* func_00523180 (d, p, a) -- (bin2asm, no decomp source; VU0): rows p[0..2] times the cofactor matrix of a's upper 3 x 3, each scaled to length 1,
 * stored transposed; the fourth row is (p[0].w, p[1].w, p[2].w, 1). About 20 calls an update (0x523300). The products, sums and their order are
 * the original's; the sums with 0 only matter for the sign of a zero. (Until 2026-12-24 bin2asm lost the lane masks and the translation wrote
 * all four lanes: the result was wrong.)
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include "ee_root.h"
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_00523180(u32 d_, u32 p_, u32 a_) {   /* argmask: 3 0 0 - k */
    const f32 *p = (const f32 *)(uintptr_t)p_, *a = (const f32 *)(uintptr_t)a_;
    f32 *d = (f32 *)(uintptr_t)d_;
    f32 c[9];
    {
        const f32 ax = a[0], ay = a[1], az = a[2], bx = a[4], by = a[5], bz = a[6], cx = a[8], cy = a[9], cz = a[10];
        c[0] = 0.0f + (by * cz - cy * bz); c[1] = cy * az - ay * cz;          c[2] = bz * ay - az * by;
        c[3] = cx * bz - bx * cz;          c[4] = 0.0f + (cz * ax - az * cx); c[5] = az * bx - bz * ax;
        c[6] = bx * cy - cx * by;          c[7] = ay * cx - cy * ax;          c[8] = 0.0f + (by * ax - ay * bx);
    }
    f32 o[9], w[3];
    for (int i = 0; i < 3; i++, p += 4) {
        const f32 x = p[0], y = p[1], z = p[2], pw = p[3], zw = 0.0f * pw;
        const f32 r = c[0] * x + c[3] * y + c[6] * z + zw, s = c[1] * x + c[4] * y + c[7] * z + zw, t = c[2] * x + c[5] * y + c[8] * z + zw;
        const f32 l = 0.0f + ee_root(r * r + s * s + t * t);
        const union { u32 u; f32 f; } big = { 0x7F7FFFFFu };
        const f32 q = l == 0.0f ? big.f : 1.0f / l;   /* EE: a division by 0 gives the largest number */
        o[i] = r * q; o[3 + i] = s * q; o[6 + i] = t * q;
        w[i] = 0.0f * x + 0.0f * y + 0.0f * z + pw;
    }
    d[0] = o[0]; d[1] = o[1]; d[2] = o[2]; d[3] = 0.0f;
    d[4] = o[3]; d[5] = o[4]; d[6] = o[5]; d[7] = 0.0f;
    d[8] = o[6]; d[9] = o[7]; d[10] = o[8]; d[11] = 0.0f;
    d[12] = w[0]; d[13] = w[1]; d[14] = w[2]; d[15] = 1.0f;
}
