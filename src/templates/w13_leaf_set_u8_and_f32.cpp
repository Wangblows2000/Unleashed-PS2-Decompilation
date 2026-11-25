// Family template: stores the u8 argument at +@N0@ and the float argument at +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, u8 a, f32 f) {
    *(self + @N0@) = a;
    *(f32*)(self + @N1@) = f;
}
