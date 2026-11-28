// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* q1;
    if (p1) {
        q1 = (void*)1;
    } else {
        q1 = (void*)0;
    }
    return q1;
}
