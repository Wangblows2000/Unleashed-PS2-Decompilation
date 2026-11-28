// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*);
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 24);
    if (t1) {
        *(u32*)((u8*)t1 + 8) = (u32)(void*)D_@A4@;
        void* r1 = func_@A0@((void*)((u8*)t1 + 16), (void*)D_@A3@, (void*)16, (void*)3);
        void* r2 = func_@A1@(t1, (void*)0);
        void* r3 = func_@A2@(t1);
    }
    return;
}
