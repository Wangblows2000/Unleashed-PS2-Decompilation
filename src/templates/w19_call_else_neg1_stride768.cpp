// Family template: if (!func_@A0@(self, b)) return -1; return *(s32*)(self + b * 768 + 4). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self, s32 b);
extern "C" s32 func_@SELF@(u8* self, s32 b) {
    if (func_@A0@(self, b)) return *(s32*)((u8*)(b * 768) + (s32)self + 4);
    return -1;
}
