// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 1016), p1, (void*)31, p3);
    *(u32*)((u8*)p0 + 1080) = (u32)p3;
    *(u32*)((u8*)p0 + 1084) = (u32)p2;
}
