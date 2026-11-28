// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0, void* p1) {
    *(u8*)((u8*)p0 + 24) = (u8)(u32)(void*)0;
    *(u64*)((u8*)p0 + 0) = (u64)(u32)(void*)0;
    *(u64*)((u8*)p0 + 8) = (u64)(u32)(void*)6;
    *(u8*)((u8*)p0 + 16) = (u8)(u32)p1;
    *(u16*)((u8*)p0 + 18) = (u16)(u32)(void*)4098;
    *(u8*)((u8*)p0 + 21) = (u8)(u32)(void*)0;
    *(u8*)((u8*)p0 + 20) = (u8)(u32)(void*)0;
    return p0;
}
