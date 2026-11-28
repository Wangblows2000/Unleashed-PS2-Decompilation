// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    void* t1 = *(void**)((u8*)p2 + 0);
    void* q1;
    if ((void*)((u32)t1 & 1)) {
        void* t2 = *(void**)((u8*)p2 + 8);
        q1 = t2;
    } else {
        q1 = (void*)((u8*)p2 + 1);
    }
    void* r1 = func_@A0@(p1, p1, p2);
    void* r2 = func_@A1@(p0, r1, q1);
    return;
}
