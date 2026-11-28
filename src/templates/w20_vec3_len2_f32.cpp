// Family template: f32 len2(const f32* v) = x*x + y*y + z*z.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(f32* v) {
    return v[0]*v[0] + v[1]*v[1] + v[2]*v[2];
}
