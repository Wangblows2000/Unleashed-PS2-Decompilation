// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 3464);
    void* r1 = func_@A0@(t1);
    void* t2 = *(void**)((u8*)r1 + 4);
    void* q1;
    if ((s32)(u32)t2 > 0) {
        *(u32*)((u8*)p0 + 2608) = (u32)(void*)0;
        *(u32*)((u8*)p0 + 2596) = (u32)(void*)0;
        *(u32*)((u8*)p0 + 2856) = (u32)(void*)0;
        void* r2 = func_@A1@(p0, (void*)D_@A2@);
        q1 = (void*)1;
    } else {
        q1 = (void*)0;
    }
    return q1;
}
