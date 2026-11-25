// Family template: stores b at +@N0@ and clears the word at +@N1@ when b is zero. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 b) {
    *(u32*)(self + @N0@) = b;
    if (!b) *(u32*)(self + @N1@) = 0;
}
