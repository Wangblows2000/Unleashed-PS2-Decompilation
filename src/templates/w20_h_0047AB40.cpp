// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*);
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 1064));
    void* q1;
    if (r1) {
        void* r2 = func_@A1@((void*)((u8*)p0 + 1024));
        q1 = r2;
    } else {
        q1 = (void*)1;
    }
    return q1;
}
