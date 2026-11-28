// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern "C" void* func_@SELF@() {
    void* t1 = D_@A0@;
    void* t2 = *(void**)((u8*)t1 + 0);
    void* q1;
    if ((u32)t2 != (u32)(void*)101) {
        q1 = (void*)0;
    } else {
        void* t3 = *(void**)((u8*)t1 + 8);
        *(u32*)((u8*)t1 + 8) = (u32)(void*)((u8*)t3 + 1);
        void* t4 = D_@A0@;
        void* t5 = *(void**)((u8*)t4 + 8);
        q1 = t5;
    }
    return q1;
}
