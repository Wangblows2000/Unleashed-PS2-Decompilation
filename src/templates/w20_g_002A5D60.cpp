// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* r2 = func_@A1@(r1, (void*)27);
    void* r3 = func_@A1@(r1, (void*)64);
    *(u8*)((u8*)p0 + 112) = (u8)(u32)(void*)0;
    void* r4 = func_@A2@(p0);
}
