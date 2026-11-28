// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)24);
    void* q1;
    if (r1) {
        void* r2 = func_@A1@(r1, p0);
        *(u32*)((u8*)p0 + 0) = (u32)r2;
        q1 = r2;
    } else {
        *(u32*)((u8*)p0 + 0) = (u32)r1;
        q1 = r1;
    }
    return p0;
}
