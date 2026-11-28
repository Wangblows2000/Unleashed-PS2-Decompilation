// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    void* t1 = *(void**)((u8*)p1 + 0);
    void* t2 = *(void**)((u8*)p0 + 0);
    void* r1 = func_@A0@((void*)((u8*)t2 + 4), (void*)((u8*)t1 + 4));
    return p0;
}
