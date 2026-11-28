// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 300);
    void* r1 = func_@A0@(t1);
    *(u32*)((u8*)t1 + 356) = (u32)(void*)1;
    *(u32*)((u8*)t1 + 360) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 296) = (u32)(void*)1;
    return;
}
