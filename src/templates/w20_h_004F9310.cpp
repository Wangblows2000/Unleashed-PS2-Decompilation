// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern u8 D_@A1@;
extern "C" void func_@SELF@() {
    u8 t1 = D_@A1@;
    if ((void*)(u32)t1) {
        void* r1 = func_@A0@();
        D_@A1@ = (u8)(u32)(void*)0;
    }
    return;
}
