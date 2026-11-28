#include "common.h"
extern "C" s32 func_001789B0(void* t, s32 i);
extern "C" s32 func_001789E0(void* t, s32 i);
extern "C" u32 func_00178A10(void* t, s32 b);
struct B { char pad[8]; u32* w; };
extern "C" B* func_00178790(B* t, s32 i, u8 v) {
    s32 w = func_001789B0(t, i);
    s32 b = func_001789E0(t, i);
    u32* p = t->w + w;
    u32 m = func_00178A10(t, b);
    u32 x = *p & ~m;
    *p = x | ((u32)v << b);
    return t;
}
