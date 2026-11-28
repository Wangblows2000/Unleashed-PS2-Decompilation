// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 488));
    if (!r1) {
        void* r2 = func_@A1@(p0, (void*)0);
        u8 t1 = *(u8*)((u8*)p0 + 529);
        *(u8*)((u8*)p0 + 529) = (u8)(u32)(void*)((u8*)(void*)(u32)t1 + 1);
    }
    return;
}
