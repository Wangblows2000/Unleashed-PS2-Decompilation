// Family template: if (func_@A0@(self, @N0@)) return *(f32*)(self + @N1@); return 0.0f. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(u8* self, s32 k);
extern "C" f32 func_@SELF@(u8* self) {
    if (func_@A0@(self, @N0@)) return *(f32*)(self + @N1@);
    return 0.0f;
}
