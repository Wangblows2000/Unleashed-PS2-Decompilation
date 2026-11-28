// Family template: return *(s32*)(self + a * 32 + @N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 a) {
    return *(s32*)((u8*)(a << 5) + (s32)self + @N0@);
}
