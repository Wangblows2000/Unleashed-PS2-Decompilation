// Family template: return *(s32*)(self + b * 48 + @N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, s32 b) {
    return *(s32*)((u8*)(b * 48) + (s32)self + @N0@);
}
