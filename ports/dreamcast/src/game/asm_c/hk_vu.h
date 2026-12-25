/* shared by the native Havok solver parts (hk_*.cpp): float reads that step a pointer, EE / VU division */
#ifndef HK_VU_H
#define HK_VU_H
#include <math.h>
#include <stdint.h>
#include <string.h>
typedef uint32_t u32; typedef int32_t s32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define FP(a) ((f32 *)(uintptr_t)(u32)(a))
#define U32(p) (*(u32 *)(uintptr_t)(p))
#define U16(p) (*(uint16_t *)(uintptr_t)(p))
#define U8(p) (*(uint8_t *)(uintptr_t)(p))
#define IN static inline __attribute__((always_inline))
union fu { f32 f; u32 u; };
IN u32 bits(f32 f) { fu x; x.f = f; return x.u; }
IN f32 fl(u32 u) { fu x; x.u = u; return x.f; }
IN bool zero(f32 f) { return !(bits(f) & 0x7F800000u); }
/* a zero divisor gives the largest number, an overflow too */
IN f32 sat(f32 q) { const u32 u = bits(q); return __builtin_expect((u & 0x7F800000u) == 0x7F800000u, 0) ? fl((u & 0x80000000u) | 0x7F7FFFFFu) : q; }
IN f32 divf(f32 a, f32 b) {
    if (__builtin_expect(zero(b), 0)) return fl(((bits(a) ^ bits(b)) & 0x80000000u) | 0x7F7FFFFFu);
    return sat(a / b);
}
IN f32 rsqrt1(f32 b) { return __builtin_expect(zero(b), 0) ? fl(0x7F7FFFFFu) : sat(1.0f / __builtin_sqrtf(fabsf(b))); }   /* VRSQRT of 1 */
IN void cp4(f32 *d, const f32 *s) {
    u32 *x = (u32 *)d; const u32 *y = (const u32 *)s; const u32 a = y[0], b = y[1], c = y[2], e = y[3]; x[0] = a; x[1] = b; x[2] = c; x[3] = e;
}
/* SH-4 has no float access with a displacement; GCC, seeing constant offsets, keeps a pointer to every field on the stack */
#define HOLD(p) __asm__("" : "+r"(p))
template <class T> IN T *at(T *p, int n) { HOLD(p); p += n; HOLD(p); return p; }
IN f32 ld(const f32 *&p) { const f32 v = *p++; HOLD(p); return v; }
IN void st(f32 *&p, f32 v) { *p++ = v; HOLD(p); }
IN void skip(const f32 *&p, int n) { p += n; HOLD(p); }
struct v3 { f32 x, y, z; };
IN v3 cross(v3 a, v3 b) { v3 r = { a.y * b.z - b.y * a.z, a.z * b.x - b.z * a.x, a.x * b.y - b.x * a.y }; return r; }
IN f32 len2(v3 v) { return (v.x * v.x + v.y * v.y) + v.z * v.z; }
#endif
