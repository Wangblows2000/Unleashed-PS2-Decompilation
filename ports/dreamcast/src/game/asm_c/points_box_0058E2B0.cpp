/* func_0058E2B0 (shape, matrix, box, margin) -- (bin2asm, no decomp source): box of a convex shape's points (+0x18, 16 bytes each, +0x1C count)
 * under the matrix, grown by the margin + the shape's radius (+0x3C). With func_0054F640 (matrix on a point) inlined; at night about 16 calls
 * of 18 points an update. The fourth lane is 0 for every point, so the box gets - / + the growth there.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_0058E2B0(u32 s, u32 m_, u32 b_, f32 margin) {   /* argmask: 3 1 0 - */
    const f32 *m = (const f32 *)(uintptr_t)m_; f32 *b = (f32 *)(uintptr_t)b_;
    const f32 *p = (const f32 *)(uintptr_t)*(const u32 *)(uintptr_t)(s + 0x18);
    int n = *(const int *)(uintptr_t)(s + 0x1C);
    const union { u32 u; f32 f; } big = { 0x7F7FFFEEu };
    f32 lx = big.f, ly = lx, lz = lx, hx = -lx, hy = hx, hz = hx;
    for (; n > 0; n--, p += 4) {
        const f32 u = p[0], v = p[1], w = p[2];
        const f32 x = m[12] + (u * m[0] + v * m[4] + w * m[8]);
        const f32 y = m[13] + (u * m[1] + v * m[5] + w * m[9]);
        const f32 z = m[14] + (u * m[2] + v * m[6] + w * m[10]);
        if (!(lx < x)) lx = x;
        if (!(ly < y)) ly = y;
        if (!(lz < z)) lz = z;
        if (hx <= x) hx = x;
        if (hy <= y) hy = y;
        if (hz <= z) hz = z;
    }
    const f32 g = margin + *(const f32 *)(uintptr_t)(s + 0x3C);
    b[0] = lx - g; b[1] = ly - g; b[2] = lz - g; b[3] = 0.0f - g;
    b[4] = hx + g; b[5] = hy + g; b[6] = hz + g; b[7] = 0.0f + g;
}
