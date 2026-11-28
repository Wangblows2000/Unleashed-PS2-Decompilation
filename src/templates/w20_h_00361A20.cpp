// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*, void*);
extern void* D_@A1@;
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    void* t1 = D_@A1@;
    if (t1) {
        void* r1 = func_@A0@((void*)((u8*)t1 + 76), p0, p1, p2, p1, p0);
    }
    return;
}
