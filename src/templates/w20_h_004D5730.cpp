// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@(void*);
extern void* D_@A4@;
extern "C" void func_@SELF@(void* p0) {
    void* t1 = D_@A4@;
    void* t2 = *(void**)((u8*)t1 + 0);
    void* r1 = func_@A0@(t2);
    void* r2 = func_@A1@(p0);
    void* r3 = func_@A2@(p0);
    void* r4 = func_@A3@(p0);
    return;
}
