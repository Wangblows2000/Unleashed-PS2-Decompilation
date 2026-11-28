// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    *(u32*)((u8*)p0 + 0) = (u32)t1;
    void* t2 = *(void**)((u8*)p1 + 4);
    *(u32*)((u8*)p0 + 4) = (u32)t2;
    void* t3 = *(void**)((u8*)p1 + 8);
    *(u32*)((u8*)p0 + 8) = (u32)t3;
    void* t4 = *(void**)((u8*)p1 + 12);
    *(u32*)((u8*)p0 + 12) = (u32)t4;
    void* t5 = *(void**)((u8*)p1 + 16);
    *(u32*)((u8*)p0 + 16) = (u32)t5;
    void* t6 = *(void**)((u8*)p1 + 20);
    *(u32*)((u8*)p0 + 20) = (u32)t6;
    return p0;
}
