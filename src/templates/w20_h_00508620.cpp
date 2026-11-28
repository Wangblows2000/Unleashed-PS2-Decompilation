// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 116);
    void* r1 = func_@A0@(t1, p1);
    *(u32*)((u8*)p1 + 112) = (u32)(void*)0;
    void* t2 = *(void**)((u8*)p1 + 0);
    if (t2) {
        void* r2 = func_@A1@(t2);
    }
    return;
}
