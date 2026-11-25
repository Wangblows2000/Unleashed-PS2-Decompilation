// Family template: stores 1 in the u8 at +@N0@ and the float argument at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(self + @N0@) = 1;
    *(f32*)(self + @N1@) = f;
}
