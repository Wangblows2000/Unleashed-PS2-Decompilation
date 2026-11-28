// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* t1 = *(void**)((u8*)p0 + 152);
    *(u32*)((u8*)(void*)((u32)t1 + (u32)(void*)((u32)p1 << 4)) + 0) = (u32)p2;
    void* t2 = *(void**)((u8*)p0 + 152);
    *(u32*)((u8*)(void*)((u32)(void*)((u32)p1 << 4) + (u32)t2) + 4) = (u32)p3;
    void* t3 = *(void**)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)(void*)((u32)p2 << 1) + (u32)p2) << 2)) + 0);
    void* t4 = *(void**)((u8*)p0 + 152);
    *(u32*)((u8*)(void*)((u32)(void*)((u32)p1 << 4) + (u32)t4) + 8) = (u32)(void*)((u32)p3 + (u32)t3);
    return;
}
