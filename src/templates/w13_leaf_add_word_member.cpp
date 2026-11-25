// Family template: adds b to the word at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 b) {
    *(s32*)(self + @N0@) += b;
}
