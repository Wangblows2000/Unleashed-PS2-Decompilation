#include "common.h"
extern "C" int func_00167510(int, void*, void*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 D_00872F28;
class B { public: virtual void v0(); char p0[272]; int h; char p1[3300]; f32 w; char p2[8]; u32 n; u8 fl; char p3[3]; int e10; f32 e14; };
static inline f32 G(B* s) {
    int a; f32 b;
    if (func_00167510(s->h, &a, &b, 0x134)) return b * func_00167660(a);
    return D_00872F28;
}
extern "C" void func_001D9C10(B* s) {
    s->fl = 1;
    s->e10 = 1;
    s->e14 = G(s);
    f32 f20 = -G(s);
    f32 lim = (f32)s->n * G(s);
    f32 v = s->w + f20;
    f32 t = (lim < v) ? lim : v; s->w = (0.0f > t) ? 0.0f : t;
}
