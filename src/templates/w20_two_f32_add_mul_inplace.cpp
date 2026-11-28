// Family template: *a = G0 * (*a + G2); *b = G1 * (*b + G3) with float globals.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@[];
extern f32 D_@A1@[];
extern f32 D_@A2@[];
extern f32 D_@A3@[];
extern "C" void func_@SELF@(f32* a, f32* b) {
    *a = D_@A0@[0] * (*a + D_@A2@[0]);
    *b = D_@A1@[0] * (*b + D_@A3@[0]);
}
