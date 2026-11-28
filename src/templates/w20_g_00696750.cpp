// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void* func_@A3@(void*);
extern "C" void* func_@A4@(void*, void*);
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@();
    void* r2 = func_@A1@(r1);
    void* r3 = func_@A2@(r1);
    void* r4 = func_@A3@(r1);
    void* r5 = func_@A4@(r1, (void*)72);
    void* r6 = func_@A4@(r1, (void*)74);
    void* r7 = func_@A4@(r1, (void*)75);
}
