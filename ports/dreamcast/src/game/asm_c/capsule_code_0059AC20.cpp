/* func_0059AC20 (capsule, direction, vertex) -- (bin2asm, no decomp source): support vertex of a capsule (radius +0x14, ends +0x20 and +0x30, two
 * axes across it +0x40 and +0x50) with its code: end, signs and order of the two components, steps of the smaller one.
 * Verification: tests/asm_c/test_phys.sh (translation of the original against this, host). */
#include "ee_root.h"
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" void func_0059AC20(u32 s_, u32 d_, u32 o_) {   /* argmask: 3 0 0 - */
    const f32 *s = (const f32 *)(uintptr_t)s_, *d = (const f32 *)(uintptr_t)d_; f32 *o = (f32 *)(uintptr_t)o_;
    const union { u32 u; f32 f; } eps = { 0x28800000u }, step = { 0x402BFE8Du }, back = { 0x3EBE8495u };
    const f32 x = d[0], y = d[1], z = d[2];
    f32 u = x * s[16] + y * s[17] + z * s[18], v = x * s[20] + y * s[21] + z * s[22];
    const f32 n = v * v + u * u;
    if (n < eps.f) { v = 0.0f; u = 1.0f; } else { const f32 q = 1.0f / ee_root(n); v *= q; u *= q; }
    const f32 av = __builtin_fabsf(v), au = __builtin_fabsf(u);
    u32 c = 0; const f32 *p = s + 12; f32 lo = au;
    if ((s[12] - s[8]) * x + (s[13] - s[9]) * y + (s[14] - s[10]) * z <= 0.0f) { c = 0x80; p = s + 8; }
    if (!(v < 0.0f)) c |= 0x40;
    if (!(u < 0.0f)) c |= 0x20;
    if (av <= au) { c |= 0x10; lo = av; }
    c += (int)(0.05f + (lo * step.f - *(const f32 *)(uintptr_t)0x00772358u));   /* a variable: -1.0 in the file, set to -0.009999 by the first capsule's constructor (0x59A838, 0x59A9A0) */
    const f32 a = ((f32)(int)(c & 15) + 0.5f) * back.f, b = ee_root(1.0f - a * a);
    f32 cu, cv;
    if (c & 0x10) { cu = b; cv = a; } else { cu = a; cv = b; }
    if (!(c & 0x40)) cv = -cv;
    if (!(c & 0x20)) cu = -cu;
    const f32 r = s[5];
    o[0] = p[0] + (cu * s[16] + cv * s[20]) * r;
    o[1] = p[1] + (cu * s[17] + cv * s[21]) * r;
    o[2] = p[2] + (cu * s[18] + cv * s[22]) * r;
    ((u32 *)o)[3] = c;
}
