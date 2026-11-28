// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern "C" void* func_@SELF@() {
    void* t1 = D_@A0@;
    void* q1;
    if ((u32)t1 == (u32)(void*)32) {
        q1 = (void*)1;
    } else {
        q1 = (void*)0;
    }
    return q1;
}
