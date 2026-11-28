// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern u8 D_@A1@[];
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)D_@A1@;
    if (!t1) {
        D_@A0@ = p0;
    }
    return;
}
