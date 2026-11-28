// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void* func_@SELF@(void* p0, void* p1, void* p2) {
    void* t1 = *(void**)D_@A0@;
    *(u32*)((u8*)p2 + 0) = (u32)t1;
    *(u32*)((u8*)p2 + 4) = (u32)p1;
    *(u32*)((u8*)p2 + 8) = (u32)p0;
    *(u32*)D_@A0@ = (u32)p2;
    return p0;
}
