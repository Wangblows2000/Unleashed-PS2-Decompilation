// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@();
extern "C" void* func_@A2@();
extern "C" void* func_@A3@(void*, void*);
extern "C" void* func_@A4@(void*, void*);
extern u8 D_@A5@[];
extern u8 D_@A6@[];
extern "C" void* func_@SELF@(void* p0) {
    *(u8*)((u8*)p0 + 0) = (u8)(u32)(void*)0;
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 12) = (u32)r1;
    void* r2 = func_@A1@();
    *(u32*)((u8*)p0 + 4) = (u32)r2;
    void* r3 = func_@A2@();
    *(u32*)((u8*)p0 + 8) = (u32)r3;
    void* r4 = func_@A3@(p0, (void*)D_@A5@);
    void* r5 = func_@A4@(p0, (void*)D_@A6@);
    return p0;
}
