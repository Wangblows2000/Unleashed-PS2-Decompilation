// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    void* r1 = func_@A0@(p0, (void*)0, p2);
    if (r1) {
        void* r2 = func_@A1@(r1, p1, (void*)1000, p2);
    }
    return;
}
