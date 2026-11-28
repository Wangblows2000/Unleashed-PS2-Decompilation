// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    f32 f1 = *(f32*)((u8*)p1 + 0);
    *(f32*)((u8*)p0 + 0) = f1;
    f32 f2 = *(f32*)((u8*)p1 + 4);
    *(f32*)((u8*)p0 + 4) = f2;
    void* t3 = *(void**)((u8*)p1 + 8);
    *(u32*)((u8*)p0 + 8) = (u32)t3;
    void* t4 = *(void**)((u8*)p1 + 12);
    *(u32*)((u8*)p0 + 12) = (u32)t4;
    void* r1 = func_@A0@((void*)((u8*)p0 + 16), (void*)((u8*)p1 + 16));
    return p0;
}
