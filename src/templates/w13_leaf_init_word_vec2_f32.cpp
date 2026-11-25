// Family template: stores b at +0, copies v[0] and v[2] to +4 and +8, stores f at +0xC. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W13WV {
    u32 a;
    f32 x;
    f32 z;
    f32 f;
};
extern "C" void func_@SELF@(W13WV* self, u32 b, f32* v, f32 f) {
    self->a = b;
    self->x = v[0];
    self->z = v[2];
    self->f = f;
}
