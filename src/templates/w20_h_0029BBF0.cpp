// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern void* D_@A2@;
extern void* D_@A3@;
extern u8 D_@A4@[];
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 12);
    if (t1) {
        void* r1 = func_@A0@(p0);
        D_@A3@ = r1;
        void* r2 = func_@A1@((void*)D_@A4@);
        D_@A2@ = p0;
    }
    return;
}
