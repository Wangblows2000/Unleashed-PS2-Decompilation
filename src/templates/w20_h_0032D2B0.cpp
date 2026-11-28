// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" f32 func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 514);
    f32 f2 = *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)(void*)((u32)(void*)(u32)t1 << 2) + (u32)(void*)(u32)t1) << 2)) + 0);
    return f2;
}
