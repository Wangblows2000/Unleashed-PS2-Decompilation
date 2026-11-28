// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    u8 L[4];
    void* r1 = func_@A0@(p1, (void*)(L + 0));
    void* r2 = func_@A1@(r1);
    return;
}
