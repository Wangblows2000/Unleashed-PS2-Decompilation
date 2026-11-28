// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern void* D_@A1@;
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = D_@A1@;
    void* t2 = *(void**)((u8*)t1 + 52);
    if (!t2) {
        *(u32*)((u8*)t1 + 56) = (u32)(void*)2;
    }
    *(u32*)((u8*)p0 + 4) = (u32)(void*)5;
    if (p1) {
        void* r1 = func_@A0@(p0, p1, t1);
    }
    return;
}
