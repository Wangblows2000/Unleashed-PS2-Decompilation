// Family template: return *(s32*)(self + i * 96 + @N0@) != 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 i) {
    u8* p = (u8*)(i * 96) + (s32)self;
    return *(s32*)(p + @N0@) != 0;
}
