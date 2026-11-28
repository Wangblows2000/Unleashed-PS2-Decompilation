// Family template: *(u8*)(self+@N0@) = 1; two f32 args stored at +@N1@, +@N2@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 a, f32 b) {
    *(u8*)(self + @N0@) = 1;
    *(f32*)(self + @N1@) = a;
    *(f32*)(self + @N2@) = b;
}
