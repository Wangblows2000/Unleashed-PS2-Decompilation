// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    *(u32*)((u8*)p0 + 12) = (u32)(void*)D_@A1@;
    *(u32*)((u8*)p0 + 0) = (u32)(void*)0;
    f32 f1 = *(f32*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)(void*)((u32)p1 << 2) + (u32)p1) << 2)) + 0);
    *(f32*)((u8*)p0 + 4) = f1;
    *(u32*)((u8*)p0 + 8) = (u32)(void*)0;
    return;
}
