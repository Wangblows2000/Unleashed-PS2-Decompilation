// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 32);
    f32 f2 = *(f32*)((u8*)t1 + 28);
    f32 f3 = *(f32*)((u8*)t1 + 24);
    *(u32*)((u8*)p0 + 12) = (u32)(void*)D_@A0@;
    *(f32*)((u8*)p0 + 0) = f3;
    *(f32*)((u8*)p0 + 4) = f2;
    *(u32*)((u8*)p0 + 8) = (u32)(void*)0;
    return;
}
