#include "common.h"
struct V { f32 x, y, z; };
extern "C" f32 func_00517EF0(V* a, V* b) {
    f32 dx = b->x - a->x;
    f32 dy = b->y - a->y;
    f32 dz = b->z - a->z;
    return dx * dx + dy * dy + dz * dz;
}
