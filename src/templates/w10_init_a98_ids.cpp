// Family template: words at +0xA98 / +0xAA0 = -1 and +0xA9C / +0xAA4 = 0x3EAE / 0x13EAE (handle/id pairs reset).
// Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(s32*)(self + 0xA98) = -1;
    *(s32*)(self + 0xA9C) = 0x3EAE;
    *(s32*)(self + 0xAA0) = -1;
    *(s32*)(self + 0xAA4) = 0x13EAE;
}
