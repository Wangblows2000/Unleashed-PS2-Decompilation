#include "common.h"

struct Key {
    f32 t;
    s32 v;
    f32 ti;
    f32 to;
};

extern "C" void func_0051C600(Key* k, s32 n, f32 t, s32* out)
{
    u32 lo = 0;
    u32 hi = n;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) >> 1;
        if (!(t < k[mid].t)) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    Key* a = &k[lo];
    if (!((s32)lo < n - 1)) {
        *out = a->v;
        return;
    }
    f32 dt = a[1].t - a->t;
    f32 u = (t - a->t) / dt;
    s32 d = a[1].v - a->v;
    f32 A = (f32)(-d * 2) + dt * (a->to + a[1].ti);
    f32 B = (f32)(d * 3) - dt * (a[1].ti + 2.0f * a->to);
    *out = (s32)((f32)a->v + u * (dt * a->to + u * (B + A * u)));
}
