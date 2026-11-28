// Family template: if (*(f32*)(self+@N0@) > x) *(f32*)(self+@N0@) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    if (*(f32*)(self + @N0@) > x) *(f32*)(self + @N0@) = x;
}
