// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    if (!r1) {
        f32 f1 = *(f32*)((u8*)p0 + 148);
        return;
    } else {
        f32 f2 = *(f32*)((u8*)r1 + 32);
        return;
    }
}
