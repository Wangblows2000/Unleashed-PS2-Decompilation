// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0, void* p1) {
    f32 f1 = *(f32*)((u8*)p1 + 0);
    *(f32*)((u8*)p0 + 0) = f1;
    f32 f2 = *(f32*)((u8*)p1 + 16);
    *(f32*)((u8*)p0 + 16) = f2;
    f32 f3 = *(f32*)((u8*)p1 + 32);
    *(f32*)((u8*)p0 + 32) = f3;
    f32 f4 = *(f32*)((u8*)p1 + 4);
    *(f32*)((u8*)p0 + 4) = f4;
    f32 f5 = *(f32*)((u8*)p1 + 20);
    *(f32*)((u8*)p0 + 20) = f5;
    f32 f6 = *(f32*)((u8*)p1 + 36);
    *(f32*)((u8*)p0 + 36) = f6;
    f32 f7 = *(f32*)((u8*)p1 + 8);
    *(f32*)((u8*)p0 + 8) = f7;
    f32 f8 = *(f32*)((u8*)p1 + 24);
    *(f32*)((u8*)p0 + 24) = f8;
    f32 f9 = *(f32*)((u8*)p1 + 40);
    *(f32*)((u8*)p0 + 40) = f9;
    return f9;
}
