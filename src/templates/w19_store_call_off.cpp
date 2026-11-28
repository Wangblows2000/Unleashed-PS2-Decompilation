// Family template: *(s32*)self = func_@A0@(self + @N0@) (void). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* p);
extern "C" void func_@SELF@(s32* self) {
    *self = func_@A0@((u8*)self + @N0@);
}
