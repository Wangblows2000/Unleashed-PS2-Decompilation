// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)4);
    if (r1) {
        *(u32*)((u8*)r1 + 0) = (u32)(void*)0;
        *(u32*)((u8*)p0 + 0) = (u32)r1;
    } else {
        *(u32*)((u8*)p0 + 0) = (u32)r1;
    }
    return p0;
}
