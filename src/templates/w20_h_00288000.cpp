// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, f32);
extern "C" void func_@SELF@(void* p0, f32 pf0) {
    f32 f1 = *(f32*)((u8*)p0 + 208);
    *(f32*)((u8*)p0 + 208) = pf0;
    void* t2 = *(void**)((u8*)p0 + 240);
    if (t2) {
        void* r1 = func_@A0@(t2, p0, f1);
    }
    return;
}
