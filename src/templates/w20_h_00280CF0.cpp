// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 4), (void*)((u8*)p1 + 4));
    void* t1 = *(void**)((u8*)p1 + 12);
    *(u32*)((u8*)p0 + 12) = (u32)t1;
    void* t2 = *(void**)((u8*)p1 + 16);
    *(u32*)((u8*)p0 + 16) = (u32)t2;
    f32 f3 = *(f32*)((u8*)p1 + 20);
    *(f32*)((u8*)p0 + 20) = f3;
    return;
}
