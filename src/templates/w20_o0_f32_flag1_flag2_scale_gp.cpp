// Family template (-O0): dead (flags & 1) test, then if (flags & 2) x = x * D_@A0@; return x.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 D_@A0@;
extern "C" f32 func_@SELF@(f32 x, u32 f) {
    if (f & 1) {}
    if (f & 2) x = x * D_@A0@;
    return x;
}
