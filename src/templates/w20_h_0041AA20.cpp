// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*, void*);
extern "C" void* func_@A2@(void*, void*);
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 28) = (u32)(void*)D_@A3@;
    *(u32*)((u8*)p0 + 72) = (u32)(void*)D_@A4@;
    void* r2 = func_@A1@(p0, (void*)128, (void*)0, (void*)255, (void*)0);
    void* r3 = func_@A2@(p0, (void*)5);
    return p0;
}
