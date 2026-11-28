// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*, void*);
extern void* D_@A3@;
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p1, p1);
    void* q1;
    if ((u32)r1 == (u32)(void*)1) {
        void* t1 = D_@A3@;
        void* r2 = func_@A1@(t1);
        void* r3 = func_@A2@(r2, (void*)1);
        q1 = (void*)0;
    } else {
        q1 = (void*)(-1);
    }
    return q1;
}
