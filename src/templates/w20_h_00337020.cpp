// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    void* t1 = *(void**)((u8*)p0 + 128);
    if ((s32)(u32)t1 >= 0) {
        *(u32*)((u8*)(void*)((u8*)p0 + 128) + 0) = (u32)(void*)((u8*)t1 + 1);
    }
    return;
}
