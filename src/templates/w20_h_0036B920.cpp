// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    void* r1 = func_@A0@(p0, p1, p2);
    *(u8*)((u8*)(void*)((u32)(void*)((u8*)p1 + 13773) + (u32)r1) + 0) = (u8)(u32)p2;
    return;
}
