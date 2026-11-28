// Family template: return func_@A0@(self, 0x4D) ? *(f32*)(self+@N0@) : *(f32*)(self+@N1@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@A0@(void* self, s32 a);
extern "C" f32 func_@SELF@(u8* self) {
    if (func_@A0@(self, 0x4D)) return *(f32*)(self + @N0@);
    return *(f32*)(self + @N1@);
}
