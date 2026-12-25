/* func_00517F30 (d, a) -- decomp src/gameplay/s52_func_00517F30.cpp: d = a / |a|, 1; the null vector gives 0, 0. With func_00516E20 (1 / sqrt) inlined.
 * Verification: tests/asm_c/test_hot.sh (translation of the original against this, host). */
#include "ee_root.h"
#include <stdint.h>
typedef uint32_t u32; typedef float f32;
extern "C" u32 func_00517F30(u32 d_, u32 a_) {   /* argmask: 2 0 0 - */
    const f32 *a = (const f32 *)(uintptr_t)a_; f32 *d = (f32 *)(uintptr_t)d_;
    const f32 x = a[0], y = a[1], z = a[2], s = y * y + x * x + z * z;
    if (s == 0.0f) { d[0] = 0.0f; d[1] = 0.0f; d[2] = 0.0f; return 0; }
    const f32 q = 1.0f / ee_root(s);
    d[0] = x * q; d[1] = y * q; d[2] = z * q;
    return 1;
}
