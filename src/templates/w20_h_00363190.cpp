// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 0);
    void* q1;
    if (!t1) {
        q1 = (void*)0;
    } else {
        void* r1 = func_@A0@(p0);
        q1 = r1;
    }
    return q1;
}
