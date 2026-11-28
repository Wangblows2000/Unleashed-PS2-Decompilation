// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern u8 D_@A0@;
extern void* D_@A1@;
extern "C" void* func_@SELF@() {
    u8 t1 = D_@A0@;
    void* q2;
    if ((void*)(u32)t1) {
        void* t2 = D_@A1@;
        void* t3 = *(void**)((u8*)t2 + 56);
        void* q1;
        if ((void*)((u32)(void*)((u32)t3 ^ (u32)(void*)1) < (u32)(void*)1)) {
            q1 = (void*)1;
        } else {
            q1 = (void*)0;
        }
        q2 = q1;
    } else {
        q2 = (void*)1;
    }
    return q2;
}
