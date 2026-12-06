#include "common.h"
struct K_0051C500 { f32 t; f32 v; f32 in; f32 out; };
extern "C" void func_0051C500(K_0051C500* k, s32 n, f32 t, f32* out) {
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
    k += lo;
    if ((s32)lo >= n - 1) {
        *out = k->v;
    } else {
        f32 dt = k[1].t - k->t;
        f32 dv = k[1].v - k->v;
        f32 s = (t - k->t) / dt;
        f32 a = dt * (k->out + k[1].in) + -2.0f * dv;
        f32 b = k[1].in + 2.0f * k->out;
        f32 c = 3.0f * dv - dt * b + a * s;
        f32 d = dt * k->out + s * c;
        *out = k->v + s * d;
    }
}
