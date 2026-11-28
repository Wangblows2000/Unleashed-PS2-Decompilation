// Family template: g = global word (lui addressing); return g >= @N0@ && g < @N1@. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" s32 func_@SELF@(void) {
    s32 g = *(s32*)D_@A0@;
    if (g >= @N0@ && g < @N1@) return 1;
    return 0;
}
