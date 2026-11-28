// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0) {
    *(u32*)((u8*)p0 + 0) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 12) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 16) = (u32)(void*)1;
    *(u32*)((u8*)p0 + 20) = (u32)(void*)0;
    return p0;
}
