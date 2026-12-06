// near miss: 17/29, load/sub scheduling order of the first six float loads differs
#include "common.h"
struct V2 { f32 x, y; };
extern "C" {
double func_0067A730(double v);
double func_00688688(f32 v);
f32 func_00689188(double v);
}
extern "C" f32 func_00988F00(void* self, V2* a, V2* b, V2* c) {
    f32 dy = b->y - a->y;
    f32 dx = b->x - a->x;
    f32 ey = c->y - a->y;
    f32 ex = c->x - a->x;
    f32 cr = dx * ey - dy * ex;
    f32 r = func_00689188(func_0067A730(func_00688688(cr)));
    return __rsqrt(r, dx * dx + dy * dy);
}
