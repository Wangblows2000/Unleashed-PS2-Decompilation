/* func_0060CCC0 (-, handles, n, gone) -- Havok broadphase, a body was taken out: each end index of every handle (16 bytes: y min, z min, y max,
 * z max, x min, x max as u16, user word) goes down by the number of the body's two ends on that axis that stood below it.
 * Verification: tests/asm_c/test_sapout.sh (translated original against this, host). */
#include <stdint.h>
typedef uint32_t u32; typedef uint16_t __attribute__((may_alias)) u16;
static inline __attribute__((always_inline)) u32 less(u32 i, u32 lo, u32 hi) { return i - (i > lo) - (i > hi); }
extern "C" void func_0060CCC0(u32, u32 handles, u32 n, u32 gone) {   /* argmask: 4 0 0 - */
    const u16 *g = (const u16 *)(uintptr_t)gone; u16 *h = (u16 *)(uintptr_t)handles;
    const u32 y0 = g[0], z0 = g[1], y1 = g[2], z1 = g[3], x0 = g[4], x1 = g[5];   /* read once: the body's own handle is one of them */
    for (; n; n--, h += 8) {
        __builtin_prefetch(h + 32);
        h[0] = less(h[0], y0, y1); h[1] = less(h[1], z0, z1); h[2] = less(h[2], y0, y1);
        h[3] = less(h[3], z0, z1); h[4] = less(h[4], x0, x1); h[5] = less(h[5], x0, x1);
    }
}
