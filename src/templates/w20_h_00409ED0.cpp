// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    *(u8*)((u8*)p0 + 528) = (u8)(u32)(void*)0;
    *(u8*)((u8*)p0 + 529) = (u8)(u32)(void*)0;
    *(u32*)((u8*)p0 + 532) = (u32)(void*)0;
    void* t1 = *(void**)((u8*)p0 + 424);
    void* r1 = func_@A0@(t1);
    *(u8*)((u8*)p0 + 530) = (u8)(u32)r1;
    return;
}
