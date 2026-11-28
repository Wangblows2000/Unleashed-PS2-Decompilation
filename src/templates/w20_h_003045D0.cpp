// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*);
extern "C" f32 func_@SELF@(void* p0, void* p1) {
    void* r1 = func_@A0@(p0, p1);
    void* r2 = func_@A0@((void*)((u8*)p0 + 8), (void*)((u8*)p1 + 8));
    void* r3 = func_@A0@((void*)((u8*)p0 + 16), (void*)((u8*)p1 + 16));
    f32 f1 = *(f32*)((u8*)p1 + 24);
    *(f32*)((u8*)p0 + 24) = f1;
    return f1;
}
