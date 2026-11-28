// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@();
extern "C" void* func_@SELF@() {
    void* r1 = func_@A0@();
    void* r2 = func_@A1@();
    return (void*)0;
}
