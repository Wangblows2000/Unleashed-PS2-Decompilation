// Family template: returns func_@A0@(word at +@N0@, b) when b is non-null, else -1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u32 a, void* b);
extern "C" s32 func_@SELF@(u8* self, void* b) {
    if (!b) return -1;
    return func_@A0@(*(u32*)(self + @N0@), b);
}
