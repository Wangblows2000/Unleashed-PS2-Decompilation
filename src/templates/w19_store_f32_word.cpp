// Family template: *(f32*)self = x; *(s32*)(self+4) = a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, f32 x) {
    *(f32*)self = x;
    *(s32*)(self + 4) = a;
}
