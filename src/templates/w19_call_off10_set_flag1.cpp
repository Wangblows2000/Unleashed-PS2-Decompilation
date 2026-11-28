// Family template: func_@A0@(self + 0x10); *(u8*)(self+@N0@) = 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@(self + 0x10);
    *(u8*)(self + @N0@) = 1;
}
