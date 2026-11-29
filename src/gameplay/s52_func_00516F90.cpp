#include "common.h"
struct Q { f32 x, y, z, w; };
extern "C" s32 func_00516F90(Q* o, const Q* a) {
    f32 y = a->y, x = a->x, z = a->z;
    f32 s = x * x + y * y + z * z + a->w * a->w;
    f32 r = -1.0f / s;
    if (s == 0.0f) {
        o->x = 0.0f;
        o->y = 0.0f;
        o->z = 0.0f;
        o->w = 0.0f;
        return 0;
    }
    o->x = x * r;
    o->y = a->y * r;
    o->z = a->z * r;
    o->w = -a->w * r;
    return 0;
}
