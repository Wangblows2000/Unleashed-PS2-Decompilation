// Family template: *(s32*)self = a; copy three f32 from c to self+4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, f32* c) {
    *(s32*)self = a;
    *(f32*)(self + 4) = c[0];
    *(f32*)(self + 8) = c[1];
    *(f32*)(self + 0xC) = c[2];
}
