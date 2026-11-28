// Family template: gp-global object pointer; obj->f32@@N0@ = 60.0f * x.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" void func_@SELF@(f32 x) {
    *(f32*)(D_@A0@ + @N0@) = 60.0f * x;
}
