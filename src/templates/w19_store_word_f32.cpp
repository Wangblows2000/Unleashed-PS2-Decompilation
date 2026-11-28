// Family template: *(s32*)(self+@N0@) = a; *(f32*)(self+@N1@) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, f32 x) {
    *(s32*)(self + @N0@) = a;
    *(f32*)(self + @N1@) = x;
}
