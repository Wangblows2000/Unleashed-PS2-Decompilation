#include "common.h"
struct Col { union { u8 c[4]; u32 w; }; Col() {} Col(const Col& o) : w(o.w) {} };
struct Key { int t; Col col; };
extern "C" Col func_0028B850(const Key* a, const Key* b, f32 time) {
    Col ca = a->col;
    Col cb = b->col;
    int d = b->t - a->t;
    f32 r;
    if (d <= 0) r = 0.0f;
    else r = (time - a->t) / (f32)d;
    f32 inv = 1.0f - r;
    Col res;
    for (int i = 0; i < 4; i++) res.c[i] = ca.c[i] * inv + cb.c[i] * r;
    return res;
}
