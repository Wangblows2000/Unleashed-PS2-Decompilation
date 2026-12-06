#include "common.h"
struct L { char pad[0x2C]; s32 a, b; f32 c, d, e; s32 f; };
extern "C" void func_00265B20(void* l, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void GimSonicBobsleigh_Construct(void* p, void* l);
extern "C" void func_003941F0(void* t) {
    L l;
    func_00265B20(&l, 0x44, 0x10020003, t);
    l.a = 0; l.b = 0; l.c = 45.0f; l.d = 0.5f; l.e = 5.0f; l.f = 0;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x210);
    if (z.q) GimSonicBobsleigh_Construct(z.q, &l);
}
