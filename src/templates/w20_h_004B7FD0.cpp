// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void* func_@SELF@(void* p0) {
    s16 t1 = *(s16*)((u8*)p0 + 1656);
    s16 t2 = *(s16*)((u8*)p0 + 1636);
    s16 t3 = *(s16*)((u8*)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)(s32)t1 << 1)) + 0);
    return (void*)((u32)(void*)((u32)(void*)(s32)t2 ^ (u32)(void*)(s32)t3) < (u32)(void*)1);
}
