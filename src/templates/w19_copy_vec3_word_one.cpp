// Family template: copy three f32 from b to self, then *(s32*)(self+0xC) = 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(f32* self, f32* b) {
    self[0] = b[0];
    self[1] = b[1];
    self[2] = b[2];
    *(s32*)(self + 3) = 1;
}
