// Family template: copy a 4-float vector into four consecutive float members at this+@N0@..@N3@
// (member-wise float copy).
// Real names unknown; the member is addressed by byte offset because the class layout is unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4VEC4
#define DEF_W4VEC4
struct W4Vec4 {
    f32 x, y, z, w;
};
#endif
extern "C" void func_@SELF@(u8* self, const W4Vec4* v) {
    *(f32*)(self + @N0@) = v->x;
    *(f32*)(self + @N1@) = v->y;
    *(f32*)(self + @N2@) = v->z;
    *(f32*)(self + @N3@) = v->w;
}
