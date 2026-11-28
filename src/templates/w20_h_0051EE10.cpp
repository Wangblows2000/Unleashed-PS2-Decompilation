// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern "C" void* func_@SELF@(void* p0) {
    void* q1;
    if (!p0) {
        q1 = (void*)(-1);
    } else {
        void* t1 = D_@A0@;
        *(u32*)((u8*)p0 + 0) = (u32)t1;
        q1 = (void*)1;
    }
    return q1;
}
