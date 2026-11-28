// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    *(u16*)((u8*)p0 + 0) = (u16)(u32)(void*)((u32)t1 >> 16);
    void* t2 = *(void**)((u8*)p1 + 0);
    *(u8*)((u8*)p0 + 2) = (u8)(u32)(void*)((u32)t2 >> 8);
    void* t3 = *(void**)((u8*)p1 + 0);
    *(u8*)((u8*)p0 + 3) = (u8)(u32)t3;
    return p0;
}
