#include "common.h"
struct L { char pad[0x2C]; f32 a, b, c, d; };
extern "C" void func_00265B20(void* l, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void GimSonicRocketSideF_Construct(void* p, void* l);
extern "C" void func_003969A0(void* t) {
    L l;
    func_00265B20(&l, 0x3C, 0x10020005, t);
    l.a = 45.0f; l.b = 5.0f; l.c = 3.0f; l.d = 20.0f;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x2C0);
    if (z.q) GimSonicRocketSideF_Construct(z.q, &l);
}
