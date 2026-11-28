// Family template: return *(s32*)(self + func_@A0@(b) * 4 + 0x10). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 b);
extern "C" s32 func_@SELF@(u8* self, s32 b) {
    return *(s32*)((u8*)(func_@A0@(b) * 4) + (s32)self + 0x10);
}
