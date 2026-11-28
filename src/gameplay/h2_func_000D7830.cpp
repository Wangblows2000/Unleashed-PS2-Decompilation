#include "common.h"
struct H2Vec7830 {
    f32 x;
    f32 y;
    f32 z;
};
extern "C" f32 func_00516E00(f32 v);
extern "C" f32 func_000D7830(H2Vec7830* a, H2Vec7830* b) {
    f32 dx = a->x - b->x;
    f32 dy = a->y - b->y;
    f32 dz = a->z - b->z;
    f32 s = dy * dy;
    s = s + dx * dx;
    return func_00516E00(s + dz * dz);
}
