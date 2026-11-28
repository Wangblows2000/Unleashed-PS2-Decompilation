// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@();
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@();
extern "C" void* func_@A4@(void*);
extern "C" void* func_@A5@(void*);
extern "C" void* func_@A6@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* r2 = func_@A1@();
    *(u32*)((u8*)p0 + 56) = (u32)(void*)0;
    void* r3 = func_@A2@(p0);
    void* r4 = func_@A3@();
    void* r5 = func_@A4@(r4);
    void* r6 = func_@A5@(p0);
    void* r7 = func_@A6@(p0);
}
