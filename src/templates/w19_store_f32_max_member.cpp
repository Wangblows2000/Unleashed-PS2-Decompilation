// Family template: *(f32*)(self+@N0@) = x; member@N1@ = (v < m) ? v : m with v = member@N0@, m = member@N1@. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    *(f32*)(self + @N0@) = x;
    f32 m = *(f32*)(self + @N1@);
    f32 v = *(f32*)(self + @N0@);
    *(f32*)(self + @N1@) = (v < m) ? v : m;
}
