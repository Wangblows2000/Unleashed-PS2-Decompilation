// Family template: return *(f32*)(*(s32*)gp_var + @N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8* D_@A0@;
extern "C" f32 func_@SELF@(void) {
    return *(f32*)(D_@A0@ + @N0@);
}
