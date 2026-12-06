#include "common.h"
struct L {
    char pad3c[44];
    int m3c;
    f32 m40;
    f32 m44;
    f32 m48;
    int m4c;
    int m50;
    int m54;
};
extern "C" void func_00265B20(void* l, s32 a, s32 b, int c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void GimSonicDashCircle_Construct(void* p, void* l);
extern "C" void func_003D5980(int a, int b) {
    L l;
    func_00265B20(&l, 0x48, 0x1002000b, a);
    l.m40 = 17.0f;
    l.m44 = 0.5f;
    l.m48 = 5.0f;
    l.m3c = 0;
    l.m4c = 0;
    l.m50 = 0;
    l.m54 = 0;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x240);
    if (z.q) GimSonicDashCircle_Construct(z.q, &l);
}
