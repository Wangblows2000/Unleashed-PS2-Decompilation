// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" f32 func_@SELF@(void* p0, void* p1) {
    f32 f1 = *(f32*)((u8*)(void*)((u32)(void*)((u32)(void*)((u32)p1 & 65535) << 3) + (u32)p0) + 16);
    return f1;
}
