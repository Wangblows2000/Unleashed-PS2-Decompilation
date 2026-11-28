// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    void* t1 = *(void**)((u8*)p1 + 0);
    void* t2 = *(void**)((u8*)r1 + 12);
    *(u32*)((u8*)t2 + 68) = (u32)t1;
    void* t3 = *(void**)((u8*)r1 + 12);
    void* t4 = *(void**)((u8*)t3 + 124);
    *(u32*)((u8*)t3 + 124) = (u32)(void*)((u32)t4 & (u32)(void*)(-129));
    void* t5 = *(void**)((u8*)r1 + 12);
    void* t6 = *(void**)((u8*)t5 + 124);
    *(u32*)((u8*)t5 + 124) = (u32)(void*)((u32)t6 & (u32)(void*)4294443007);
    return;
}
