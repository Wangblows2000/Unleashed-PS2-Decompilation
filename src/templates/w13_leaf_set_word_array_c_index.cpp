// Family template: stores b into element i (third argument) of a word array at this. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u32* self, u32 b, s32 i) {
    self[i] = b;
}
