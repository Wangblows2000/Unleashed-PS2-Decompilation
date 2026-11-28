// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    if (p1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 1392), p1);
        *(u32*)((u8*)p0 + 1376) = (u32)(void*)1;
    } else {
        *(u32*)((u8*)p0 + 1376) = (u32)(void*)0;
    }
    return;
}
