// Family template: *(f32*)(self + a * 4 + @N0@) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, f32 x) {
    *(f32*)((u8*)(a * 4) + (s32)self + @N0@) = x;
}
