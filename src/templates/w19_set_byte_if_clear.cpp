// Family template: if (!*(u8*)(self+@N0@)) *(u8*)(self+@N0@) = 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    if (!*(u8*)(self + @N0@)) *(u8*)(self + @N0@) = 1;
}
