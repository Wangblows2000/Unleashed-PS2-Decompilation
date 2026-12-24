/* func_001FA590 -- d = matrix m on the point a (vector object). The original works through a temporary object and calls 0x518040 and 0x1F9760.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define VT 0x0084A2C0u   /* the vector class's table, +0xC */
struct V { f32 x, y, z; u32 vt; };
#define PV(a) ((V *)(uintptr_t)(a))
extern "C" u32 func_001FA590(u32 d_, u32 m_, u32 a_) {   /* argmask: 3 0 0 - */
    V *d = PV(d_); const V *a = PV(a_); const f32 *m = (const f32 *)(uintptr_t)m_;
    const f32 p = a->x, q = a->y, r = a->z;   /* sums in the original's order (0x518040) */
    const f32 x = m[12] + (m[4] * q + m[0] * p + m[8] * r);
    const f32 y = m[13] + (m[5] * q + m[1] * p + m[9] * r);
    const f32 z = m[14] + (m[6] * q + m[2] * p + m[10] * r);
    d->vt = VT; d->x = x; d->y = y; d->z = z;
    return 0;
}
