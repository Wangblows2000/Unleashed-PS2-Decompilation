// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0) {
    *(u8*)((u8*)p0 + 0) = (u8)(u32)(void*)3;
    *(u8*)((u8*)p0 + 3) = (u8)(u32)(void*)0;
    *(u8*)((u8*)p0 + 2) = (u8)(u32)(void*)3;
}
