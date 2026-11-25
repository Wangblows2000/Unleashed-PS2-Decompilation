// Family template: multiplies *a by D_@A0@[0] and *b by D_@A0@[1] (float data, not small data). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@[];
extern "C" void func_@SELF@(f32* a, f32* b) {
    *a = *a * D_@A0@[0];
    *b = *b * D_@A0@[1];
}
