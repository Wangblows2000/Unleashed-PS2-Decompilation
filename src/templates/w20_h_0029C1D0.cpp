// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern void* D_@A2@;
extern u8 D_@A3@[];
extern "C" void* func_@SELF@(void* p0) {
    void* q1;
    if (p0) {
        void* r1 = func_@A0@((void*)D_@A3@);
        D_@A2@ = (void*)1;
        q1 = r1;
    } else {
        void* r2 = func_@A0@((void*)0);
        D_@A2@ = (void*)0;
        void* r3 = func_@A1@((void*)0, (void*)0);
        q1 = r3;
    }
    return q1;
}
