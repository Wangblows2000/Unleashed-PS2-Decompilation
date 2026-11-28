// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    void* t2 = *(void**)((u8*)p0 + 0);
    f32 f3 = *(f32*)((u8*)t1 + 0);
    *(f32*)((u8*)t2 + 0) = f3;
    f32 f4 = *(f32*)((u8*)t1 + 4);
    *(f32*)((u8*)t2 + 4) = f4;
    f32 f5 = *(f32*)((u8*)t1 + 8);
    *(f32*)((u8*)t2 + 8) = f5;
    f32 f6 = *(f32*)((u8*)t1 + 12);
    *(f32*)((u8*)t2 + 12) = f6;
    return p0;
}
