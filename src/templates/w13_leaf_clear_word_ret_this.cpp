// Family template: clears the word at +@N0@ and returns this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8* func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 0;
    return self;
}
