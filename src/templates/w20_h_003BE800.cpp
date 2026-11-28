// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern void* D_@A3@;
extern "C" void* func_@SELF@() {
    void* r1 = func_@A0@();
    void* r2 = func_@A1@(r1, (void*)4);
    void* q1;
    if (!r2) {
        void* t1 = D_@A3@;
        void* r3 = func_@A2@(r1, t1);
        q1 = r3;
    } else {
        q1 = r2;
    }
    return (void*)1;
}
