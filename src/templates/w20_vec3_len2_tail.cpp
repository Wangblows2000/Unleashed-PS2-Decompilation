// Family template: tail calls func_@A0@ with y*y + x*x + z*z of a vec3.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(f32 v);
extern "C" f32 func_@SELF@(f32* p) {
    return func_@A0@(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);
}
