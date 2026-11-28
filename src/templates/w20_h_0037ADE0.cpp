// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern void* D_@A2@;
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@((void*)0);
    void* q1;
    if (r1) {
        void* t1 = D_@A2@;
        void* r2 = func_@A1@(t1, (void*)0, (void*)0);
        *(u32*)((u8*)r1 + 836) = (u32)r2;
        q1 = r2;
    } else {
        q1 = r1;
    }
    return;
}
