// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@();
    void* r2 = func_@A1@(r1, (void*)15);
    void* r3 = func_@A1@(r1, (void*)41);
    void* r4 = func_@A1@(r1, (void*)34);
}
