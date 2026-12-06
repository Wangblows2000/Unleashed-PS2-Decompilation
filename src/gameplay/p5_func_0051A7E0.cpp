#include "common.h"

struct Key {
    f32 x;
    f32 y;
};

extern "C" void func_0051A7E0(Key* tbl, s32 n, f32 x, f32* out) {
    s32 lo = 0;
    u32 hi = n;
    while (hi - lo > 1) {
        u32 mid = (lo + hi) >> 1;
        if (x >= tbl[mid].x) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    Key* p = &tbl[lo];
    if (lo >= n - 1) {
        *out = p->y;
    } else {
        f32 t = (x - p[1].x) / (p[0].x - p[1].x);
        *out = p[0].y * t + p[1].y * (1.0f - t);
    }
}
