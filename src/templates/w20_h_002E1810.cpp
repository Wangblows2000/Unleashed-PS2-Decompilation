// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    u8 L[8];
    *(u32*)(L + 0) = (u32)p1;
    void* r1 = func_@A0@((void*)(L + 4), p0, (void*)(L + 0));
    void* t1 = *(void**)(L + 4);
    return (void*)((u8*)t1 + 16);
}
