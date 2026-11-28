// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void* func_@A3@(void*, void*);
extern "C" void* func_@A4@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* r2 = func_@A1@(r1, (void*)163);
    void* r3 = func_@A2@(r1, (void*)1);
    void* r4 = func_@A3@((void*)((u8*)r1 + 1020), (void*)3);
    void* r5 = func_@A4@(p0);
}
