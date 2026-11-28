// Family template: bounds-checked element of the pointer array at +0x1E8 (count at +0x1EC); store through it. Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(u8* self, s32 a, s32 c, f32 x) {
    s32** arr = *(s32***)(self + 0x1E8);
    s32* p;
    if (arr != 0 && a != -1 && (a >= 0 && (u32)a < *(u32*)(self + 0x1EC))) p = arr[a];
    else p = 0;
    if (p != 0) {
        *(s32*)((u8*)p + @N0@) = c;
        *(f32*)((u8*)p + @N1@) = x;
    }
}
