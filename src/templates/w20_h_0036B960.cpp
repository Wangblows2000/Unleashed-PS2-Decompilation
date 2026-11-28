// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    u8 t1 = *(u8*)((u8*)(void*)((u32)(void*)((u8*)p1 + 13773) + (u32)r1) + 0);
    return (void*)(u32)t1;
}
