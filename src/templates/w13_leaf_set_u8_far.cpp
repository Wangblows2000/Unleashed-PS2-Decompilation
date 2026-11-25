// Family template: stores the u8 argument at a large offset 0x10000 + (s16)@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8 v) {
    *(self + (0x10000 + (s16)@N0@)) = v;
}
