// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0, void* p1) {
    *(u32*)((u8*)p0 + 0) = (u32)(void*)D_@A1@;
    *(u32*)((u8*)p0 + 4) = (u32)(void*)0;
    void* t1 = *(void**)((u8*)p1 + 8);
    *(u32*)((u8*)p0 + 8) = (u32)t1;
    *(u32*)((u8*)p0 + 12) = (u32)(void*)3;
    *(u32*)((u8*)p0 + 16) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 20) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 24) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 28) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 32) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 36) = (u32)(void*)0;
    void* r1 = func_@A0@(p0, p1);
    return p0;
}
