// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern "C" void* func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)(void*)((u32)p0 + (u32)(void*)131072) + -1168);
    if (t1) {
        void* r1 = func_@A0@(p0, t1, (void*)129904);
        return (void*)1;
    } else {
        return (void*)0;
    }
}
