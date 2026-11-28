// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 16);
    return (void*)((u32)t1 + (u32)(void*)((u32)(void*)((u32)(void*)((u32)p1 << 1) + (u32)p1) << 2));
}
