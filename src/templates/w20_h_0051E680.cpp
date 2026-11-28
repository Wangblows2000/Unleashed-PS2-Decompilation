// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    return func_@A0@(p1, p0);
}
