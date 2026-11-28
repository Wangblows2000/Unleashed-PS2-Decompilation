// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    if (r1) {
        void* t1 = *(void**)((u8*)p0 + 416);
        void* r2 = func_@A1@(t1, (void*)1);
        u8 t2 = *(u8*)((u8*)p0 + 424);
        *(u8*)((u8*)p0 + 424) = (u8)(u32)(void*)((u8*)(void*)(u32)t2 + 1);
    }
    return;
}
