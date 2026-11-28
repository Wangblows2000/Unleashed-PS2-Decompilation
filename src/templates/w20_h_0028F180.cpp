// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern void* D_@A1@;
extern "C" void* func_@SELF@() {
    void* t1 = D_@A0@;
    void* t2 = D_@A1@;
    D_@A0@ = (void*)((u8*)t1 + 24);
    D_@A1@ = (void*)((u8*)t2 + 1);
    return t1;
}
