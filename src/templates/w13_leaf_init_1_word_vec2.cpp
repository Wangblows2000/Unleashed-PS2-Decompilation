// Family template: stores 1 at +0, b at +4, copies v[0] and v[2] to +8 and +0xC. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13OWV {
    s32 one;
    u32 a;
    f32 x;
    f32 z;
};
extern "C" void func_@SELF@(W13OWV* self, u32 b, f32* v) {
    self->one = 1;
    self->a = b;
    self->x = v[0];
    self->z = v[2];
}
