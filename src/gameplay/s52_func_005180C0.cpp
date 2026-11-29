#include "common.h"
struct V { f32 x, y, z; };
extern "C" void func_005180C0(V* o, const f32* m, const V* v) {
    f32 vy = v->y, vx = v->x, vz = v->z;
    f32 y = m[1] * vx + m[5] * vy + m[9] * vz;
    f32 z = m[2] * vx + m[6] * vy + m[10] * vz;
    f32 x = m[0] * vx + m[4] * vy + m[8] * vz;
    o->x = x;
    o->y = y;
    o->z = z;
}
