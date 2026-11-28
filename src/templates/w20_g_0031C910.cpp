// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 8) = (u32)(void*)D_@A1@;
    *(u32*)((u8*)p0 + 48) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 0) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 40) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 44) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 36) = (u32)(void*)6;
    return p0;
}
