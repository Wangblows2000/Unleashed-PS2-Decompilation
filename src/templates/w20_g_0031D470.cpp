// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void* func_@SELF@(void* p0) {
    *(u32*)((u8*)p0 + 96) = (u32)(void*)D_@A0@;
    *(u32*)((u8*)p0 + 0) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 12) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 4) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 8) = (u32)(void*)(-1);
    return p0;
}
