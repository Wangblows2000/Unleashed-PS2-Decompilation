// Family template: if (*(s32*)(self+@N0@) == 0) *(s32*)(self+@N1@) = a; Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a) {
    if (*(s32*)(self + @N0@) == 0) *(s32*)(self + @N1@) = a;
}
