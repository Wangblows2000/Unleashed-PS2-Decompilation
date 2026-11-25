// Family template: stores c into byte i of an array at the large offset 0x10000 + (s16)@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 i, u8 c) {
    (self + i)[0x10000 + (s16)@N0@] = c;
}
