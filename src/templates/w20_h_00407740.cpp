// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern u8 D_@A1@[];
extern "C" void func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 76);
    if ((u32)(void*)(u32)t1 == (u32)(void*)1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 32), p0, (void*)11, (void*)D_@A1@, (void*)0);
    }
    return;
}
