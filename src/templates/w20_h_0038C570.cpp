// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    void* r1 = func_@A0@(t1, p1);
    void* t2 = *(void**)((u8*)p1 + 0);
    *(u8*)((u8*)p0 + 468) = (u8)(u32)t2;
    return (void*)1;
}
