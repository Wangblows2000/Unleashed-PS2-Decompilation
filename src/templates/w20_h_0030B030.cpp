// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@((void*)64, p1);
    *(u32*)((u8*)p0 + 0) = (u32)r1;
    void* t1 = *(void**)((u8*)p1 + 0);
    void* r2 = func_@A1@(r1, t1);
    return p0;
}
