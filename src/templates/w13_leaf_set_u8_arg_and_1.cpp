// Family template: stores b in the byte at +0 and 1 in the byte at +1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8 b) {
    self[0] = b;
    self[1] = 1;
}
