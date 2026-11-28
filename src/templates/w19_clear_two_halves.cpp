// Family template: two u16 members at +@N0@ and +@N1@ zeroed. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(u16*)(self + @N0@) = 0;
    *(u16*)(self + @N1@) = 0;
}
