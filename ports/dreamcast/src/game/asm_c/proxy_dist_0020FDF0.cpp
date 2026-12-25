/* func_0020FDF0 (proxy, contact a, contact b): how different two contacts are: normals, distances and the bodies' velocities.
 * Test: tests/asm_c/test_charproxy.sh. */
#include "proxy.h"
V_INL void vel(u32 c, f32 *o) {
    const u32 b = body_of(c);
    if (b) point_velocity(b, (const f32 *)(uintptr_t)c, o); else o[0] = o[1] = o[2] = 0.0f;
}
extern "C" f32 func_0020FDF0(u32 self, u32 a_, u32 b_) {   /* argmask: 3 0 0 - */
    const f32 *a = (const f32 *)(uintptr_t)(a_ + 0x10), *b = (const f32 *)(uintptr_t)(b_ + 0x10);
    const f32 r = F(self + 0x3C), turn = (1.0f - dot3(a, b)) * (r * r), d = a[3] - b[3];
    f32 va[4], vb[4];
    vel(a_, va); vel(b_, vb);
    const f32 x = va[0] - vb[0], y = va[1] - vb[1], z = va[2] - vb[2];
    return d * d + (F(0x00870078u) * (y * y + x * x + z * z) + 10.0f * turn);
}
