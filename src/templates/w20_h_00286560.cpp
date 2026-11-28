// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* t1 = *(void**)((u8*)p0 + 4);
    if (t1) {
        *(u32*)((u8*)t1 + 12) = (u32)(void*)0;
        *(u32*)((u8*)t1 + 16) = (u32)(void*)1;
    }
    return;
}
