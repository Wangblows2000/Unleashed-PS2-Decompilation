#include "common.h"
extern "C" void func_001F97F0(f32* p, f32 t, f32 a, f32 b) {
    f32 v = *p;
    f32 s = a * b;
    f32 d = v - t;
    if (v > t) {
        if (d > s) *p = v - s;
        else *p = t;
    } else {
        d = -d;
        if (d > s) *p = v + s;
        else *p = t;
    }
}
