// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@((void*)D_@A2@);
    void* r2 = func_@A0@((void*)D_@A1@);
}
