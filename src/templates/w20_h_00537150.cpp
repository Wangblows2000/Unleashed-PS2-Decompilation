// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern void* D_@A1@;
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = D_@A1@;
    if (!p0) {
        void* t2 = D_@A0@;
        D_@A1@ = t2;
    } else {
        D_@A1@ = p0;
    }
    return t1;
}
