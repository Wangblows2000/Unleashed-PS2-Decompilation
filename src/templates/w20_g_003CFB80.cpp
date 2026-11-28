// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void* func_@A3@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, (void*)0);
    void* r2 = func_@A1@(r1, p1);
    void* r3 = func_@A2@(p0, (void*)0);
    void* r4 = func_@A3@(r3, p1);
}
