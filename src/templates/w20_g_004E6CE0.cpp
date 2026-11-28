// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0) {
    *(u32*)((u8*)p0 + 28) = (u32)(void*)D_@A1@;
    void* r1 = func_@A0@((void*)((u8*)p0 + 16));
    *(u8*)((u8*)p0 + 36) = (u8)(u32)(void*)0;
    *(u8*)((u8*)p0 + 37) = (u8)(u32)(void*)0;
    return p0;
}
