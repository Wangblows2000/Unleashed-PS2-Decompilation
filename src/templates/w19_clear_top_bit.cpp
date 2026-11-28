// Family template: *(u32*)(self+@N0@) &= 0x7FFFFFFF. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) &= 0x7FFFFFFF;
}
