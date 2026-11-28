// Family template: return *(u8*)(b+@N0@) ? x / *(f32*)(b+@N1@) : *(f32*)(b+@N2@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* a, u8* b, f32 x) {
    if (*(u8*)(b + @N0@)) return x / *(f32*)(b + @N1@);
    return *(f32*)(b + @N2@);
}
