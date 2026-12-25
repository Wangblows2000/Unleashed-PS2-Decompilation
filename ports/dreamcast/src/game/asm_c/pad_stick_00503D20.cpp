/* The pad's sticks as numbers, once an update: func_00503D20 (pad p; bytes +0x244 right x, y, +0x246 left x, y). CHANGED against the original.
 * The game steers (0x248B80, 0x267FC0) by the pair +0xA8: there each axis had its own dead zone and its own end (0.15, 0.75), made for the
 * Wii / PS2 sticks with their notches. On the Dreamcast's round stick that pinned the direction to forward / side within 9 degrees of an axis and
 * to the diagonal within 4 degrees of it. Here the dead zone and the end act on the stick's length, with the same two numbers: along an axis
 * the values are the original's, in between the direction is the stick's own.
 * For the same reason the bend of the direction around the eight notches goes: 0x248B80 turns an angle less than *0x871348 (512 = 2.8 degrees)
 * away from a notch by another 3/8, with a jump of one degree where that ends. 0x871348 has no other reader; 0 = no bend.
 * As in the original: the plain values (+0xA0; menus), the pair +0xB0, the right stick, the direction buttons (0x503AA0).
 * Verification: tests/asm_c/test_stick.sh. */
#include <stdint.h>
#include "ee_root.h"
typedef float f32; typedef uint8_t u8; typedef uint32_t u32;
#define F(o) (*(f32 *)(uintptr_t)(p + (o)))
#define K(a) (*(const f32 *)(uintptr_t)(a))
#define SH_INL static inline __attribute__((always_inline))
SH_INL f32 axis(u32 b) { return (f32)(int32_t)b * (1.0f / 128.0f) - 1.0f; }
SH_INL f32 scale(f32 len, f32 dead, f32 end) { return len <= dead ? 0.0f : len >= end ? 1.0f / len : (len - dead) / (end - dead) / len; }
SH_INL f32 one(f32 v, f32 dead, f32 end) {
    const f32 a = v < 0.0f ? -v : v, r = a <= dead ? 0.0f : a >= end ? 1.0f : (a - dead) / (end - dead);
    return v < 0.0f ? -r : r;
}
extern "C" void func_00503D20(u32 p) {   /* argmask: 1 0 0 - */
    const u8 *b = (const u8 *)(uintptr_t)(p + 0x244);
    if (!b[0x40]) return;
    *(u32 *)(uintptr_t)0x871348 = 0;
    const f32 x = axis(b[2]), y = axis(b[3]), len = ee_root(x * x + y * y);
    const f32 s = scale(len, K(0x872848), K(0x87284C)), t = scale(len, K(0x872850), K(0x872854));
    F(0xA0) = x;     F(0xA4) = -y;
    F(0xA8) = x * s; F(0xAC) = -(y * s);
    F(0xB0) = x * t; F(0xB4) = -(y * t);
    const f32 u = axis(b[0]), v = axis(b[1]);
    F(0xB8) = u; F(0xC0) = one(u, K(0x872858), K(0x87285C));
    F(0xC8) = u * scale(ee_root(u * u + v * v), K(0x872860), K(0x872864));
    F(0xBC) = y; F(0xC4) = y * s; F(0xCC) = y * t;   /* the right stick's y: the original stores the left one's */
}
