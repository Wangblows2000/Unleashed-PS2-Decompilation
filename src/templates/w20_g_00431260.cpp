// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* r2 = func_@A1@(p0);
    void* r3 = func_@A2@(p0);
    void* r4 = func_@A3@(p0, (void*)3);
    *(u8*)((u8*)p0 + 559) = (u8)(u32)(void*)30;
    u8 t1 = *(u8*)((u8*)p0 + 557);
    *(u8*)((u8*)p0 + 557) = (u8)(u32)(void*)((u8*)t1 + 1);
}
