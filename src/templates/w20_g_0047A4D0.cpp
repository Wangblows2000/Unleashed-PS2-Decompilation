// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 500), (void*)D_@A3@);
    void* r2 = func_@A1@((void*)((u8*)p0 + 524), (void*)D_@A2@);
}
