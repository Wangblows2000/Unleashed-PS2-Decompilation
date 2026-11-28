// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)(void*)((u32)(void*)D_@A1@ + (u32)(void*)((u32)p1 << 3)) + 0);
    void* t2 = *(void**)((u8*)(void*)((u32)(void*)D_@A2@ + (u32)(void*)((u32)p1 << 3)) + 0);
    return func_@A0@((void*)((u8*)p0 + 1184), t1, t2);
}
