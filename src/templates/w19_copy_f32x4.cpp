// Family template: copy four f32 from b to a, loading all first (high to low). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* a, f32* b) {
    f32 w = b[3], z = b[2], y = b[1], x = b[0];
    a[0] = x;
    a[1] = y;
    a[2] = z;
    a[3] = w;
}
