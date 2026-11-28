// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern void* D_@A1@;
extern void* D_@A2@;
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = D_@A1@;
    D_@A2@ = p0;
    return func_@A0@(t1, p0);
}
