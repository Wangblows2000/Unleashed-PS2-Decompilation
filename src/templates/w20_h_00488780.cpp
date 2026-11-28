// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 440);
    void* r1 = func_@A0@(t1);
    if (r1) {
        void* r2 = func_@A1@(p0, (void*)1);
        *(u32*)((u8*)p0 + 656) = (u32)(void*)0;
        *(u32*)((u8*)p0 + 652) = (u32)(void*)1;
    }
    return;
}
