// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern u8 D_@A1@[];
extern "C" void func_@SELF@() {
    void* t1 = *(void**)D_@A0@;
    if (t1) {
        *(u16*)((u8*)t1 + 2) = (u16)(u32)(void*)12288;
        *(u16*)((u8*)t1 + 0) = (u16)(u32)(void*)5;
        *(u32*)((u8*)t1 + 4) = (u32)(void*)D_@A1@;
        *(u32*)((u8*)t1 + 12) = (u32)(void*)0;
    }
    return;
}
