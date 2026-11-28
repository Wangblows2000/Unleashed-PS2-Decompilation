// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern u8 D_@A1@[];
extern "C" void* func_@SELF@() {
    void* t1 = *(void**)D_@A1@;
    void* q1;
    if ((u32)t1 == (u32)(void*)46) {
        void* t2 = D_@A0@;
        q1 = t2;
    } else {
        q1 = (void*)0;
    }
    return q1;
}
