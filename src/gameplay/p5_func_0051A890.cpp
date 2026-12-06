#include "common.h"
struct Key {
    f32 t;
    f32 v[3];
};
extern "C" void func_0051A890(Key* k, s32 n, f32* out, f32 t) {
    u32 lo = 0;
    u32 hi = n;
    {
        while (hi - lo > 1) {
            u32 mid = (lo + hi) >> 1;
            if (!(t < k[mid].t)) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
    k += lo;
    if ((s32)lo >= (s32)(n - 1)) {
        out[0] = k[0].v[0];
        out[1] = k[0].v[1];
        out[2] = k[0].v[2];
    } else {
        f32 nt = k[1].t;
        f32 s = (t - nt) / (k[0].t - nt);
        f32 w = 1.0f - s;
        out[0] = k[0].v[0] * s + k[1].v[0] * w;
        out[1] = k[0].v[1] * s + k[1].v[1] * w;
        out[2] = k[0].v[2] * s + k[1].v[2] * w;
    }
}
