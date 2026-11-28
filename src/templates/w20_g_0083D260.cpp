// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern u8 D_@A5@[];
extern "C" void func_@SELF@() {
    void* r1 = func_@A0@((void*)D_@A5@);
    void* r2 = func_@A1@((void*)D_@A4@, (void*)D_@A2@, (void*)D_@A3@);
}
