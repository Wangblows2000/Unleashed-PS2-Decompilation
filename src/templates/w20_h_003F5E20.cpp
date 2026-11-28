// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    *(u32*)((u8*)p0 + 0) = (u32)t1;
    u16 t2 = *(u16*)((u8*)p1 + 4);
    *(u16*)((u8*)p0 + 4) = (u16)(u32)(void*)(u32)t2;
    u16 t3 = *(u16*)((u8*)p1 + 6);
    *(u16*)((u8*)p0 + 6) = (u16)(u32)(void*)(u32)t3;
    void* t4 = *(void**)((u8*)p1 + 8);
    *(u32*)((u8*)p0 + 8) = (u32)t4;
    void* t5 = *(void**)((u8*)p1 + 12);
    *(u32*)((u8*)p0 + 12) = (u32)t5;
    void* t6 = *(void**)((u8*)p1 + 16);
    *(u32*)((u8*)p0 + 16) = (u32)t6;
    void* t7 = *(void**)((u8*)p1 + 20);
    *(u32*)((u8*)p0 + 20) = (u32)t7;
    u16 t8 = *(u16*)((u8*)p1 + 24);
    *(u16*)((u8*)p0 + 24) = (u16)(u32)(void*)(u32)t8;
    u16 t9 = *(u16*)((u8*)p1 + 26);
    *(u16*)((u8*)p0 + 26) = (u16)(u32)(void*)(u32)t9;
    return p0;
}
