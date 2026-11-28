// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p0 + 1424);
    if (t1) {
        *(u32*)((u8*)p0 + 224) = (u32)p1;
        void* t2 = *(void**)((u8*)p0 + 1428);
        void* r1 = func_@A0@(t2, p1);
    } else {
        void* r2 = func_@A1@(p0, p1);
    }
    return;
}
