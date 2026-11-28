// Family template: *(f32*)(self+@N0@) = (f32)@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(f32*)(self + @N0@) = (f32)@N1@;
}
