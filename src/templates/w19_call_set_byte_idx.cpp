// Family template: if (func_@A0@(self, b)) *(u8*)(b + self + @N0@) = 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self, s32 b);
extern "C" void func_@SELF@(u8* self, s32 b) {
    if (func_@A0@(self, b)) *(u8*)(b + (s32)self + @N0@) = 1;
}
