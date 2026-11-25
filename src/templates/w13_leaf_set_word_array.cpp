// Family template: stores c into element i of a word array at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 i, u32 c) {
    ((u32*)(self + @N0@))[i] = c;
}
