// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern void* D_@A1@;
extern "C" void* func_@SELF@() {
    void* t1 = D_@A1@;
    void* q1;
    if (t1) {
        void* t2 = *(void**)((u8*)t1 + 80);
        void* r1 = func_@A0@(t2);
        q1 = r1;
    } else {
        q1 = (void*)0;
    }
    return q1;
}
