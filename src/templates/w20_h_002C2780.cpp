// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 4);
    if (t1) {
        void* r1 = func_@A0@(t1, p1);
    }
    void* t2 = *(void**)((u8*)p0 + 8);
    if (t2) {
        void* r2 = func_@A1@(t2, p1);
    }
    return;
}
