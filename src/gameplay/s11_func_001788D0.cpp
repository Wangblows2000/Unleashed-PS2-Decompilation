#include "common.h"
extern "C" s32 func_001789B0(void* t, s32 i);
extern "C" s32 func_001789E0(void* t, s32 i);
extern "C" u32 func_00178A10(void* t, s32 b);
struct B { char pad[8]; u32* w; };
extern "C" s32 func_001788D0(B* t, s32 i) {
    u32 m = func_00178A10(t, func_001789E0(t, i));
    return (m & t->w[func_001789B0(t, i)]) != 0;
}
