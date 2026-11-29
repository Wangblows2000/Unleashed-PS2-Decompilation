#include "common.h"
struct V { f32 x, y, z; };
extern "C" f32 func_00516E20(f32 s);
extern "C" s32 func_00517F30(V* o, const V* a) {
    f32 s = a->x * a->x + a->y * a->y + a->z * a->z;
    if (s == 0.0f) {
        o->x = 0.0f;
        o->y = 0.0f;
        o->z = 0.0f;
        return 0;
    }
    f32 r = func_00516E20(s);
    o->x = a->x * r;
    o->y = a->y * r;
    o->z = a->z * r;
    return 1;
}
