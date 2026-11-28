// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 1620);
    void* q1;
    if ((void*)(u32)t1) {
        void* t2 = *(void**)((u8*)p0 + 1616);
        q1 = t2;
    } else {
        void* r1 = func_@A0@(p0);
        q1 = r1;
    }
    return q1;
}
