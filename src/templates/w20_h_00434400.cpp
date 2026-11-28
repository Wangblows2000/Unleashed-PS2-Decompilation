// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* q1;
    if ((u32)p1 == (u32)(void*)(-1)) {
        q1 = (void*)((u8*)p0 + 16);
    } else {
        void* t1 = *(void**)((u8*)p0 + 128);
        q1 = (void*)((u32)t1 + (u32)(void*)((u32)(void*)((u32)(void*)((u32)p1 << 3) - (u32)p1) << 4));
    }
    return q1;
}
