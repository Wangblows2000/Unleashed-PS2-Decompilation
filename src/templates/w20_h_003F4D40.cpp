// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*, void*);
extern u8 D_@A3@[];
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p1, (void*)D_@A3@);
    if ((s32)(u32)r1 >= 0) {
        void* r2 = func_@A1@(p1, (void*)0);
        void* t1 = *(void**)((u8*)r2 + 20);
        void* r3 = func_@A2@((void*)((u8*)p0 + 92), t1, (void*)1);
    }
    return;
}
