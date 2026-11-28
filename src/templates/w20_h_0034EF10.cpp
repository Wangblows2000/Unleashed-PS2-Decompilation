// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 16);
    void* r1 = func_@A0@(p0, t1);
    void* t2 = *(void**)((u8*)p1 + 20);
    *(u32*)((u8*)p0 + 64) = (u32)t2;
    void* t3 = *(void**)((u8*)p1 + 24);
    *(u32*)((u8*)p0 + 68) = (u32)t3;
    return;
}
