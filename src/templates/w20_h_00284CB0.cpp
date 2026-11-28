// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, f32);
extern "C" void func_@SELF@(void* p0, void* p1, f32 pf0) {
    u8 L[16];
    *(u32*)(L + 0) = (u32)p1;
    *(f32*)(L + 4) = pf0;
    *(u32*)(L + 8) = (u32)(void*)((u8*)p0 + 76);
    void* r1 = func_@A0@((void*)(L + 12), (void*)((u8*)p0 + 72), (void*)(L + 8), (void*)(L + 0), pf0);
    return;
}
