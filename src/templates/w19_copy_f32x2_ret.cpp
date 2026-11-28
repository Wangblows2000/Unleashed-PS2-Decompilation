// Family template: copies two floats from b to a, returns a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32* func_@SELF@(f32* a, f32* b) {
    a[0] = b[0]; a[1] = b[1];
    return a;
}
