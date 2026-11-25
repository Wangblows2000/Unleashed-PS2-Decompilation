// Family template: `*dst = *src;` for a 3-float vector (member-wise float copy). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4VEC3
#define DEF_W4VEC3
struct W4Vec3 {
    f32 x, y, z;
};
#endif
extern "C" void func_@SELF@(W4Vec3* dst, const W4Vec3* src) {
    *dst = *src;
}
