// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1, void* p2) {
    *(u32*)((u8*)p0 + 0) = (u32)p2;
    *(u32*)((u8*)p0 + 8) = (u32)p1;
    *(u32*)((u8*)p0 + 12) = (u32)p1;
    *(u32*)((u8*)p0 + 4) = (u32)(void*)0;
    void* t1 = *(void**)((u8*)p0 + 12);
    return func_@A0@(t1, p1, p2);
}
