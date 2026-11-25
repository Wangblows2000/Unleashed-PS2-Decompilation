// Family template: word at +@N0@ = 1; byte at +@N1@ = 10; returns 1. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self) {
    *(s32*)(self + @N0@) = 1;
    self[@N1@] = 10;
    return 1;
}
