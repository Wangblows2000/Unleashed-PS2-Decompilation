// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0, (void*)D_@A2@, (void*)D_@A1@, (void*)16, (void*)4);
    *(u32*)((u8*)p0 + 64) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 68) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 72) = (u32)(void*)0;
    return p0;
}
