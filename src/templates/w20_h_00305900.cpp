// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    void* t2 = *(void**)((u8*)p0 + 0);
    void* t3 = *(void**)((u8*)t1 + 0);
    *(u32*)((u8*)t2 + 0) = (u32)t3;
    return p0;
}
