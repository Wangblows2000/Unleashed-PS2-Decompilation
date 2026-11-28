// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 0);
    if ((u32)t1 != (u32)p1) {
        *(u32*)((u8*)p0 + 0) = (u32)p1;
        *(u8*)((u8*)p0 + 8) = (u8)(u32)(void*)1;
    }
    return;
}
