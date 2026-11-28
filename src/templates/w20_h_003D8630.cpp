// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 0);
    void* r1 = func_@A0@(p1, t1);
    *(u32*)((u8*)p0 + 4) = (u32)p1;
    return;
}
