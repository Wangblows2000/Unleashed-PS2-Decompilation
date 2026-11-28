// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern void* D_@A1@;
extern "C" void* func_@SELF@(void* p0) {
    u16 t1 = *(u16*)((u8*)p0 + 486);
    void* t2 = D_@A1@;
    void* r1 = func_@A0@(t2, (void*)(u32)t1);
    return (void*)1;
}
