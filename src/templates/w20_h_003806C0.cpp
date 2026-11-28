// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 2552);
    if (!t1) {
        void* t2 = *(void**)((u8*)p0 + 2520);
        void* r1 = func_@A0@((void*)4, (void*)((u8*)p0 + 1312), t2, (void*)0, (void*)0);
    } else {
        void* t3 = *(void**)((u8*)p0 + 2520);
        void* r2 = func_@A0@((void*)5, (void*)((u8*)p0 + 1312), t3, (void*)0, (void*)0);
    }
    return;
}
