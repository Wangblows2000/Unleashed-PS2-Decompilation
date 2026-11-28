// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0) {
    f32 f1 = *(f32*)((u8*)p0 + 8);
    *(f32*)((u8*)p0 + 12) = f1;
    f32 f2 = *(f32*)((u8*)p0 + 8);
    *(f32*)((u8*)p0 + 4) = f2;
    return f2;
}
