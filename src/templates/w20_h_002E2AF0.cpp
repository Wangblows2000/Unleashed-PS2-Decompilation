// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 0);
    void* t2 = *(void**)((u8*)t1 + 20);
    void* q1;
    if (t2) {
        q1 = t2;
    } else {
        void* t3 = *(void**)((u8*)t1 + 4);
        q1 = t3;
    }
    void* t4 = *(void**)((u8*)q1 + 28);
    return t4;
}
