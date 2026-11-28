// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern void* D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void* func_@SELF@() {
    void* t1 = D_@A1@;
    return func_@A0@(t1, (void*)0, (void*)D_@A3@, (void*)D_@A2@, (void*)0);
}
