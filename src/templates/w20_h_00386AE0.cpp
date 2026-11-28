// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, void*);
extern "C" void* func_@A2@(void*, void*, void*, void*, f32);
extern f32 D_@A3@;
extern "C" void func_@SELF@(void* p0) {
    void* r1 = func_@A0@(p0);
    *(u32*)((u8*)p0 + 92) = (u32)(void*)0;
    void* r2 = func_@A1@(r1, (void*)0);
    f32 f1 = D_@A3@;
    void* r3 = func_@A2@(r1, (void*)10, (void*)1, (void*)0, f1);
    return;
}
