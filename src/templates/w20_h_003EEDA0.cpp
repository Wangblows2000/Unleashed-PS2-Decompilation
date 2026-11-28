// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 484);
    if ((u32)(void*)(u32)t1 != (u32)(void*)1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 460));
        void* r2 = func_@A1@((void*)((u8*)p0 + 192), (void*)((u8*)p0 + 428), (void*)257, (void*)0);
    }
    return;
}
