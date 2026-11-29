#include "common.h"
struct Q { f32 x, y, z, w; };
extern "C" void func_00516E70(Q* o, const Q* a, const Q* b) {
    f32 x1 = a->x, y1 = a->y, z1 = a->z, w1 = a->w;
    f32 x2 = b->x, y2 = b->y, z2 = b->z, w2 = b->w;
    o->x = w1 * x2 + x1 * w2 + y1 * z2 - z1 * y2;
    o->y = w1 * y2 - x1 * z2 + y1 * w2 + z1 * x2;
    o->z = w1 * z2 + x1 * y2 - y1 * x2 + z1 * w2;
    o->w = w1 * w2 - x1 * x2 - y1 * y2 - z1 * z2;
}
