#include "common.h"
struct A { char pad[0x384]; f32 y; f32 x; char pad2[0x6C]; f32 k; };
extern "C" f32 func_00182EB0(A* a) {
    if (a->x == 0.0f || a->y == 0.0f) return 0.0f;
    return a->k * (a->x / (a->y * a->y));
}
