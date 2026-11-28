// Family template: out = in * s for four lanes. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* out, f32* in, f32 s) {
    f32 w = in[3] * s, z = in[2] * s, y = in[1] * s, x = in[0] * s;
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}
