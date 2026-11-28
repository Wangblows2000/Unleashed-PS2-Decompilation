// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0, (void*)0);
    void* r2 = func_@A0@(p0, (void*)2);
    void* r3 = func_@A1@((void*)((u8*)p0 + 472));
    void* r4 = func_@A2@((void*)((u8*)p0 + 512));
    *(u8*)((u8*)p0 + 528) = (u8)(u32)(void*)3;
}
