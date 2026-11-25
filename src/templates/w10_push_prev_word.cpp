// Family template: word at +@N1@ = word at +@N0@; word at +@N0@ = v (keep previous value). Roles UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 v) {
    *(s32*)(self + @N1@) = *(s32*)(self + @N0@);
    *(s32*)(self + @N0@) = v;
}
