// Family template: clears the word at +@N0@ of the second argument. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(void* self, u8* b) {
    *(s32*)(b + @N0@) = 0;
}
