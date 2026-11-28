// Family template: e = self + (*(s32*)(self+@N0@) << 3); e[+0] = x; e[+4] = 5.0f; ++*(s32*)(self+@N0@). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, f32 x) {
    *(f32*)((u8*)(*(s32*)(self + @N0@) << 3) + (s32)self + @N1@) = x;
    *(f32*)((u8*)(*(s32*)(self + @N0@) << 3) + (s32)self + @N2@) = 5.0f;
    *(s32*)(self + @N0@) = *(s32*)(self + @N0@) + 1;
}
