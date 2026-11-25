// Family template: if the word at +@N0@ is set: stores 1 at +@N1@ and clears the word at +@N2@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    if (*(u32*)(self + @N0@)) {
        *(s32*)(self + @N1@) = 1;
        *(s32*)(self + @N2@) = 0;
    }
}
