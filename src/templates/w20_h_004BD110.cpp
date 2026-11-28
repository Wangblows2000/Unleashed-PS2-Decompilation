// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*);
extern "C" void func_@SELF@(void* p0) {
    *(u8*)((u8*)p0 + 708) = (u8)(u32)(void*)0;
    void* r1 = func_@A0@((void*)((u8*)p0 + 44));
    void* r2 = func_@A1@(p0);
    if (r2) {
        void* r3 = func_@A2@(p0);
    }
    return;
}
