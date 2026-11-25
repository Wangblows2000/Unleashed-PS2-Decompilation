// Family template: stores the float argument at +@N0@ and +@N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 v) {
    *(f32*)(self + @N0@) = v;
    *(f32*)(self + @N1@) = v;
}
