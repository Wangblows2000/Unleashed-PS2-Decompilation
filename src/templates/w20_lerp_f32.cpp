// Family template: f32 lerp(a, b, t) = a + t*(b-a).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(f32 a, f32 b, f32 t) {
    return a + t * (b - a);
}
