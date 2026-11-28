// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 160);
    if (t1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 28));
        void* r2 = func_@A1@((void*)((u8*)p0 + 96), p0, (void*)775, (void*)0);
    }
    return;
}
