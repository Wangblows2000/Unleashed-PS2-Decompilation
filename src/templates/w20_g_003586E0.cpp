// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*, void*, void*);
extern "C" void* func_@A2@(void*);
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@((void*)((u8*)p0 + 476));
    void* r2 = func_@A1@((void*)((u8*)p0 + 192), (void*)((u8*)p0 + 444), (void*)257, (void*)0);
    void* r3 = func_@A2@((void*)((u8*)p0 + 508));
}
