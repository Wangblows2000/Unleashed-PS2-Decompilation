// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1, void* p2) {
    void* q1;
    if ((u32)(void*)((u32)p2 & 65535) != (u32)(void*)65535) {
        q1 = (void*)((u32)(void*)0 < (u32)(void*)((u32)(void*)((u32)p2 & 65535) & (u32)(void*)((u32)p1 & 65535)));
    } else {
        u16 t1 = *(u16*)((u8*)p0 + 4);
        q1 = (void*)((u32)(void*)0 < (u32)(void*)((u32)(void*)(u32)t1 & (u32)(void*)((u32)p1 & 65535)));
    }
    return q1;
}
