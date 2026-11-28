// Family template: *(s32*)(self+@N0@) = func_@A0@(self, ...) ? b : 0. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self);
extern "C" void func_@SELF@(u8* self, s32 b) {
    if (func_@A0@(self)) *(s32*)(self + @N0@) = b;
    else *(s32*)(self + @N0@) = 0;
}
