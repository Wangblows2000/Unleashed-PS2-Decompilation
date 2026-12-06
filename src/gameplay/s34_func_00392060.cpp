#include "common.h"
struct L { char pad[0x2C]; f32 a, b, c; s32 d, e, f; };
extern "C" void func_00265B20(void* l, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void GimRestartObject_Construct(void* p, void* l);
extern "C" void func_00392060(void* t) {
    L l;
    func_00265B20(&l, 0x44, 9, t);
    l.a = 50.0f; l.b = 50.0f; l.c = 10.0f;
    l.d = 0; l.e = 0; l.f = 0;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x1C0);
    if (z.q) GimRestartObject_Construct(z.q, &l);
}
