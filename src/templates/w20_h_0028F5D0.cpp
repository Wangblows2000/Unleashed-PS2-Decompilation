// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    f32 f1 = *(f32*)D_@A0@;
    f32 f2 = *(f32*)((u8*)p0 + 0);
    f32 f3 = f2 * f1;
    *(f32*)((u8*)p0 + 0) = f3;
    f32 f4 = *(f32*)D_@A1@;
    f32 f5 = *(f32*)((u8*)p1 + 0);
    f32 f6 = f5 * f4;
    *(f32*)((u8*)p1 + 0) = f6;
    f32 f7 = *(f32*)D_@A2@;
    f32 f8 = *(f32*)((u8*)p0 + 0);
    f32 f9 = f8 - f7;
    *(f32*)((u8*)p0 + 0) = f9;
    f32 f10 = *(f32*)D_@A3@;
    f32 f11 = *(f32*)((u8*)p1 + 0);
    f32 f12 = f11 - f10;
    *(f32*)((u8*)p1 + 0) = f12;
    return;
}
