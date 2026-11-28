// Family template: if (c) *(u32*)(self+@N0@) |= m; else *(u32*)(self+@N0@) &= ~m. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 m, s32 c) {
    if (c) *(u32*)(self + @N0@) = *(u32*)(self + @N0@) | m;
    else *(u32*)(self + @N0@) = *(u32*)(self + @N0@) & ~m;
}
