// Family template: *(f32*)(self+@N0@) = ((f32*)*(u8**)(self+@N1@))[1] + x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    *(f32*)(self + @N0@) = *(f32*)(*(u8**)(self + @N1@) + @N2@) + x;
}
