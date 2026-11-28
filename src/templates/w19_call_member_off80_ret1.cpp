// Family template: func_@A0@(*(s32*)(b+@N0@), self + 0x80); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 a, u8* b);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    func_@A0@(*(s32*)(b + @N0@), self + 0x80);
    return 1;
}
