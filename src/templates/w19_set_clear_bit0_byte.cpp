// Family template: if (flag) *(u8*)self |= 1; else *(u8*)self &= 0xFE. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 flag) {
    if (flag) *self = *self | 1;
    else *self = *self & 0xFE;
}
