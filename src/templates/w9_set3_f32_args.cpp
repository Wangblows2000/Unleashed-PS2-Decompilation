// Family template: store the three f32 arguments at offsets @N0@, @N1@, @N2@ of `this` (vector setter).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x, f32 y, f32 z) {
    *(f32*)(self + @N0@) = x;
    *(f32*)(self + @N1@) = y;
    *(f32*)(self + @N2@) = z;
}
