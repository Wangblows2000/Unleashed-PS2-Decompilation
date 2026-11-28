// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0) {
    *(u32*)((u8*)p0 + 20) = (u32)(void*)D_@A1@;
    void* r1 = func_@A0@((void*)((u8*)p0 + 8));
    *(u32*)((u8*)p0 + 0) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 4) = (u32)(void*)0;
    return p0;
}
