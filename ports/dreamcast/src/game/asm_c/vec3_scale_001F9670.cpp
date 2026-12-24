/* func_001F9670 -- d = a * f (vector objects). The original works through a temporary object and calls 0x517FD0 and 0x1F9760.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define VT 0x0084A2C0u   /* the vector class's table, +0xC */
struct V { f32 x, y, z; u32 vt; };
#define PV(a) ((V *)(uintptr_t)(a))
extern "C" u32 func_001F9670(u32 d_, u32 a_, f32 f) {   /* argmask: 2 1 0 - */
    V *d = PV(d_); const V *a = PV(a_);
    const f32 x = a->x * f, y = a->y * f, z = a->z * f;
    d->vt = VT; d->x = x; d->y = y; d->z = z;
    return 0;
}
