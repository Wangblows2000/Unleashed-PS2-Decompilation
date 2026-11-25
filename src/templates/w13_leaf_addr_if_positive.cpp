// Family template: returns this + @N1@ when the word at +@N0@ is positive, else null. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    if (*(s32*)(self + @N0@) <= 0) return 0;
    return self + @N1@;
}
