// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 4);
    if (t1) {
        void* t2 = *(void**)((u8*)p0 + 0);
        void* t3 = *(void**)((u8*)t1 + 28);
        void* t4 = *(void**)((u8*)t1 + 4);
        void* r1 = func_@A0@(t3, t4, t2);
    }
    return;
}
