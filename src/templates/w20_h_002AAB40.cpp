// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*, void*, void*);
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void func_@SELF@() {
    u8 L[16];
    void* r1 = func_@A0@();
    void* r2 = func_@A1@((void*)(L + 0), (void*)((u8*)r1 + 32), (void*)D_@A2@);
    *(u32*)(L + 12) = (u32)(void*)D_@A3@;
    return;
}
