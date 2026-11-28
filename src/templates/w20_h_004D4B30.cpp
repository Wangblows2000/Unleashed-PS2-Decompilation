// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@();
    u8 t1 = *(u8*)((u8*)r1 + 4800);
    if (!(void*)(u32)t1) {
        void* r2 = func_@A1@(r1);
    }
    *(u8*)((u8*)r1 + 4805) = (u8)(u32)(void*)0;
    *(u8*)((u8*)r1 + 4806) = (u8)(u32)(void*)0;
    return;
}
