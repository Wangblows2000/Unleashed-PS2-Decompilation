// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1, void* p2) {
    return func_@A0@((void*)((u8*)(void*)((u32)p0 + (u32)(void*)((u32)(void*)((u32)(void*)((u32)p1 << 1) + (u32)p1) << 2)) + 1092), p2, p2);
}
