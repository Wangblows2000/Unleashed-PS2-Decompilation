// Family template: stores the float argument at +@N1@ of the object pointed to by the word at +@N0@. Real names
// unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(f32*)(*(u8**)(self + @N0@) + @N1@) = f;
}
