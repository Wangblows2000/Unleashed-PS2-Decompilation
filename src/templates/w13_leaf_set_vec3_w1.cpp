// Family template: stores x, y, z and 1.0f into four consecutive floats at +0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};
extern "C" void func_@SELF@(W13Vec4* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = 1.0f;
}
