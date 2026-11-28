// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@();
extern "C" void* func_@A2@(void*, void*);
extern "C" void* func_@A3@(void*);
extern "C" void* func_@SELF@(void* p0) {
    u16 t1 = *(u16*)((u8*)p0 + 486);
    void* r1 = func_@A0@((void*)(u32)t1);
    void* r2 = func_@A1@();
    void* r3 = func_@A2@(r2, (void*)((u32)r1 & 65535));
    void* q1;
    if (r3) {
        void* r4 = func_@A3@(p0);
        q1 = r4;
    } else {
        q1 = (void*)1;
    }
    return q1;
}
