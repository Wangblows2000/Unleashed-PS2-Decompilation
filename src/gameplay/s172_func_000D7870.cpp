#include "common.h"
struct V { f32 x, y, z; };
extern "C" f32 func_00516E20(f32);
extern "C" f32 fabsf(f32);
extern "C" f32 func_000D7870(V* a, V* b, V* c) {
    f32 d = b->x * a->x + b->y * a->y + b->z * a->z;
    f32 bb = b->x * b->x + b->y * b->y + b->z * b->z;
    if (c) {
        f32 t = -d / bb;
        c->x = a->x + b->x * t;
        c->y = a->y + b->y * t;
        c->z = a->z + b->z * t;
    }
    f32 r = func_00516E20(bb);
    f32 ad = fabsf(d);
    return ad * r;
}
