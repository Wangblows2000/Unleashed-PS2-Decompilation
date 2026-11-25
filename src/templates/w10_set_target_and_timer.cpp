// Family template: word at +@N0@ = v; byte at +@N1@ = v ? 10 : 0. Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 v) {
    *(s32*)(self + @N0@) = v;
    if (v) {
        self[@N1@] = 10;
    } else {
        self[@N1@] = 0;
    }
}
