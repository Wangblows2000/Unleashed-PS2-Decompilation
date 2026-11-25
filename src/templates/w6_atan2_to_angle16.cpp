// Family template: converts the direction (x, z) of the vector argument to a 16-bit angle unit:
// (s32)(func_@A0@(-v.z, v.x) * 65536/(2*pi)) + 0x4000. That func_@A0@ is atan2f is TENTATIVE (two float
// arguments in $f12/$f13, float result). Constant 10430.378 (= 65536 / 2pi as float) is a .lit4 literal.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(f32 y, f32 x);
extern "C" s32 func_@SELF@(void* self, f32* v) {
    return (s32)(func_@A0@(-v[2], v[0]) * 10430.3779296875f) + 0x4000;
}
