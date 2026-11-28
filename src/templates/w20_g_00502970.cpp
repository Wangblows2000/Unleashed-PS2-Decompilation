// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 576), (void*)0, (void*)32);
    void* r2 = func_@A1@(p0);
}
