// Family template: *(s32*)self = 1; three f32 args stored at +4, +8, +C. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 a, f32 b, f32 c) {
    *(s32*)self = 1;
    *(f32*)(self + 4) = a;
    *(f32*)(self + 8) = b;
    *(f32*)(self + 0xC) = c;
}
