// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    u8 t1 = *(u8*)((u8*)p1 + 12);
    *(u8*)((u8*)p0 + 12) = (u8)(u32)(void*)(u32)t1;
    void* t2 = *(void**)((u8*)p1 + 16);
    *(u32*)((u8*)p0 + 16) = (u32)t2;
    void* t3 = *(void**)((u8*)p1 + 20);
    *(u32*)((u8*)p0 + 20) = (u32)t3;
    void* t4 = *(void**)((u8*)p1 + 24);
    *(u32*)((u8*)p0 + 24) = (u32)t4;
    void* t5 = *(void**)((u8*)p1 + 28);
    *(u32*)((u8*)p0 + 28) = (u32)t5;
    return;
}
