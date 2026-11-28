// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 412);
    *(u8*)((u8*)p0 + 428) = (u8)(u32)t1;
    *(u8*)((u8*)p0 + 429) = (u8)(u32)(void*)0;
    return;
}
