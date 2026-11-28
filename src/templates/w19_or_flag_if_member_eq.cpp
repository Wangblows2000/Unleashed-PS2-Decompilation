// Family template: if (*(s32*)(self+@N0@) == a) *(u16*)(self+@N1@) |= 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a) {
    if (*(s32*)(self + @N0@) == a) {
        *(u16*)(self + @N1@) = *(u16*)(self + @N1@) | 1;
    }
}
