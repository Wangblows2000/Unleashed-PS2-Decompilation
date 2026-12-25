/* func_00603330 (box pair, largest distance) -- Havok: distances of two boxes along the 15 separating axes. 1: one is over its limit.
 * Pair: rotation rows +0x20, half sizes a +0x60, b +0x70, limits of the edge axes +0x80, centre of the other box in a +0xC0, in b +0xD0;
 * out: along the axes of a +0xE0, of b +0xF0, along edge i of a x edge j of b +0x100 + 16 i (an axis of no length: far below zero).
 * Limits at 0x826EC0: largest 1 / length, that value.
 * Verification: tests/asm_c/test_hkbox.sh (translated original against this, host). */
#pragma GCC optimize("Os", "no-ivopts")
#include "hk_vu.h"
/* distances along a box's own axes: |centre| - (sizes of the other over the rotation + own sizes) */
static __attribute__((noinline)) bool faces(const f32 *t, const f32 *h, const f32 *g, const f32 *a, int step, int lane, const f32 *max, f32 *o) {
    const f32 gx = ld(g), gy = ld(g), gz = *g; f32 v[4]; f32 *d = v;
    for (int i = 3; i; i--) {
        const f32 *q = a; f32 e = gx * *q; q = at(q, step); e = e + gy * *q; q = at(q, step); e = e + gz * *q; a = at(a, lane);
        e = e + ld(h); e = fabsf(ld(t)) - e; if (ld(max) < e) return true;
        st(d, e);
    }
    *d = fabsf(*t) - *h; cp4(o, v); return false;
}
extern "C" u32 func_00603330(u32 s, u32 maxd) {   /* argmask: 2 0 0 - */
    f32 a[3][3]; const f32 *r = FP(s + 0x20), *ha = FP(s + 0x60), *hb = FP(s + 0x70), *c = FP(s + 0xC0), *max = FP(maxd);
    { f32 *o = a[0]; for (int j = 3; j; j--) { for (int k = 3; k; k--) st(o, fabsf(ld(r))); skip(r, 1); } r = FP(s + 0x20); }
    if (faces(c, ha, hb, a[0], 3, 1, max, FP(s + 0xE0)) || faces(FP(s + 0xD0), hb, ha, a[0], 1, 3, max, FP(s + 0xF0))) return 1;
    f32 *o = FP(s + 0x100);
    for (int i = 0; i < 3; i++) {
        const int p = i == 2 ? 0 : i + 1, q = 3 - i - p; const f32 cp = c[p], cq = c[q], hp = ha[p], hq = ha[q], *lim = FP(s + 0x80); f32 v[3]; f32 *d = v;
        for (int j = 0; j < 3; j++) {
            const int k = j ? 0 : 1, l = j == 2 ? 1 : 2; const f32 rp = r[4 * j + p], rq = r[4 * j + q];   /* k, l: the other two edges of b */
            f32 w = 1.0f / __builtin_sqrtf(0x1p-23f + (rq * rq + rp * rp)); const f32 n = fabsf(cq * rp - cp * rq), in = a[j][q] * hp + a[j][p] * hq;
            const f32 x = a[l][i] * hb[k], y = a[k][i] * hb[l], e = i == 2 && j == 1 ? (y + in) + x : (x + in) + y; f32 z = w * (n - e);
            if (ld(lim) < z) return 1;
            if (!(w <= *FP(0x826EC0u))) z = *FP(0x826EC8u);
            st(d, z);
        }
        d = at(d, -3); const f32 x = d[0], y = d[1], z = d[2]; st(o, x); st(o, y); st(o, z); st(o, 0.0f);
    }
    return 0;
}
