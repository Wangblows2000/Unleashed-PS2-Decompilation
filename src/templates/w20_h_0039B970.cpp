// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" f32 func_@A0@(void*, void*);
extern "C" void* func_@SELF@(void* p0, void* p1) {
    u16 t1 = *(u16*)((u8*)p1 + 2);
    f32 r1 = func_@A0@((void*)(u32)t1, p1);
    *(f32*)((u8*)p0 + 0) = r1;
    return (void*)((u8*)p1 + 4);
}
