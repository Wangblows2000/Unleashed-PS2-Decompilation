// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, f32);
extern "C" void func_@SELF@(void* p0) {
    *(u32*)((u8*)p0 + 48) = (u32)(void*)1;
    *(u32*)((u8*)p0 + 52) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 56) = (u32)(void*)(-1);
    void* t1 = *(void**)((u8*)p0 + 32);
    f32 f2 = *(f32*)((u8*)p0 + 544);
    void* t3 = *(void**)((u8*)p0 + 548);
    void* r1 = func_@A0@(t1, (void*)0, (void*)((u8*)p0 + 464), t3, f2);
    *(u32*)((u8*)p0 + 552) = (u32)r1;
    return;
}
