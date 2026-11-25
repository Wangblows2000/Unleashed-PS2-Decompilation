// Family template: stores the word argument at a large offset 0x10000 + (s16)@N0@ (lui/addu/sw). Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u32 v) {
    *(u32*)(self + (0x10000 + (s16)@N0@)) = v;
}
