// Family template: stores a and b at the large offsets 0x10000 + (s16)@N0@ and 0x10000 + (s16)@N1@. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 a, u32 b) {
    *(u32*)(self + (0x10000 + (s16)@N0@)) = a;
    *(u32*)(self + (0x10000 + (s16)@N1@)) = b;
}
