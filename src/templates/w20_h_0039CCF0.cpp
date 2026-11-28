// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void* func_@A1@(void*, void*, void*, void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* t1 = *(void**)((u8*)p0 + 12);
    void* r1 = func_@A0@(t1, p1, p2, p3);
    void* t2 = *(void**)((u8*)p0 + 4);
    void* t3 = *(void**)((u8*)p0 + 240);
    void* r2 = func_@A1@(p2, t2, r1, t3, p3);
    return (void*)1;
}
