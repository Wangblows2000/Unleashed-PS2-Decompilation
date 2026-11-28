// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 0) = (u32)(void*)D_@A1@;
    *(u32*)((u8*)p0 + 0) = (u32)(void*)D_@A2@;
    *(u64*)((u8*)p0 + 96) = (u64)(u32)(void*)0;
    *(u32*)((u8*)p0 + 0) = (u32)(void*)D_@A3@;
    *(u32*)((u8*)p0 + 120) = (u32)(void*)(-1);
    return p0;
}
