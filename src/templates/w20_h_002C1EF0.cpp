// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* r1 = func_@A0@(p0, p1, p2, p3);
    if (r1) {
        void* r2 = func_@A1@(r1, p3);
        void* r3 = func_@A2@(r1, p2);
    }
    return;
}
