// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0, (void*)0);
    void* r2 = func_@A0@(p0, (void*)2);
    *(u8*)((u8*)p0 + 514) = (u8)(u32)(void*)0;
    *(u32*)((u8*)p0 + 516) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 520) = (u32)(void*)0;
    u8 t1 = *(u8*)((u8*)p0 + 513);
    *(u8*)((u8*)p0 + 513) = (u8)(u32)(void*)((u8*)t1 + 1);
}
