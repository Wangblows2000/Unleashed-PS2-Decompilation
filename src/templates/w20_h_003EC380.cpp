// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern u8 D_@A1@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    u8 L[16];
    *(u32*)((u8*)p0 + 0) = (u32)p1;
    void* r1 = func_@A0@((void*)(L + 0), (void*)((u8*)p0 + 16));
    *(u32*)(L + 12) = (u32)(void*)D_@A1@;
    return;
}
