// Family template: *(s16*)(self+@N0@) = func_@A0@(0). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(s32 a);
extern "C" void func_@SELF@(u8* self) {
    *(s16*)(self + @N0@) = func_@A0@(0);
}
