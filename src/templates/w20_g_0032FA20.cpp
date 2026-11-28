// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0, (void*)1);
    *(u32*)((u8*)p0 + 0) = (u32)(void*)D_@A1@;
    *(u8*)((u8*)p0 + 112) = (u8)(u32)(void*)1;
    *(u32*)((u8*)p0 + 116) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 120) = (u32)(void*)0;
    return p0;
}
