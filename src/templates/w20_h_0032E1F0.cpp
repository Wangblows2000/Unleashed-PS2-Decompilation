// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(void*);
extern "C" void* func_@A1@(void*, f32);
extern "C" void* func_@A2@(void*, void*);
extern "C" void* func_@A3@(void*, void*);
extern "C" void* func_@A4@(void*);
extern "C" void func_@SELF@(void* p0) {
    f32 r1 = func_@A0@(p0);
    void* r2 = func_@A1@((void*)((u8*)p0 + 492), r1);
    void* r3 = func_@A2@(p0, (void*)1);
    void* q1;
    if (r3) {
        void* r4 = func_@A3@(p0, (void*)1);
        void* r5 = func_@A4@(p0);
        q1 = r5;
    } else {
        q1 = r3;
    }
    return;
}
