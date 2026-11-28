// Family template: stores five float arguments at +@N0@, +@N1@, +@N2@, +@N3@, +@N4@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 a, f32 b, f32 c, f32 d, f32 e) {
    *(f32*)(self + @N0@) = a;
    *(f32*)(self + @N1@) = b;
    *(f32*)(self + @N2@) = c;
    *(f32*)(self + @N3@) = d;
    *(f32*)(self + @N4@) = e;
}
