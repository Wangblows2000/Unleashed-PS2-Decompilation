// Family template: D_@A0@ = a; D_@A1@ = b (small-data words).
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@;
extern u32 D_@A1@;
extern "C" void func_@SELF@(u32 a, u32 b) {
    D_@A0@ = a;
    D_@A1@ = b;
}
