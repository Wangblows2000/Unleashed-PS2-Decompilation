// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    u8 t1 = *(u8*)((u8*)p1 + 0);
    *(u8*)((u8*)p0 + 120) = (u8)(u32)(void*)(u32)t1;
    u8 t2 = *(u8*)((u8*)p1 + 1);
    *(u8*)((u8*)p0 + 121) = (u8)(u32)(void*)(u32)t2;
    return func_@A0@(p0, (void*)((u8*)p1 + 4));
}
