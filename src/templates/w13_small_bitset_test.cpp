// Family template: returns whether bit i is set in the word bitset pointed to by the word at +@N0@. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" bool func_@SELF@(u8* self, u32 i) {
    u32* bits = *(u32**)(self + @N0@);
    return (bits[i >> 5] & (1 << (i & 0x1F))) != 0;
}
