// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@() {
    void* r1 = func_@A0@((void*)0);
    return (void*)((u32)r1 & 255);
}
