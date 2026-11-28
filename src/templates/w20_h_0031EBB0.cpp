// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern void* D_@A0@;
extern "C" void func_@SELF@(void* p0, f32 pf0) {
    void* t1 = D_@A0@;
    f32 f2 = *(f32*)((u8*)t1 + 4976);
    f32 f3 = pf0 / f2;
    f32 f4 = 24.5f * f3;
    *(f32*)((u8*)p0 + 356) = f4;
    return;
}
