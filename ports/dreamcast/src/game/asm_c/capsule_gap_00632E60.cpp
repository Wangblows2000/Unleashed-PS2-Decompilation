/* func_00632E60 (capsule a's two points, b's, out, the radii, tolerance) -- (bin2asm, no decomp source): the contact of two capsules, out =
 * {point, normal, distance}; 1 = farther apart than the tolerance, out as it was.
 * Verification: tests/asm_c/test_capsule.sh (translation of the original against this, host). */
#include "capsule.h"
extern "C" u32 func_00632E60(u32 a_, u32 b_, u32 o_, f32 ra, f32 rb, f32 tol) {   /* argmask: 3 3 0 - */
    CAP_BUF f32 r[12], d[4], e[4];
    const f32 *a = FP(a_), *b = FP(b_);
    f32 *o = FP(o_);
    for (int k = 0; k < 4; k++) { d[k] = a[4 + k] - a[k]; e[k] = b[4 + k] - b[k]; }
    const u32 ends = func_00634760(a_, P(d), b_, P(e), P(r));
    const f32 rs = ra + rb, far_ = tol + rs, l2 = r[8];
    if (!(l2 <= far_ * far_)) return 1;
    f32 x = r[4], y = r[5], z = r[6], w = r[7];
    int side = l2 <= 0.0f;   /* the axes meet: any normal across a's */
    if (!ends) {
        x = d[1] * e[2] - d[2] * e[1]; y = d[2] * e[0] - d[0] * e[2]; z = d[0] * e[1] - d[1] * e[0]; w = 0.0f;
        side = cap_sq(x, y, z) <= 0x1p-23f;
        if (!side && x * r[4] + y * r[5] + z * r[6] < 0.0f) { x = -x; y = -y; z = -z; w = -w; }
    }
    if (side) {
        f32 m = __builtin_fabsf(d[0]), n[3] = { 0.0f, 0.0f, 0.0f };
        const f32 my = __builtin_fabsf(d[1]);
        int least = 0, i = 1, k = 2;
        if (my < m) { m = my; i = 0; least = 1; }
        if (__builtin_fabsf(d[2]) < m) k = least;
        n[i] = d[k]; n[k] = -d[i];
        x = n[0]; y = n[1]; z = n[2]; w = 0.0f;
    }
    const f32 l = cap_sq(x, y, z), k = l == 0.0f ? 0.0f : cap_rsqrt(l), g = ee_root(l2), f = rb - g;
    x *= k; y *= k; z *= k; w *= k;
    o[0] = r[0] + f * x; o[1] = r[1] + f * y; o[2] = r[2] + f * z; o[3] = r[3] + f * w;
    o[4] = x; o[5] = y; o[6] = z; o[7] = g - rs;
    return 0;
}
