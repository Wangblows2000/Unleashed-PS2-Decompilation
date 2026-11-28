// Family template: *(f32*)(self+@N0@) = x; *(u8*)(self+@N1@) = b. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x, u8 b) {
    *(f32*)(self + @N0@) = x;
    *(u8*)(self + @N1@) = b;
}
