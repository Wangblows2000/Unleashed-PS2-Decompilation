// Family template: returns whether b is below the word at +@N0@ (unsigned). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self, u32 b) {
    return b < *(u32*)(self + @N0@);
}
