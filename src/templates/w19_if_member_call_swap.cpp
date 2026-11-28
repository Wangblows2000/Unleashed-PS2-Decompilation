// Family template: if (*(s32*)(self+@N0@)) func_@A0@(*(s32*)(self+@N0@), c, b). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(s32 a, s32 c, s32 b);
extern "C" void func_@SELF@(u8* self, s32 b, s32 c) {
    s32 m = *(s32*)(self + @N0@);
    if (m) func_@A0@(m, c, b);
}
