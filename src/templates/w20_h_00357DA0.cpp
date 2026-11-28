// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" f32 func_@A1@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    f32 r2 = func_@A1@(r1);
    *(f32*)((u8*)p0 + 92) = r2;
    return;
}
