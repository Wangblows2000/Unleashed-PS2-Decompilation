// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    if (!r1) {
        void* r2 = func_@A1@((void*)((u8*)p0 + 456));
        void* r3 = func_@A2@((void*)((u8*)p0 + 192), (void*)((u8*)p0 + 424), (void*)261, (void*)0);
    }
    return;
}
