#include "common.h"
extern "C" void func_00288FC0();
struct T2 { s32 a, b; };
extern "C" s32* func_0067B5B0(T2* t, s32 a, s32 b, s32 c, void (*fn)());
extern "C" s32 func_00289640(s32 a, s32 b, s32 c) {
    T2 t;
    t.a = c; t.b = -1;
    s32* r = func_0067B5B0(&t, a, b, 8, func_00288FC0);
    if (r) return r[1];
    return -1;
}
