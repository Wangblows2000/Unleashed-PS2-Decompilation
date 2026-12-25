/* The game's own libm kernels and rand(), native (ld --wrap, Makefile GAME_WRAPS): the same operations in the same order, constants
 * from the game's data. Exact: tests/asm_c/test_libmfast.sh against the translated originals.
 *   0x679C78 __kernel_sinf(x, y, iy), 0x679308 __kernel_cosf(x, y), 0x679D70 __kernel_tanf(x, y, iy)   (fdlibm, single)
 *   0x67B2A0 sinf, 0x67B358 tanf: the range without reduction in one call, the rest to the original (which comes back to the kernels)
 *   0x680488 rand: 64-bit linear congruential generator (its product was a call of __muldi3) */
#include <stdint.h>
#include <string.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#pragma GCC optimize("fp-contract=off")
#define KF(a) (*(const f32 *)(uintptr_t)(0x830000u - (a)))
static inline u32 fb(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static inline f32 bf(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
static inline f32 ee_div(f32 a, f32 b) {   /* EE division: +-Fmax for a zero / denormal divisor, saturated */
    if (!(fb(b) & 0x7F800000u)) return bf(((fb(a) ^ fb(b)) & 0x80000000u) | 0x7F7FFFFFu);
    const f32 q = a / b;
    return (fb(q) & 0x7F800000u) == 0x7F800000u ? bf((fb(q) & 0x80000000u) | 0x7F7FFFFFu) : q;
}
static inline __attribute__((always_inline)) f32 ksin(f32 x, f32 y, u32 iy) {
    if ((fb(x) & 0x7FFFFFFFu) <= 0x31FFFFFFu) return x;
    const f32 *c = &KF(0x26D4);
    const f32 z = x * x, v = z * x;
    f32 r = z * c[0] + c[1];
    r = z * r + c[2]; r = z * r + c[3]; r = z * r + c[4];
    if (!iy) return x + v * (z * r + c[5]);
    const f32 a = y * c[6], b = z * (a - v * r), d = b - y;
    return x - (d - v * c[5]);
}
f32 __wrap_func_00679C78(u32 iy, f32 x, f32 y) { return ksin(x, y, iy); }
f32 __wrap_func_00679308(f32 x, f32 y) {
    const u32 ix = fb(x) & 0x7FFFFFFFu;
    const f32 *c = &KF(0x277C);
    const f32 one = c[0];
    if (ix <= 0x31FFFFFFu) return one;
    const f32 z = x * x;
    f32 r = z * c[1] + c[2];
    r = z * r + c[3]; r = z * r + c[4]; r = z * r + c[5]; r = z * r + c[6]; r = z * r;
    const f32 a = z * r, e = a - x * y, h = z * c[7];
    if (ix <= 0x3E999999u) return one - (h - e);
    const f32 q = bf(ix > 0x3F480000u ? 0x3E900000u : ix - 0x01000000u);
    return (one - q) - ((h - q) - e);
}
f32 __real_func_00679D70(u32 iy, f32 x, f32 y);
f32 __wrap_func_00679D70(u32 iy, f32 x, f32 y) {
    const s32 hx = (s32)fb(x);
    const u32 ix = (u32)hx & 0x7FFFFFFFu;
    if (ix <= 0x317FFFFFu) return __real_func_00679D70(iy, x, y);
    const f32 *c = &KF(0x2674);              /* one, -1, pio4, pio4lo, T[12] ... */
    const int big = ix > 0x3F2CA13Fu;
    if (big) {
        if (hx < 0) { x = -x; y = -y; }
        x = (c[2] - x) + (c[3] - y);
        y = 0.0f;
    }
    const f32 z = x * x, w = z * z, s = z * x;
    f32 v = w * c[4] + c[6], r = w * c[5] + c[7];
    v = w * v + c[8];  r = w * r + c[9];
    v = w * v + c[10]; r = w * r + c[11];
    v = w * v + c[12]; r = w * r + c[13];
    v = w * v + c[14]; r = w * r + c[15];
    r = r + z * v;
    r = z * (s * r + y);
    r = (y + r) + s * c[16];
    const f32 t = x + r;
    if (big) {
        const f32 k = (f32)(s32)iy, sg = (f32)(1 - ((hx >> 30) & 2));
        f32 d = ee_div(t * t, t + k) - r;
        d = x - d;
        d = d + d;
        return sg * (k - d);
    }
    if (iy == 1) return t;
    const f32 a = ee_div(c[1], t), z1 = bf(fb(t) & ~0xFFFu), t1 = bf(fb(a) & ~0xFFFu);
    const f32 v1 = r - (z1 - x);
    return t1 + a * ((t1 * z1 + c[0]) + t1 * v1);
}
f32 __real_func_0067B2A0(f32 x);
f32 __wrap_func_0067B2A0(f32 x) { return (fb(x) & 0x7FFFFFFFu) <= 0x3F490FD8u ? ksin(x, 0.0f, 0) : __real_func_0067B2A0(x); }
f32 __real_func_0067B358(f32 x);
f32 __wrap_func_0067B358(f32 x) { return (fb(x) & 0x7FFFFFFFu) <= 0x3F490FDAu ? __wrap_func_00679D70(1, x, 0.0f) : __real_func_0067B358(x); }

typedef uint64_t __attribute__((may_alias)) u64a;
u32 __wrap_func_00680488(void) {
    u64a *const s = (u64a *)(uintptr_t)(*(volatile u32 *)0x0077F760u + 0xA8u);
    const uint64_t n = *s * *(const u64a *)0x0082DFA0u + 1u;
    *s = n;
    return (u32)(n >> 32) & 0x7FFFFFFFu;
}
