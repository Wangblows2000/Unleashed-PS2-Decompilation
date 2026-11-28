// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*, void*);
extern u8 D_@A2@[];
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p1, p1);
    void* r2 = func_@A1@(p1, (void*)D_@A2@, (void*)(-1));
    return (void*)1;
}
