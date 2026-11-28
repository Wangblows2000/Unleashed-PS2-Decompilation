// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@(void*);
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@((void*)1);
    void* r2 = func_@A1@((void*)0, (void*)0, (void*)0, (void*)0);
    void* r3 = func_@A2@((void*)1);
    void* r4 = func_@A3@((void*)0);
}
