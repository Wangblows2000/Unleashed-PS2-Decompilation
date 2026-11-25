// Family template: stores b at +@N0@ and clears the words at +@N1@ and +@N2@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 b) {
    *(u32*)(self + @N0@) = b;
    *(u32*)(self + @N1@) = 0;
    *(u32*)(self + @N2@) = 0;
}
