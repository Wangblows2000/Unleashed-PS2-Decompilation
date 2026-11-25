// Family template: returns whether the word at +@N0@ is less than @N1@ (signed). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(s32*)(self + @N0@) < @N1@;
}
