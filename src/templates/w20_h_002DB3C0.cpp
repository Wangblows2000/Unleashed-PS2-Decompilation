// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)D_@A0@;
    u8 t2 = *(u8*)((u8*)(void*)((u32)p1 + (u32)(void*)((u32)(void*)D_@A1@ + (u32)(void*)((u32)t1 << 6))) + 0);
    return (void*)((u32)(void*)0 < (u32)(void*)(u32)t2);
}
