// Family template: if (x > 0.0f) *(f32*)(self+@N0@) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    if (x > 0.0f) *(f32*)(self + @N0@) = x;
}
