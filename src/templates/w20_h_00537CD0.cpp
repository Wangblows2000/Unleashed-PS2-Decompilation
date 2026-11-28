// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0) {
    u16 t1 = *(u16*)((u8*)p0 + 4);
    *(u32*)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)(u32)t1 << 6)) + 72) = (u32)(void*)285212672;
    return;
}
