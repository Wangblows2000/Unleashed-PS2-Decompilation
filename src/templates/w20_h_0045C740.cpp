// Family template (auto-derived from the instruction sequence; roles and types UNKNOWN).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* func_@A0@(void*, void*, void*);
extern f32 D_@A1@;
extern f32 D_@A2@;
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern "C" void func_@SELF@(void* p0) {
    void* t1 = *(void**)((u8*)p0 + 264);
    void* t2 = *(void**)((u8*)t1 + 240);
    void* r1 = func_@A0@(t2, (void*)D_@A3@, (void*)D_@A4@);
    f32 f3 = D_@A2@;
    f32 f4 = D_@A1@;
    f32 f5 = f3 * f4;
    *(f32*)((u8*)p0 + 128) = f5;
    void* t6 = *(void**)((u8*)p0 + 124);
    *(u32*)((u8*)p0 + 124) = (u32)(void*)((u8*)t6 + 1);
    return;
}
