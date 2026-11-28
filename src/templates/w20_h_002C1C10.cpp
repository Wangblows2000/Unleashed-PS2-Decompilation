// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* q1;
    if (r1) {
        void* r2 = func_@A1@(r1, (void*)0);
        q1 = r2;
    } else {
        q1 = r1;
    }
    void* r3 = func_@A2@(p0, (void*)0);
    void* q2;
    if (r3) {
        void* r4 = func_@A1@(r3, (void*)0);
        q2 = r4;
    } else {
        q2 = r3;
    }
    return;
}
