// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void* func_@A3@(void*, void*);
extern void* D_@A4@;
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* r2 = func_@A1@(r1);
    void* t1 = D_@A4@;
    void* t2 = *(void**)((u8*)t1 + 1784);
    void* r3 = func_@A2@(t2, (void*)0);
    void* r4 = func_@A3@(r1, (void*)((u8*)p0 + 96));
    return;
}
