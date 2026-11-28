// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 0);
    return func_@A0@(p0, (void*)((u8*)(void*)((u32)t1 & 32767) + 1), (void*)0);
}
