// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern u8 D_@A1@[];
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 164);
    void* q1;
    if (!t1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 112), (void*)D_@A1@);
        q1 = r1;
    } else {
        q1 = (void*)1;
    }
    return q1;
}
