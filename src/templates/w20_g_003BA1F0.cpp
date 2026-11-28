// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(void* p0) {
    *(u32*)((u8*)p0 + 60) = (u32)(void*)D_@A2@;
    void* r1 = func_@A0@((void*)((u8*)p0 + 48));
    void* r2 = func_@A1@(p0);
    return p0;
}
