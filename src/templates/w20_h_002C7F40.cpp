// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    *(u32*)((u8*)p0 + 0) = (u32)t1;
    void* r1 = func_@A0@((void*)((u8*)p0 + 4), (void*)((u8*)p1 + 4));
    void* r2 = func_@A1@((void*)((u8*)p0 + 12), (void*)((u8*)p1 + 12));
    return p0;
}
