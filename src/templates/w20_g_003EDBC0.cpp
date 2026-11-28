// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*, void*, void*);
extern "C" void* func_@A1@(void*);
extern u8 D_@A2@[];
extern u8 D_@A3@[];
extern "C" void* func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0, (void*)D_@A3@, (void*)D_@A2@, (void*)16, (void*)2);
    void* r2 = func_@A1@(p0);
    return p0;
}
