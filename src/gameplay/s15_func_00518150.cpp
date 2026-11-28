#include "common.h"
struct V { f32 x, y, z, w; };
extern "C" void func_00518150(V* o, V* a, V* b) {
    f32 y = a->y + b->y;
    f32 x = a->x + b->x;
    f32 z = a->z + b->z;
    o->x = x;
    o->y = y;
    o->z = z;
    o->w = 1.0f;
}
