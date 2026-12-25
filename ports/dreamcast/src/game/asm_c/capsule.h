/* Shared by the capsule natives (capsule_tri_006331D0, capsule_tri_00566950, capsule_gap_00632E60, capsule_pair_00564CC0): points are four floats.
 * Sums and products in the originals' order, each rounded. */
#pragma once
#include "ee_root.h"
#include "ic.h"
#include <string.h>
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define W(a) (*(const u32 *)(uintptr_t)(a))
#define F(a) (*(const f32 *)(uintptr_t)(a))
#define FP(a) ((f32 *)(uintptr_t)(a))
#define CAP_INL static inline __attribute__((always_inline))
#ifdef __sh__
#define CAP_BUF
#else
#define CAP_BUF static   /* 32-bit addresses in the host test */
#endif
#define CAP_FAR 0x7F7FFFEEu   /* "no contact" distance of the original */
extern "C" u32 func_00634760(u32, u32, u32, u32, u32);   /* closest points of two segments (native: src/platform/dc_gskfeat.c) */
CAP_INL f32 cap_f(u32 u) { f32 f; memcpy(&f, &u, 4); return f; }
CAP_INL u32 cap_u(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
CAP_INL f32 cap_sat(f32 q) { const u32 u = cap_u(q); return __builtin_expect((u & 0x7F800000u) == 0x7F800000u, 0) ? cap_f((u & 0x80000000u) | 0x7F7FFFFFu) : q; }
/* div.s and rsqrt.s of 1: a zero divisor gives the largest float */
CAP_INL f32 cap_div(f32 a, f32 b) {
    const u32 ub = cap_u(b);
    if (__builtin_expect(!(ub & 0x7F800000u), 0)) return cap_f(((cap_u(a) ^ ub) & 0x80000000u) | 0x7F7FFFFFu);
    return cap_sat(a / b);
}
CAP_INL f32 cap_rsqrt(f32 b) {
    if (__builtin_expect(!(cap_u(b) & 0x7F800000u), 0)) return cap_f(0x7F7FFFFFu);
    return cap_sat(1.0f / ee_root(b));
}
CAP_INL f32 cap_sq(f32 x, f32 y, f32 z) { return x * x + y * y + z * z; }
/* n local points through a matrix (three columns and a translation, four floats each) */
static __attribute__((noinline, unused)) void cap_xform(f32 *d, const f32 *v, const f32 *m, int n) {
    do {
        const f32 x = v[0], y = v[1], z = v[2];
        d[0] = m[12] + (x * m[0] + y * m[4] + z * m[8]);
        d[1] = m[13] + (x * m[1] + y * m[5] + z * m[9]);
        d[2] = m[14] + (x * m[2] + y * m[6] + z * m[10]);
        d[3] = 0.0f;
        v += 4; d += 4;
    } while (--n);
}
