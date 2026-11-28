// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void func_@SELF@(void* p0, void* p1) {
    if (p1) {
        void* r1 = func_@A0@((void*)((u8*)p1 + 12), (void*)(-1));
        void* r2 = func_@A1@(p1, (void*)(-1));
    }
    return;
}
