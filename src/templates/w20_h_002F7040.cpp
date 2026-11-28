// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" f32 func_@A1@(void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2) {
    *(u32*)((u8*)p0 + 24) = (u32)(void*)1;
    void* r1 = func_@A0@(p0, p1, p2);
    f32 r2 = func_@A1@(p2);
    *(f32*)((u8*)p0 + 20) = r2;
    return;
}
