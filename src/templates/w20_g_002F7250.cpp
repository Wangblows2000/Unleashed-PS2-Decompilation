// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    void* r1 = func_@A0@(p1, p2, p2);
    *(u32*)((u8*)p0 + 0) = (u32)r1;
}
