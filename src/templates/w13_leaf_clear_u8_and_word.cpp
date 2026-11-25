// Family template: clears the u8 at +@N0@ and the word at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(self + @N0@) = 0;
    *(u32*)(self + @N1@) = 0;
}
