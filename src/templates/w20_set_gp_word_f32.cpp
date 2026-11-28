// Family template: D_@A0@ = a; D_@A1@ = f (small-data word and float).
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@;
extern f32 D_@A1@;
extern "C" void func_@SELF@(u32 a, f32 f) {
    D_@A0@ = a;
    D_@A1@ = f;
}
