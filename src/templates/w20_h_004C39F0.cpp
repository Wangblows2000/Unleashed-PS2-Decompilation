// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    if (!r1) {
        *(u8*)((u8*)p0 + 648) = (u8)(u32)(void*)3;
        *(u8*)((u8*)p0 + 649) = (u8)(u32)(void*)0;
    }
    return;
}
