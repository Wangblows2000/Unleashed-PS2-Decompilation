// Family template: stores two float arguments at +@N0@ and +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 a, f32 b) {
    *(f32*)(self + @N0@) = a;
    *(f32*)(self + @N1@) = b;
}
