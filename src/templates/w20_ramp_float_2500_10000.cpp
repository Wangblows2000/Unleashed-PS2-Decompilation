// Family template: x < 2500 ? 0 : (x - 2500) / 10000 (float constants built from ints). No placeholders.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(f32 x) {
    f32 d = 2500;
    if (x < d) return 0.0f;
    return (x - d) / (f32)10000;
}
