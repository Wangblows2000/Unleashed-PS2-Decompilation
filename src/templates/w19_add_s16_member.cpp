// Family template: *(s16*)(self+@N0@) += (s16)v. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 v) {
    *(s16*)(self + @N0@) += (s16)v;
}
