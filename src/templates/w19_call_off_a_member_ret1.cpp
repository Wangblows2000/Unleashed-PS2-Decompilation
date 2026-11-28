// Family template: func_@A0@(self + @N0@, *(s32*)(b+@N1@)); return 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(u8* a, s32 b);
extern "C" s32 func_@SELF@(u8* self, u8* b) {
    func_@A0@(self + @N0@, *(s32*)(b + @N1@));
    return 1;
}
