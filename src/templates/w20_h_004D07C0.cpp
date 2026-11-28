// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void* func_@SELF@(void* p0) {
    u8 t1 = *(u8*)((u8*)p0 + 480);
    return (void*)((u32)(void*)((u32)(void*)(u32)t1 ^ (u32)(void*)2) < (u32)(void*)1);
}
