// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, f32, f32, f32);
extern f32 D_@A2@;
extern "C" void func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    f32 f1 = D_@A2@;
    void* r2 = func_@A1@(p1, 0.0f, f1, 0.0f);
    return;
}
