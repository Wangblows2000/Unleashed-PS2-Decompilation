#include "common.h"
struct Key28B { s32 time; f32 v; f32 f8; f32 fC; f32 f10; };
extern "C" void func_0028BCA0(f32*, int, int, Key28B**);
extern "C" void func_0028B710(int* out, int a1, int a2, Key28B** a3, Key28B** t0, f32 f) {
    f32 a, b;
    func_0028BCA0(&a, a1, a2, a3);
    func_0028BCA0(&b, a1, a2, t0);
    Key28B* k = *a3;
    int lo = k->time;
    int d = (*t0)->time - lo;
    f32 t;
    if (d <= 0) {
        t = 0.0f;
    } else {
        t = (f - (f32)lo) / (f32)d;
    }
    f32 t2 = t * t;
    f32 m0 = k->fC;
    f32 m1 = k->f10;
    f32 fd = (f32)d;
    f32 c3 = -2.0f * (b - a) + fd * (m0 + m1);
    f32 c2 = 3.0f * (b - a) - fd * (m1 + 2.0f * m0);
    f32 c1 = fd * m0;
    f32 r = a + (c3 * (t2 * t) + c2 * t2 + c1 * t);
    *out = *(int*)&r;
}
