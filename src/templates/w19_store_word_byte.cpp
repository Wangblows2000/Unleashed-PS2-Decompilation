// Family template: *(s32*)(self+@N0@) = a; *(u8*)(self+@N1@) = (u8)b. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, u8 b) {
    *(s32*)(self + @N0@) = a;
    *(u8*)(self + @N1@) = b;
}
