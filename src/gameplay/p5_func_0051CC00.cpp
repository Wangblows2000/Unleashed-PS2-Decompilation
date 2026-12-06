#include "common.h"

struct Key_0051CC00 {
    f32 t;
    f32 a;
    f32 b;
};

extern "C" void func_0051CC00(Key_0051CC00* k, u32 n, f32* out, f32 x) {
    u32 lo = 0;
    s32 hi = n;
    while (hi - lo > 1) {
        {
            u32 mid = (lo + hi) >> 1;
            if (!(x < k[mid].t)) {
                lo = mid;
            } else {
                hi = mid;
            }
        }
    }
    Key_0051CC00* p = &k[lo];
    if (!((s32)lo < (s32)(n - 1))) {
        out[0] = p->a;
        out[1] = p->b;
    } else {
        f32 t = (x - p[1].t) / (p[0].t - p[1].t);
        f32 u = 1.0f - t;
        out[0] = p[0].a * t + p[1].a * u;
        out[1] = p[0].b * t + p[1].b * u;
    }
}
