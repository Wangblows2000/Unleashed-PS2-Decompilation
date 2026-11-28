// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    void* t1 = *(void**)((u8*)r1 + 12);
    *(u32*)((u8*)t1 + 40) = (u32)p1;
    void* t2 = *(void**)((u8*)r1 + 12);
    void* t3 = *(void**)((u8*)t2 + 124);
    *(u32*)((u8*)t2 + 124) = (u32)(void*)((u32)t3 & (u32)(void*)(-2));
    void* t4 = *(void**)((u8*)r1 + 12);
    void* t5 = *(void**)((u8*)t4 + 124);
    *(u32*)((u8*)t4 + 124) = (u32)(void*)((u32)t5 & (u32)(void*)4294443007);
    return;
}
