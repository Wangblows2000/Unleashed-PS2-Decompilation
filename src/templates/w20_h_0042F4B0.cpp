// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern "C" void* func_@A1@(void*, void*);
extern f32 D_@A2@;
extern f32 D_@A3@;
extern "C" f32 func_@SELF@() {
    void* r1 = func_@A0@();
    void* r2 = func_@A1@(r1, (void*)20);
    if (r2) {
        f32 f1 = D_@A3@;
        return f1;
    } else {
        f32 f2 = D_@A2@;
        return f2;
    }
}
