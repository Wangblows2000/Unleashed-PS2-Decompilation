// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0, void* p1, void* p2, f32 pf0) {
    f32 f1 = *(f32*)((u8*)p1 + 0);
    *(f32*)((u8*)p0 + 4) = f1;
    f32 f2 = *(f32*)((u8*)p1 + 4);
    *(f32*)((u8*)p0 + 8) = f2;
    f32 f3 = *(f32*)((u8*)p1 + 8);
    *(f32*)((u8*)p0 + 12) = f3;
    f32 f4 = *(f32*)((u8*)p1 + 12);
    *(f32*)((u8*)p0 + 16) = f4;
    *(f32*)((u8*)p0 + 20) = pf0;
    f32 f5 = *(f32*)((u8*)p2 + 0);
    *(f32*)((u8*)p0 + 24) = f5;
    f32 f6 = *(f32*)((u8*)p2 + 4);
    *(f32*)((u8*)p0 + 28) = f6;
    f32 f7 = *(f32*)((u8*)p2 + 8);
    *(f32*)((u8*)p0 + 32) = f7;
    return f7;
}
