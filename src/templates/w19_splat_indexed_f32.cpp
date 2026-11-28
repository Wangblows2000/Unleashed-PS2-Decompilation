// Family template: out[0..3] = in[c] (f32 index). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* out, f32* in, s32 c) {
    f32 v = in[c];
    out[0] = v;
    out[1] = v;
    out[2] = v;
    out[3] = v;
}
