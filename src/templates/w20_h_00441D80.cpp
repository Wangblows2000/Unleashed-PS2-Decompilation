// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 528);
    if (t1) {
        void* r1 = func_@A0@((void*)((u8*)p0 + 420), t1, (void*)((u8*)p0 + 592), (void*)((u8*)p0 + 192));
    }
    return;
}
