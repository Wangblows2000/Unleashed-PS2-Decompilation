// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 96);
    void* r1 = func_@A0@(t1);
    void* t2 = *(void**)((u8*)p0 + 92);
    if (t2) {
        void* r2 = func_@A1@(t2);
    }
    return;
}
