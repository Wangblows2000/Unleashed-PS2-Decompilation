/* func_0061E8A0 (gsk, segment, triangle, corners of the segment, of the triangle, in a plane, last corner) -- Havok, nearest points: a
 * segment against a triangle, one of them loses a corner. Points of 16 bytes, their sources + 0x40. Returns 0: the segment lost one,
 * 1: they cut each other, 2: the triangle lost one. gsk: normal + 0x120, direction + 0x160, + 0x174 the last corner.
 * Test: tests/asm_c/test_gsktri.sh. */
#include "hk_call.h"
extern "C" { u32 func_0061E250(u32, u32, u32, u32); u32 func_00634760(u32, u32, u32, u32, u32); }
#ifdef __sh__
#define LOC
#else
#define LOC static   /* host test: below 4 GB */
#endif
static __attribute__((noinline)) void cpy(u32 d, u32 s) { for (int k = 4; k; k--, d += 4, s += 4) U32(d) = U32(s); }
static __attribute__((noinline)) void swp(u32 d, u32 s) { for (int k = 4; k; k--, d += 4, s += 4) { const u32 v = U32(d); U32(d) = U32(s); U32(s) = v; } }
static __attribute__((noinline)) void diff(f32 *d, const f32 *a, const f32 *b) { for (int k = 4; k; k--) *d++ = *a++ - *b++; }
/* p over the plane through o */
static __attribute__((noinline)) f32 over(const f32 *n, const f32 *p, const f32 *o) { return (n[0] * (p[0] - o[0]) + n[1] * (p[1] - o[1])) + n[2] * (p[2] - o[2]); }
/* does the segment cut the triangle where it goes through its plane? */
static __attribute__((noinline)) bool cuts(u32 g, const f32 *a, u32 b, f32 s0, f32 s1) {
    LOC f32 p[4] __attribute__((aligned(16))); const f32 t = s0 / (s0 - s1), u = 1.0f - t;
    for (int k = 0; k < 4; k++) p[k] = u * a[k] + t * a[k + 4];
    return func_0061E250(g, P(p), b, 0) == 14;
}
extern "C" u32 func_0061E8A0(u32 g, u32 a, u32 b, u32 na, u32 nb, u32 flat, u32 last) {   /* argmask: 7 0 0 - */
    const f32 *A = FP(a), *B = FP(b);
    if ((signed char)flat) {
        LOC f32 e1[4] __attribute__((aligned(16))), e0[4] __attribute__((aligned(16))); f32 n[3];
        diff(e1, B + 4, B + 8); diff(e0, B, B + 8);
        n[0] = e1[1] * e0[2] - e1[2] * e0[1]; n[1] = e1[2] * e0[0] - e1[0] * e0[2]; n[2] = e1[0] * e0[1] - e1[1] * e0[0];
        const f32 s0 = over(n, A, B), s1 = over(n, A + 4, B);
        if ((s0 < 0.0f) != (s1 < 0.0f)) { if (cuts(g, A, b, s0, s1)) return 1; }
        else {
            if (!(fabsf(s0) <= fabsf(s1))) { swp(a, a + 16); swp(a + 0x40, a + 0x50); }
            if (func_0061E250(g, a, b, 8) == 14) { U32(na)--; return 0; }
        }
        LOC f32 d[4] __attribute__((aligned(16))), r1[12] __attribute__((aligned(16))), r0[12] __attribute__((aligned(16)));
        diff(d, A + 4, A); func_00634760(a, P(d), b + 32, P(e1), P(r1)); func_00634760(a, P(d), b + 32, P(e0), P(r0));
        const u32 i = r1[8] <= r0[8] ? 0 : 16; cpy(b + i, b + 32); cpy(b + 0x40 + i, b + 0x60); U32(nb)--; return 2;
    }
    const f32 *v = FP(g + 0x160); const f32 ox = v[0], oy = v[1], oz = v[2], s1 = over(FP(g + 0x120), A + 4, B), s0 = over(FP(g + 0x120), A, B);
    if (s0 * s1 < 0.0f && cuts(g, A, b, s0, s1)) return 1;
    const u32 r = func_0061E250(g, a + 16, b, 0); int go;   /* the corner that goes: 0, 1 or 2 */
    if (r == 14) { U32(na)--; cpy(a, a + 16); cpy(a + 0x40, a + 0x50); U32(g + 0x174) = last; return 0; }
    if (r == 10) go = 1;
    else if (r == 12) go = 2;
    else if (r == 8) go = (v[1] - oy) * oz <= (v[2] - oz) * oy ? 1 : 2;
    else if (r == 4) go = (v[2] - oz) * ox <= (v[0] - ox) * oz ? 2 : 0;
    else if (r == 2) go = (v[0] - ox) * oy <= (v[1] - oy) * ox ? 0 : 1;
    else go = 0;
    U32(nb)--; if (go < 2) { cpy(b + 16 * go, b + 32); cpy(b + 0x40 + 16 * go, b + 0x60); }
    return 2;
}
