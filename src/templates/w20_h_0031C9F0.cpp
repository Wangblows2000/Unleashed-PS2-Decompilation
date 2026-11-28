// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern "C" void* func_@A2@();
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)1);
    void* t1 = *(void**)((u8*)p0 + 44);
    if (!t1) {
        void* r2 = func_@A1@((void*)721800, (void*)0, (void*)0, (void*)0);
        *(u32*)((u8*)(void*)((u8*)p0 + 44) + 0) = (u32)r2;
    }
    void* r3 = func_@A2@();
    return;
}
