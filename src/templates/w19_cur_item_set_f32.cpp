// Family template: item = ((u8**)*(s32*)(self+@N0@))[*(s32*)(self+@N1@)]; *(f32*)(item+8) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    u8* item = ((u8**)*(s32*)(self + @N0@))[*(s32*)(self + @N1@)];
    *(f32*)(item + 8) = x;
}
