// Family template: stores c into byte i of an array at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 i, u8 c) {
    (self + i)[@N0@] = c;
}
