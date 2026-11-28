#include "common.h"
struct V { f32 x, y, z, w; };
extern "C" void func_00518200(V* o, V* a, f32 s) {
    f32 x = a->x * s;
    f32 y = a->y * s;
    f32 z = a->z * s;
    o->x = x; o->y = y; o->z = z;
    o->w = 1.0f;
}
