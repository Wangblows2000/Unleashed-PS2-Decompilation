// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    f32 f1 = *(f32*)((u8*)p1 + 0);
    *(f32*)((u8*)p0 + 0) = f1;
    void* t2 = *(void**)((u8*)p1 + 12);
    *(u32*)((u8*)p0 + 4) = (u32)t2;
    *(u8*)((u8*)p0 + 8) = (u8)(u32)(void*)1;
    *(u32*)((u8*)p0 + 12) = (u32)p1;
    *(u32*)((u8*)p0 + 16) = (u32)p2;
    *(u32*)((u8*)p0 + 20) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 24) = (u32)(void*)0;
    return;
}
