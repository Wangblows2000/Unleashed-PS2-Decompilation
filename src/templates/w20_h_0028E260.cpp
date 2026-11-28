// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1, void* p2, void* p3) {
    void* t1 = *(void**)((u8*)p1 + 8);
    if ((s32)(u32)t1 >= 0) {
        void* r1 = func_@A0@(p0, t1, p1, (void*)0, p2, p3);
    }
    return;
}
