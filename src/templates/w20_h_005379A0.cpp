// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 4);
    *(u16*)((u8*)t1 + 2) = (u16)(u32)(void*)20480;
    *(u16*)((u8*)t1 + 0) = (u16)(u32)(void*)0;
    *(u32*)((u8*)t1 + 4) = (u32)p1;
    void* t2 = *(void**)((u8*)p0 + 40);
    *(u32*)((u8*)t1 + 8) = (u32)t2;
    *(u32*)((u8*)t1 + 12) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 40) = (u32)(void*)0;
    void* t3 = *(void**)((u8*)p0 + 4);
    *(u32*)((u8*)p0 + 4) = (u32)(void*)((u8*)t3 + 16);
    void* t4 = *(void**)((u8*)p0 + 28);
    *(u32*)((u8*)p0 + 28) = (u32)(void*)((u8*)t4 + 1);
    return;
}
