// Family template: clears the word at +@N0@ and returns 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) = 0;
    return 1;
}
