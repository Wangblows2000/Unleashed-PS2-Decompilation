// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0, void* p1) {
    f32 f1 = *(f32*)((u8*)p1 + 8);
    f32 f2 = *(f32*)((u8*)p1 + 4);
    f32 f3 = *(f32*)((u8*)p1 + 0);
    *(f32*)((u8*)p0 + 736) = f3;
    *(f32*)((u8*)p0 + 740) = f2;
    *(f32*)((u8*)p0 + 744) = f1;
    return f3;
}
