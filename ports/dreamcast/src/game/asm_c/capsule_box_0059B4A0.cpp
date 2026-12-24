/* func_0059B4A0 (capsule, matrix, box, margin) -- (bin2asm, no decomp source): box of a capsule (radius +0x10, half thickness +0x14, ends +0x20 and
 * +0x30) under the matrix. Each side grows by margin + radius + thickness * sqrt(1.01 - n^2), n the axis' direction. The original copies the
 * matrix twice on its stack. Fourth lane: ends 0, growth without a thickness part.
 * Verification: tests/asm_c/test_phys.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_0059B4A0(u32 s_, u32 m_, u32 b_, f32 margin) {   /* argmask: 3 1 0 - */
    const f32 *s = (const f32 *)(uintptr_t)s_, *m = (const f32 *)(uintptr_t)m_; f32 *b = (f32 *)(uintptr_t)b_;
    const f32 a = s[8], c = s[9], e = s[10], f = s[12], g = s[13], h = s[14];
    const f32 px = m[12] + (a * m[0] + c * m[4] + e * m[8]), qx = m[12] + (f * m[0] + g * m[4] + h * m[8]);
    const f32 py = m[13] + (a * m[1] + c * m[5] + e * m[9]), qy = m[13] + (f * m[1] + g * m[5] + h * m[9]);
    const f32 pz = m[14] + (a * m[2] + c * m[6] + e * m[10]), qz = m[14] + (f * m[2] + g * m[6] + h * m[10]);
    f32 dx = qx - px, dy = qy - py, dz = qz - pz, k = 0.0f;
    const f32 n = dx * dx + dy * dy + dz * dz;
    if (n != 0.0f) k = 1.0f / __builtin_sqrtf(n);
    const f32 r = margin + s[4], t = s[5], o = 1.01f;
    dx *= k; dy *= k; dz *= k;
    const f32 gx = r + __builtin_sqrtf(o - dx * dx) * t, gy = r + __builtin_sqrtf(o - dy * dy) * t, gz = r + __builtin_sqrtf(o - dz * dz) * t, gw = r + 0.0f * t;
    b[0] = (px < qx ? px : qx) - gx; b[1] = (py < qy ? py : qy) - gy; b[2] = (pz < qz ? pz : qz) - gz; b[3] = 0.0f - gw;
    b[4] = (px <= qx ? qx : px) + gx; b[5] = (py <= qy ? qy : py) + gy; b[6] = (pz <= qz ? qz : pz) + gz; b[7] = 0.0f + gw;
}
