// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern void* D_@A1@;
extern "C" void* func_@SELF@() {
    void* t1 = D_@A1@;
    void* q1;
    if (!t1) {
        q1 = (void*)0;
    } else {
        void* r1 = func_@A0@(t1);
        q1 = r1;
    }
    return q1;
}
