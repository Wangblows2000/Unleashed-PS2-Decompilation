#include "common.h"
struct Q { f32 a, b, c, d; Q() {} Q(const Q& o) { a = o.a; b = o.b; c = o.c; d = o.d; } };
extern "C" Q func_00517780(f32 x, f32 y, f32 z, int n);
extern "C" Q func_001F8B20(f32 s, f32* v) {
    Q t = func_00517780(v[0], v[1], v[2], (int)(s * 10430.378f));
    return t;
}
