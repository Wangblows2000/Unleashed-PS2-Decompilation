// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"

extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 296);
    if (t1) {
        void* t2 = *(void**)((u8*)p0 + 300);
        if (t2) {
            *(u32*)((u8*)t2 + 356) = (u32)(void*)0;
            *(u32*)((u8*)t2 + 360) = (u32)(void*)1;
        }
    }
    return;
}
