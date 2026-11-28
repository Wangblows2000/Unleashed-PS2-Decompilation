// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u8*)((u8*)p0 + 104) = (u8)(u32)(void*)1;
    void* r2 = func_@A1@(r1, (void*)2);
}
