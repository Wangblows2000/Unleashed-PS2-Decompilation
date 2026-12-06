// near miss: 6/37, original rsqrt block unscheduled (inlined asm helper); C scheduler moves it
#include "common.h"
struct V4 { f32 x, y, z, w; };
extern "C" s32 func_00516EF0(V4* o, const V4* v) {
    f32 l = v->x * v->x + v->y * v->y + v->z * v->z + v->w * v->w;
    f32 r = __rsqrt(1.0f, l);
    if (l == 0.0f) {
        s32* p = (s32*)o;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        return 0;
    }
    o->x = v->x * r;
    o->y = v->y * r;
    o->z = v->z * r;
    o->w = v->w * r;
    return 1;
}
