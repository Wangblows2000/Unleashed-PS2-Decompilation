// Family template: *(f32*)(self+@N0@) = *b; *(f32*)(self+@N1@) = *c. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32* b, f32* c) {
    *(f32*)(self + @N0@) = *b;
    *(f32*)(self + @N1@) = *c;
}
