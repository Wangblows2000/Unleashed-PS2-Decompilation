// Family template: *(s32*)(self+@N0@) = a ? a + 0x20 : a; *(s32*)(self+@N1@) = c. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8* a, s32 c) {
    if (a) a = a + 0x20;
    *(u8**)(self + @N0@) = a;
    *(s32*)(self + @N1@) = c;
}
