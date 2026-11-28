// Family template: if (*(s32*)(self+@N0@)) *(s32*)(self+@N0@) = 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@)) *(s32*)(self + @N0@) = 1;
}
