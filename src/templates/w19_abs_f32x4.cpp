// Family template: out = fabsf(in) for four f32 lanes (compiler intrinsic abs.s). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_@SELF@(f32* out, f32* in) {
    out[0] = fabsf(in[0]);
    out[1] = fabsf(in[1]);
    out[2] = fabsf(in[2]);
    out[3] = fabsf(in[3]);
}
