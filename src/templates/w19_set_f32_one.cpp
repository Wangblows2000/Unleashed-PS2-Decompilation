// Family template: stores 1.0f at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self) {
    *(f32*)(self + @N0@) = 1.0f;
}
