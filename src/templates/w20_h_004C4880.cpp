// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 412);
    if (t1) {
        void* r1 = func_@A0@(t1);
        if (r1) {
            *(u8*)((u8*)p0 + 612) = (u8)(u32)(void*)1;
            *(u8*)((u8*)p0 + 613) = (u8)(u32)(void*)0;
        }
    }
    return;
}
