// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 48), p0, (void*)11, (void*)D_@A1@, (void*)1000);
    void* r2 = func_@A0@((void*)((u8*)p0 + 92), p0, (void*)7, (void*)D_@A2@, (void*)1000);
}
