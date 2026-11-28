// Family template: *a = D_@A0@; *b = D_@A1@ (float globals loaded via lui/lwc1).
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@[];
extern f32 D_@A1@[];
extern "C" void func_@SELF@(f32* a, f32* b) {
    *a = D_@A0@[0];
    *b = D_@A1@[0];
}
