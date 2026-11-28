// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 424);
    void* t2 = *(void**)((u8*)p0 + 412);
    s16 t3 = *(s16*)((u8*)(void*)((u32)(void*)((u32)t1 << 1) + (u32)(void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)(void*)((u32)(void*)((u32)t2 << 2) + (u32)t2) << 1))) + 0);
    return (void*)(s32)t3;
}
