// Family template: copy a 3-float vector into 3 consecutive float members at this+@N0@..
// (member-wise float copy). Members addressed by byte offset because the class layout is unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4VEC3
#define DEF_W4VEC3
struct W4Vec3 {
    f32 x, y, z;
};
#endif
extern "C" void func_@SELF@(u8* self, const W4Vec3* v) {
    *(f32*)(self + @N0@) = v->x;
    *(f32*)(self + @N1@) = v->y;
    *(f32*)(self + @N2@) = v->z;
}
