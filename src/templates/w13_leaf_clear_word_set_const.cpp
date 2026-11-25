// Family template: clears the word at +@N0@ and stores the constant @N2@ at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    *(s32*)(self + @N1@) = @N2@;
}
