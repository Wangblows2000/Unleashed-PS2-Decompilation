// Family template: copies the word at +@N0@ to +@N1@ and stores the float argument at +@N2@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(u32*)(self + @N1@) = *(u32*)(self + @N0@);
    *(f32*)(self + @N2@) = f;
}
