// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    *(u32*)((u8*)p0 + 44) = (u32)p1;
    *(u32*)((u8*)p0 + 52) = (u32)(void*)0;
    return p0;
}
