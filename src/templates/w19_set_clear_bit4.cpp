// Family template: if (b) *(u32*)(self+@N0@) |= 4; else *(u32*)(self+@N0@) &= ~4. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 b) {
    if (b) *(u32*)(self + @N0@) = *(u32*)(self + @N0@) | 4;
    else *(u32*)(self + @N0@) = *(u32*)(self + @N0@) & ~4;
}
