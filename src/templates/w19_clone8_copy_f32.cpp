// Family template: p = func_@A0@(8); if (p) { vptr = D_@A1@; vptr = D_@A2@; *(f32*)(p+4) = *(f32*)(self+4); } Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" s32* func_@A0@(s32 n);
extern "C" void func_@SELF@(u8* self) {
    s32* p = func_@A0@(8);
    if (p) {
        p[0] = (s32)D_@A1@;
        p[0] = (s32)D_@A2@;
        *(f32*)(p + 1) = *(f32*)(self + 4);
    }
}
