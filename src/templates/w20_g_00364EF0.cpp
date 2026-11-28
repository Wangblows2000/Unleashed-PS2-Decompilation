// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@SELF@(void* p0) {
    *(u16*)((u8*)p0 + 0) = (u16)(u32)(void*)1;
    *(u16*)((u8*)p0 + 2) = (u16)(u32)(void*)0;
    *(u16*)((u8*)p0 + 4) = (u16)(u32)(void*)1;
    *(u16*)((u8*)p0 + 6) = (u16)(u32)(void*)25;
    void* r1 = func_@A0@(p0);
    void* r2 = func_@A1@(p0);
    return p0;
}
