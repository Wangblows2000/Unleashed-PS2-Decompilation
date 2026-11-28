// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1, f32 pf0, f32 pf1) {
    *(u32*)((u8*)p0 + 1060) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 1064) = (u32)(void*)1;
    *(u32*)((u8*)p0 + 1068) = (u32)(void*)0;
    *(f32*)((u8*)p0 + 1072) = pf0;
    *(f32*)((u8*)p0 + 1076) = pf1;
    *(u32*)((u8*)p0 + 1148) = (u32)p1;
    return;
}
