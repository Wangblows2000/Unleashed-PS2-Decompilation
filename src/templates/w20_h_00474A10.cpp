// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    if (p2) {
        u8 t1 = *(u8*)((u8*)p1 + 0);
        if ((void*)((u32)(void*)(u32)t1 & 1)) {
            *(u8*)((u8*)p1 + 0) = (u8)(u32)(void*)1;
        } else {
            *(u8*)((u8*)p1 + 0) = (u8)(u32)(void*)3;
        }
    } else {
        *(u8*)((u8*)p1 + 0) = (u8)(u32)(void*)0;
    }
    return;
}
