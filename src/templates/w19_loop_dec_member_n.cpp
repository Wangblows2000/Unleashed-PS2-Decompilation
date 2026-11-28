// Family template: for (i = 0; i < n; i++) *(s32*)(self+@N0@) -= 1. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) *(s32*)(self + @N0@) -= 1;
}
