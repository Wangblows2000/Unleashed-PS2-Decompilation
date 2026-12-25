/* func_001F9600 -- d = a - b (vector objects). The original works through a temporary object and calls 0x518000 and 0x1F9760.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
#define VT 0x0084A2C0u   /* the vector class's table, +0xC */
struct V { f32 x, y, z; u32 vt; };
#define PV(a) ((V *)(uintptr_t)(a))
extern "C" u32 func_001F9600(u32 d_, u32 a_, u32 b_) {   /* argmask: 3 0 0 - */
    V *d = PV(d_); const V *a = PV(a_), *b = PV(b_);
    const f32 x = a->x - b->x, y = a->y - b->y, z = a->z - b->z;
    d->vt = VT; d->x = x; d->y = y; d->z = z;
    return 0;
}
