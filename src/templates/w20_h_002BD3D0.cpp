// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@;
extern "C" f32 func_@SELF@(void* p0, void* p1) {
    f32 f1 = D_@A0@;
    *(u32*)((u8*)p0 + 284) = (u32)p1;
    *(f32*)((u8*)p0 + 288) = f1;
    return f1;
}
