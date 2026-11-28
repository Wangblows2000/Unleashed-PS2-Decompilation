// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern "C" void* func_@SELF@(void* p0) {
    void* q1;
    if (p0) {
        void* t1 = D_@A0@;
        D_@A0@ = p0;
        q1 = t1;
    } else {
        void* t2 = D_@A0@;
        q1 = t2;
    }
    return q1;
}
