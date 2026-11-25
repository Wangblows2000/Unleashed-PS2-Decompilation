// Family template: 3-component float dot product `a.x*b.x + a.y*b.y + a.z*b.z` (the compiler emits the
// mula y / madda x / madd z sequence). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W12_VEC3
#define DEF_W12_VEC3
struct W12Vec3 { f32 x, y, z; };
#endif
extern "C" f32 func_@SELF@(const W12Vec3& a, const W12Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
