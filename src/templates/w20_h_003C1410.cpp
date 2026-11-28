// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 424);
    void* r1 = func_@A0@(t1, (void*)1);
    void* r2 = func_@A1@(p0, (void*)1, (void*)1);
    void* r3 = func_@A2@(p0, (void*)0);
    u8 t2 = *(u8*)((u8*)p0 + 529);
    *(u8*)((u8*)p0 + 529) = (u8)(u32)(void*)((u8*)(void*)(u32)t2 + 1);
    return;
}
