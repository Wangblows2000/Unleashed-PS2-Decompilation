// Family template: for (i = 0; i < @N0@; i++) *(u16*)(self + @N1@ + i * 4) = 0xFFFF. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    s32 i;
    for (i = 0; i < @N0@; i++) *(u16*)(self + @N1@ + i * 4) = 0xFFFF;
}
