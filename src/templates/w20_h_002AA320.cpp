// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern f32 D_@A1@;
extern f32 D_@A2@;
extern "C" f32 func_@SELF@() {
    void* r1 = func_@A0@();
    f32 f1 = D_@A1@;
    f32 f2 = D_@A2@;
    f32 f3 = f1 * f2;
    *(f32*)((u8*)r1 + 52) = f3;
    return f3;
}
