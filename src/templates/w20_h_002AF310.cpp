// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 0);
    void* r1 = func_@A0@((void*)((u8*)p0 + 48), t1);
    void* r2 = func_@A1@((void*)((u8*)p0 + 112));
    return;
}
