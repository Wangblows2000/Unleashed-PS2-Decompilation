// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 260);
    if ((void*)((u32)p1 < (u32)t1)) {
        *(u32*)((u8*)p0 + 272) = (u32)(void*)0;
        *(u32*)((u8*)p0 + 276) = (u32)(void*)0;
        *(u32*)((u8*)p0 + 288) = (u32)(void*)(-1);
        *(u32*)((u8*)p0 + 292) = (u32)(void*)8;
        *(u32*)((u8*)p0 + 300) = (u32)(void*)0;
    }
    return;
}
