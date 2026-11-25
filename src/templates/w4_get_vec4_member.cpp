// Family template: copy 4 consecutive float members at this+@N0@.. out to a 4-float vector
// (member-wise float copy). Members addressed by byte offset because the class layout is unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4VEC4
#define DEF_W4VEC4
struct W4Vec4 {
    f32 x, y, z, w;
};
#endif
extern "C" void func_@SELF@(W4Vec4* v, const u8* self) {
    v->x = *(const f32*)(self + @N0@);
    v->y = *(const f32*)(self + @N1@);
    v->z = *(const f32*)(self + @N2@);
    v->w = *(const f32*)(self + @N3@);
}
