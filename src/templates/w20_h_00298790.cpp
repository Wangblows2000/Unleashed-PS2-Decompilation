// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, f32);
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 40);
    if (!t1) {
        *(u32*)((u8*)p0 + 48) = (u32)(void*)1;
        *(u32*)((u8*)p0 + 52) = (u32)(void*)13;
        *(u32*)((u8*)p0 + 56) = (u32)(void*)(-1);
        void* t2 = *(void**)((u8*)p0 + 32);
        void* r1 = func_@A0@(t2, (void*)13, (void*)((u8*)p0 + 352), (void*)0, 0.0f);
    }
    return;
}
