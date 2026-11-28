// Family template: store one f32 argument to all four lanes. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* out, f32 a) {
    out[0] = a;
    out[1] = a;
    out[2] = a;
    out[3] = a;
}
