// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0, void* p1) {
    u16 t1 = *(u16*)((u8*)p0 + 4);
    void* t2 = *(void**)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 36);
    *(u16*)((u8*)t2 + 2) = (u16)(u32)(void*)20480;
    *(u16*)((u8*)t2 + 0) = (u16)(u32)(void*)0;
    *(u32*)((u8*)t2 + 4) = (u32)p1;
    void* t3 = *(void**)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 72);
    *(u32*)((u8*)t2 + 8) = (u32)t3;
    *(u32*)((u8*)t2 + 12) = (u32)(void*)0;
    *(u32*)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 72) = (u32)(void*)0;
    void* t4 = *(void**)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 36);
    *(u32*)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 36) = (u32)(void*)((u8*)t4 + 16);
    void* t5 = *(void**)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 60);
    *(u32*)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 60) = (u32)(void*)((u8*)t5 + 1);
    return;
}
