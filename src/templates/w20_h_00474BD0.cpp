// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern f32 D_@A0@;
extern "C" f32 func_@SELF@(void* p0) {
    f32 f1 = D_@A0@;
    *(u8*)((u8*)p0 + 1464) = (u8)(u32)(void*)0;
    *(f32*)((u8*)p0 + 1456) = f1;
    return f1;
}
