// Family template: store the float argument into a small-data global (`jr $ra; swc1 $f12, D($gp)`).
// @A0@ the global.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 D_@A0@;
extern "C" void func_@SELF@(f32 v) {
    D_@A0@ = v;
}
