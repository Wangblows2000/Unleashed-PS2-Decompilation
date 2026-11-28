// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 24) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 28) = (u32)(void*)(-1);
    *(u32*)((u8*)p0 + 32) = (u32)(void*)(-1);
    *(u8*)((u8*)p0 + 36) = (u8)(u32)(void*)0;
    *(u8*)((u8*)p0 + 37) = (u8)(u32)(void*)0;
    *(u8*)((u8*)p0 + 38) = (u8)(u32)(void*)1;
    return p0;
}
