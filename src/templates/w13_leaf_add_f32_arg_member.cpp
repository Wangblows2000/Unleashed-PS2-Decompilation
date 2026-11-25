// Family template: adds the float argument to the float at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 f) {
    *(f32*)(self + @N0@) += f;
}
