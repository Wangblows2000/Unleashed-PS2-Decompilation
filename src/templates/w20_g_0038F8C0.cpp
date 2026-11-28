// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    *(u32*)((u8*)p0 + 8) = (u32)(void*)D_@A3@;
    *(u32*)((u8*)p0 + 12) = (u32)p1;
    void* r2 = func_@A1@((void*)((u8*)p0 + 20), (void*)D_@A2@, p1);
    *(u32*)((u8*)p0 + 16) = (u32)(void*)0;
    return p0;
}
