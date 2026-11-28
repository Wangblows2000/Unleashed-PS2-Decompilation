// Family template: *(f32*)(self+N0) = G / (60.0f * f). G is a $gp float global. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@;
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(f32*)(self + @N0@) = D_@A0@ / (60.0f * f);
}
