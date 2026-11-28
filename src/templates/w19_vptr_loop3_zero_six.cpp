// Family template: *(u32*)(a+N0) = &D; for (u32 i = 0; i < 3; i++) a[i] = 0; a[3..8] = 0; return a;  Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" s32* func_@SELF@(s32* a) {
    *(u32*)((u8*)a + @N0@) = (u32)D_@A0@;
    u32 i;
    for (i = 0; i < 3; i++) a[i] = 0;
    a[3] = 0; a[4] = 0; a[5] = 0; a[6] = 0; a[7] = 0; a[8] = 0;
    return a;
}
