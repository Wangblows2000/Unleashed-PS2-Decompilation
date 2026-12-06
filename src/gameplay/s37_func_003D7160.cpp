#include "common.h"
struct L {
    char pad3c[44];
    int m3c;
    f32 m40;
    f32 m44;
    int m48;
};
extern "C" void func_00265B20(void* l, s32 a, s32 b, int c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void GimSonicDashPanel_Construct(void* p, void* l);
extern "C" void func_003D7160(int a, int b) {
    L l;
    func_00265B20(&l, 0x3c, 0x1002000a, a);
    l.m40 = 0.25f;
    l.m44 = 100.0f;
    l.m48 = 1;
    l.m3c = 0;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x1b0);
    if (z.q) GimSonicDashPanel_Construct(z.q, &l);
}
