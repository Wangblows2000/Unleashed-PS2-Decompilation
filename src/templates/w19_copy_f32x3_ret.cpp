// Family template: copies three floats from b to a (f32 v[3] struct), returns a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19V3_@SELF@ { f32 x, y, z; };
extern "C" W19V3_@SELF@* func_@SELF@(W19V3_@SELF@* a, const W19V3_@SELF@* b) {
    a->x = b->x; a->y = b->y; a->z = b->z;
    return a;
}
