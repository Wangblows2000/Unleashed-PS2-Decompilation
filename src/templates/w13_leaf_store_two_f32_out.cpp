// Family template: copies the floats at +@N0@ and +@N1@ to b[0] and b[3]. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32* b) {
    b[0] = *(f32*)(self + @N0@);
    b[3] = *(f32*)(self + @N1@);
}
