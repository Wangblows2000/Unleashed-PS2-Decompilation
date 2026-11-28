// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, f32 pf0) {
    void* t1 = *(void**)((u8*)p0 + 320);
    if (t1) {
        *(u32*)((u8*)p0 + 352) = (u32)(void*)0;
    } else {
        f32 f2 = *(f32*)((u8*)p0 + 352);
        f32 f3 = f2 + pf0;
        *(f32*)((u8*)p0 + 352) = f3;
    }
    return;
}
