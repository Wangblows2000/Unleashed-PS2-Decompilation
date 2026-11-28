// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 28) = (u32)(void*)D_@A1@;
    *(u32*)((u8*)p0 + 72) = (u32)(void*)D_@A2@;
    *(u8*)((u8*)p0 + 1344) = (u8)(u32)(void*)0;
    *(u32*)((u8*)p0 + 1616) = (u32)(void*)0;
    *(u8*)((u8*)p0 + 1620) = (u8)(u32)(void*)0;
    return p0;
}
