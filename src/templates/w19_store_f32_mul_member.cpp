// Family template: *(f32*)(self+@N0@) = x; return x * *(f32*)(self+@N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self, f32 x) {
    *(f32*)(self + @N0@) = x;
    return x * *(f32*)(self + @N1@);
}
