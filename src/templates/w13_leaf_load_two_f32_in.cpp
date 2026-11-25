// Family template: copies b[0] and b[3] to the floats at +@N0@ and +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32* b) {
    *(f32*)(self + @N0@) = b[0];
    *(f32*)(self + @N1@) = b[3];
}
