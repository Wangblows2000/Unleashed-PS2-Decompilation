// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern u8 D_@A2@[];
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@((void*)D_@A2@);
    if (!r1) {
        void* r2 = func_@A1@((void*)656297, (void*)16, (void*)1, (void*)0);
    }
    return;
}
