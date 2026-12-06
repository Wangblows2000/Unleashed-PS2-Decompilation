#include "common.h"
struct Key_0051B010 {
    f32 t;
    f32 v;
    f32 a;
    f32 b;
    f32 c;
    f32 d;
};
extern "C" f32 func_0051ADF0(f32 t0, f32 c0, f32 t1, f32 a1, f32 t);
extern "C" void func_0051B010(Key_0051B010* keys, u32 n, f32* out, f32 t) {
    u32 lo = 0;
    s32 hi = n;
    Key_0051B010* k;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) >> 1;
        if (!(t < keys[mid].t)) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    k = &keys[lo];
    if (!((s32)lo < (s32)(n - 1))) {
        *out = k->v;
    } else {
        Key_0051B010* k1;
        f32 u, v0, out0, e, f;
        k1 = k + 1;
        u = func_0051ADF0(k->t, k->c, k1->t, k1->a, t);
        v0 = k->v;
        out0 = k->d;
        e = k1->b - out0;
        f = e + (k1->v - v0);
        { f32 c3 = -2.0f * f - e; *out = v0 + u * (u * (3.0f * (f - out0) + c3 * u) + 3.0f * out0); }
    }
}
