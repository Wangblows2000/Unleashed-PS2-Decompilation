#include "common.h"
struct V4 { f32 x, y, z, w; };
union R { f32 f; u32 u; };
extern "C" R func_002113F0(V4* a, V4* b) {
    u32 y = (a->y <= b->y) ? 4 : 0;
    u32 x = (a->x <= b->x) ? 8 : 0;
    u32 z = (a->z <= b->z) ? 2 : 0;
    u8 w = (a->w <= b->w) ? 1 : 0;
    R r;
    r.u = w | (z | (x | y));
    return r;
}
