// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    u8 L[16];
    *(u32*)(L + 0) = (u32)p1;
    *(u32*)(L + 4) = (u32)p2;
    *(u32*)(L + 8) = (u32)(void*)((u8*)p0 + 12);
    void* r1 = func_@A0@((void*)(L + 12), (void*)((u8*)p0 + 8), (void*)(L + 8), (void*)(L + 0));
    return;
}
