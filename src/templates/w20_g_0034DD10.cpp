// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, (void*)0, (void*)21640);
    *(u8*)((u8*)p0 + 0) = (u8)(u32)p1;
}
