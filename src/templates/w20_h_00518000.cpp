// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0, void* p1, void* p2) {
    f32 f1 = *(f32*)((u8*)p1 + 0);
    f32 f2 = *(f32*)((u8*)p2 + 0);
    f32 f3 = f1 - f2;
    *(f32*)((u8*)p0 + 0) = f3;
    f32 f4 = *(f32*)((u8*)p1 + 4);
    f32 f5 = *(f32*)((u8*)p2 + 4);
    f32 f6 = f4 - f5;
    *(f32*)((u8*)p0 + 4) = f6;
    f32 f7 = *(f32*)((u8*)p1 + 8);
    f32 f8 = *(f32*)((u8*)p2 + 8);
    f32 f9 = f7 - f8;
    *(f32*)((u8*)p0 + 8) = f9;
    return f9;
}
