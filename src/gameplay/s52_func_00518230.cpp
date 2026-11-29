#include "common.h"
struct V { f32 x, y, z, w; };
extern "C" void func_00518230(V* o, const f32* m, const V* v) {
    f32 vy = v->y, vx = v->x, vz = v->z;
    f32 y = m[13] + (m[1] * vx + m[5] * vy + m[9] * vz);
    f32 z = m[14] + (m[2] * vx + m[6] * vy + m[10] * vz);
    f32 x = m[12] + (m[0] * vx + m[4] * vy + m[8] * vz);
    o->x = x;
    o->y = y;
    o->z = z;
    o->w = 1.0f;
}
