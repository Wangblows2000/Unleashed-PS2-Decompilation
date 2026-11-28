// Family template: v = *(s32*)(self+@N0@) + a; if (v < 0) member = 0; else member = v. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a) {
    s32 v = *(s32*)(self + @N0@) + a;
    if (v < 0) {
        *(s32*)(self + @N0@) = 0;
    } else {
        *(s32*)(self + @N0@) = v;
    }
}
