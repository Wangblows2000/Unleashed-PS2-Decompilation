// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void func_@SELF@(void* p0, f32 pf0, f32 pf1, f32 pf2, f32 pf3) {
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u8*)(void*)((u32)p0 & 255) + 4) << 4)) + 0) = pf0;
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u8*)(void*)((u32)p0 & 255) + 4) << 4)) + 4) = pf1;
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u8*)(void*)((u32)p0 & 255) + 4) << 4)) + 8) = pf2;
    *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u8*)(void*)((u32)p0 & 255) + 4) << 4)) + 12) = pf3;
    return;
}
