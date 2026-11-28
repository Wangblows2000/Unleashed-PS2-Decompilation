// Family template: if (c < 0) --*(s32*)(self+@N0@); else ++*(s32*)(self+@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 b, s32 c) {
    if (c < 0) *(s32*)(self + @N0@) = *(s32*)(self + @N0@) - 1;
    else *(s32*)(self + @N0@) = *(s32*)(self + @N0@) + 1;
}
