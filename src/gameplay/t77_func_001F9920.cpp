#include "common.h"
static inline f32 fab(f32 x) { return x < 0.0f ? -x : x; }
static inline f32 fab2(f32 x) { if (x < 0.0f) x = -x; return x; }
extern "C" void func_001F9920(f32* out, f32 a, f32 b, f32 c, f32 lim, f32 k, f32 dt) {
    f32 t = lim * ((b - a) / c);
    f32 al = fab(lim);
    f32 at = fab(t);
    if (at > al) t = (t > 0.0f) ? lim : -lim;
    f32 cur = *out;
    f32 step = k * dt;
    f32 d = cur - t;
    if (cur > t) {
        if (d > step) *out = cur - step; else *out = t;
    } else {
        if (-d > step) *out = cur + step; else *out = t;
    }
    if (fab2(*out) > fab(t)) *out = t;
}
