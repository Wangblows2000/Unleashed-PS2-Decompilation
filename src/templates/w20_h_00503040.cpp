// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@();
extern void* D_@A1@;
extern "C" void func_@SELF@() {
    void* t1 = D_@A1@;
    D_@A1@ = (void*)((u8*)t1 + -1);
    if (!(void*)((u8*)t1 + -1)) {
        void* r1 = func_@A0@();
    }
    return;
}
