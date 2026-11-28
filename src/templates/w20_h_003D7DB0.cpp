// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* t1 = *(void**)((u8*)p0 + 24);
    void* q1;
    if (t1) {
        void* t2 = *(void**)((u8*)p0 + 4);
        void* r1 = func_@A0@(p2, t2, p1, t1, p3);
        q1 = (void*)1;
    } else {
        q1 = (void*)0;
    }
    return q1;
}
