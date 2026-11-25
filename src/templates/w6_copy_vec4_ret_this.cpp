// Family template: member-wise copy of four floats (x, y, z, w) from `o`, returning `this`
// (operator=-like). Class unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W6V4
#define DEF_W6V4
struct W6Vec4 {
    f32 x, y, z, w;
};
#endif
extern "C" W6Vec4* func_@SELF@(W6Vec4* self, const W6Vec4* o) {
    self->x = o->x;
    self->y = o->y;
    self->z = o->z;
    self->w = o->w;
    return self;
}
