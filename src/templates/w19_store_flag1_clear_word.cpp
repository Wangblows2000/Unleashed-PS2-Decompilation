// Family template: *(u8*)(self+@N0@) = 1; *(s32*)(self+@N1@) = 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u8*)(self + @N0@) = 1;
    *(s32*)(self + @N1@) = 0;
}
