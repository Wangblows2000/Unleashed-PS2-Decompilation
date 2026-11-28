// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*, void*);
extern u8 D_@A3@[];
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@();
    void* r2 = func_@A1@(r1);
    if (r2) {
        *(u32*)((u8*)r1 + 2612) = (u32)(void*)1;
        void* r3 = func_@A2@(r1, (void*)D_@A3@);
    }
    return;
}
