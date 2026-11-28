// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern void* D_@A1@;
extern void* D_@A2@;
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 16));
    *(u32*)((u8*)p0 + 0) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 4) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 8) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 12) = (u32)(void*)0;
    D_@A1@ = (void*)0;
    D_@A2@ = (void*)0;
    return p0;
}
