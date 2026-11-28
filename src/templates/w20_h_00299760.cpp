// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1, f32 pf0) {
    void* t1 = *(void**)((u8*)p0 + 444);
    if ((void*)((u32)(void*)((u32)t1 ^ (u32)p1) < (u32)(void*)1)) {
        *(f32*)((u8*)p0 + 852) = pf0;
    }
    return;
}
