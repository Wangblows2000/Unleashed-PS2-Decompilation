// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(void* p0) {
    f32 f1 = *(f32*)((u8*)p0 + 284);
    *(f32*)((u8*)p0 + 288) = f1;
    *(u32*)((u8*)p0 + 272) = (u32)(void*)1;
    *(u32*)((u8*)p0 + 276) = (u32)(void*)0;
    *(u32*)((u8*)p0 + 280) = (u32)(void*)1;
    return func_@A0@(p0);
}
