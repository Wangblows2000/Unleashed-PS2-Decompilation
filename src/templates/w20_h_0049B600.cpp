// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 368);
    u8 t2 = *(u8*)((u8*)t1 + 4803);
    if ((u32)(void*)((u32)p1 & 255) != (u32)(void*)(u32)t2) {
        void* r1 = func_@A0@(t1, p1);
        *(u32*)((u8*)t1 + 4812) = (u32)(void*)0;
    }
    return;
}
