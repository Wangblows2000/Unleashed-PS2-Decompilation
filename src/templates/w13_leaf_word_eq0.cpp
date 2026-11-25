// Family template: returns whether the word at +@N0@ equals 0 (compiled as xor with $zero + sltiu, i.e. a
// comparison against a constant zero such as an enumerator). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self) {
    return *(s32*)(self + @N0@) == 0;
}
