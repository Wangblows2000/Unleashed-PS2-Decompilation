// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void func_@SELF@(void* p0, f32 pf0, f32 pf1, f32 pf2) {
    f32 f1 = -pf0;
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)p0 & 255) << 4)) + 0) = f1;
    f32 f2 = -pf1;
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)p0 & 255) << 4)) + 4) = f2;
    f32 f3 = -pf2;
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)p0 & 255) << 4)) + 8) = f3;
    *(u32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)p0 & 255) << 4)) + 12) = (u32)(void*)0;
    return;
}
