// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@A2@(void*, void*);
extern "C" void* func_@A3@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    u8 t1 = *(u8*)((u8*)p0 + 112);
    void* q1;
    if ((void*)(u32)t1) {
        void* r2 = func_@A1@(r1);
        q1 = r2;
    } else {
        q1 = (void*)(u32)t1;
    }
    void* r3 = func_@A2@((void*)((u8*)r1 + 1020), (void*)12);
    void* r4 = func_@A3@(p0);
    return;
}
