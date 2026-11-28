// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    if (!r1) {
        void* r2 = func_@A1@((void*)((u8*)p0 + 660), (void*)15, (void*)11, (void*)0, (void*)0);
        void* r3 = func_@A1@((void*)((u8*)p0 + 616), (void*)30, (void*)11, (void*)0, (void*)0);
    }
    return;
}
