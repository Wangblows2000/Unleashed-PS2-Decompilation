// Family template: *(u16*)(self+@N0@) |= 0x800; *(s32*)(self+@N1@) = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u16*)(self + @N0@) = *(u16*)(self + @N0@) | 0x800;
    *(s32*)(self + @N1@) = 0;
}
