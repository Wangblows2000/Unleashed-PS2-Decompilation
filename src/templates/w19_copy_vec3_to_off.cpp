// Family template: copy three f32 from b to three members of self; z loaded first. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32* b) {
    f32 z = b[2], y = b[1], x = b[0];
    *(f32*)(self + @N0@) = x;
    *(f32*)(self + @N1@) = y;
    *(f32*)(self + @N2@) = z;
}
