// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 44);
    if (t1) {
        void* r1 = func_@A0@(t1);
    }
    void* r2 = func_@A1@(p0);
    *(u32*)((u8*)p0 + 48) = (u32)(void*)0;
    return (void*)1;
}
