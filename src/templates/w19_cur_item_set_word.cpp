// Family template: item = ((u8**)*(s32*)(self+@N0@))[*(s32*)(self+@N1@)]; *(s32*)(item+0x38) = a. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a) {
    u8* item = ((u8**)*(s32*)(self + @N0@))[*(s32*)(self + @N1@)];
    *(s32*)(item + 0x38) = a;
}
