// Family template: if (0.0f <= f && f <= *(f32*)(self+N1)) *(f32*)(self+N0) = f. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* s, f32 f) {
    if (0.0f <= f && f <= *(f32*)(s + @N1@)) *(f32*)(s + @N0@) = f;
}
