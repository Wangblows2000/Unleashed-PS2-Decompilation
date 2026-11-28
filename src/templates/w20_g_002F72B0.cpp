// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* r1 = func_@A0@(p1, p2, p2, p3);
    *(u32*)((u8*)p0 + 4) = (u32)r1;
    *(u32*)((u8*)p0 + 24) = (u32)p3;
}
