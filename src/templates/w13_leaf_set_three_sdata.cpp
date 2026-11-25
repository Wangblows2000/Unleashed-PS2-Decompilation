// Family template: stores its two arguments into the small-data words D_@A0@ and D_@A1@ and clears D_@A2@. Real
// names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u32 D_@A0@;
extern u32 D_@A1@;
extern u32 D_@A2@;
extern "C" void func_@SELF@(u32 a, u32 b) {
    D_@A0@ = a;
    D_@A1@ = b;
    D_@A2@ = 0;
}
