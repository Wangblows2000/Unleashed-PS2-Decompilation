// Family template: if (*(void**)(self+@N0@)) *(f32*)(self+@N1@) = x. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    if (*(void**)(self + @N0@)) *(f32*)(self + @N1@) = x;
}
