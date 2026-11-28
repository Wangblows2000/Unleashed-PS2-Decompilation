// Family template: *(f32*)b = *(f32*)(self+@N1@); return *(s32*)(self+@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@(u8* self, f32* b) {
    *b = *(f32*)(self + @N1@);
    return *(s32*)(self + @N0@);
}
