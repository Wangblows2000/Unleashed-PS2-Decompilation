// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0, void* p1, f32 pf0) {
    f32 f1 = *(f32*)((u8*)p1 + 0);
    f32 f2 = f1 * pf0;
    *(f32*)((u8*)p0 + 0) = f2;
    f32 f3 = *(f32*)((u8*)p1 + 4);
    f32 f4 = f3 * pf0;
    *(f32*)((u8*)p0 + 4) = f4;
    f32 f5 = *(f32*)((u8*)p1 + 8);
    f32 f6 = f5 * pf0;
    *(f32*)((u8*)p0 + 8) = f6;
    return f6;
}
