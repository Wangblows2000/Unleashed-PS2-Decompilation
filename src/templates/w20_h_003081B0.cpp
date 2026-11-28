// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@SELF@(void* p0) {
    if (p0) {
        void* r1 = func_@A0@(p0);
    }
    return (void*)0;
}
