// Family template: for (i = 0; i < 4; i++) *(u8*)(self + @N0@ + i) = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    s32 i;
    for (i = 0; i < 4; i++) *(u8*)(self + @N0@ + i) = 0;
}
