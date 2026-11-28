// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@[];
extern "C" void* func_@SELF@(void* p0) {
    return (void*)((u32)(void*)D_@A0@ + (u32)(void*)((u32)p0 << 4));
}
