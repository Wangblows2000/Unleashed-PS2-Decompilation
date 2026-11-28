// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*);
extern u8 D_@A2@[];
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 444), (void*)D_@A2@);
    void* q1;
    if ((void*)((u32)r1 & 255)) {
        void* r2 = func_@A1@(p0);
        q1 = r2;
    } else {
        q1 = r1;
    }
    return;
}
