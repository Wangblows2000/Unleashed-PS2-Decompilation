// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 416);
    if (t1) {
        *(u8*)((u8*)p0 + 516) = (u8)(u32)(void*)1;
        *(u8*)((u8*)p0 + 517) = (u8)(u32)(void*)0;
    } else {
        *(u8*)((u8*)p0 + 516) = (u8)(u32)(void*)2;
        *(u8*)((u8*)p0 + 517) = (u8)(u32)(void*)0;
    }
    return;
}
