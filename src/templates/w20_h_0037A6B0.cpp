// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern void* D_@A1@;
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = D_@A1@;
    void* r1 = func_@A0@(t1, (void*)0, (void*)0);
    return (void*)((u32)(void*)((u32)p0 ^ (u32)r1) < (u32)(void*)1);
}
