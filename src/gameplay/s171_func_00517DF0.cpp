#include "common.h"
struct V517DF0 { f32 x, y, z; };
extern "C" void func_00517DF0(V517DF0* o, const V517DF0* a, const V517DF0* b) {
    f32 bz = b->z, ax = a->x, bx = b->x, ay = a->y, by = b->y, az = a->z;
    o->x = ay * bz - az * by;
    o->y = az * bx - ax * bz;
    o->z = ax * by - ay * bx;
}
