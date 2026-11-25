// Family template: adds *v to the float at +@N0@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32* v) {
    *(f32*)(self + @N0@) += *v;
}
