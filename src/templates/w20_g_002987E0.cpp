// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    *(u32*)((u8*)p0 + 240) = (u32)(void*)1;
    *(u32*)((u8*)p0 + 244) = (u32)p1;
    *(u32*)((u8*)p0 + 248) = (u32)p2;
    *(u32*)((u8*)p0 + 252) = (u32)(void*)0;
}
