// Family template: stores the u8 b at +@N0@ and the word c at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8 b, u32 c) {
    *(self + @N0@) = b;
    *(u32*)(self + @N1@) = c;
}
