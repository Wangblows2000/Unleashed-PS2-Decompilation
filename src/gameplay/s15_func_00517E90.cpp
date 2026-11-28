#include "common.h"
struct V { f32 x, y, z; };
extern "C" f32 func_00516E00(f32 x);
extern "C" f32 func_00517E90(V* a, V* b) {
    f32 dx = b->x - a->x;
    f32 dy = b->y - a->y;
    f32 dz = b->z - a->z;
    return func_00516E00(dx * dx + dy * dy + dz * dz);
}
