// Family template: item = ((u8**)*(s32*)(self+@N0@))[*(s32*)(self+@N1@)]; return *(f32*)(item+8). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@SELF@(u8* self) {
    u8* item = ((u8**)*(s32*)(self + @N0@))[*(s32*)(self + @N1@)];
    return *(f32*)(item + 8);
}
