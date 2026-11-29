#include "common.h"
extern "C" void func_00288FB0();
struct T3 { s32 a, b, c; };
extern "C" s32* func_0067B5B0(T3* t, s32 a, s32 b, s32 c, void (*fn)());
struct S { char pad[0x2C]; s32 f2c; s32 f30; };
extern "C" s32* func_002892A0(s32 a, S* s) {
    T3 t;
    t.a = a; t.b = -1; t.c = -1;
    s32* r = func_0067B5B0(&t, s->f30, s->f2c, 0xC, func_00288FB0);
    if (r) return r;
    return 0;
}
