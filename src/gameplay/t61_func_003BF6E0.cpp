#include "common.h"
struct L {
    char pad3c[44];
    int m3c;
    f32 m40;
    f32 m44;
    f32 m48;
    f32 m4c;
    f32 m50;
    int m54;
    int m58;
    int m5c;
    char pad64[4];
    int m64;
    f32 m68;
    f32 m6c;
    f32 m70;
    int m74;
    char tail[4];
};
extern "C" void func_00265C10(void* l, s32 a, s32 b, int c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_00967320(void* p, void* l);
extern "C" void func_003BF6E0(int a, int b) {
    L l;
    func_00265C10(&l, 0x6c, 0x2000001f, b);
    l.m40 = 1.0f;
    l.m44 = 5.0f;
    l.m48 = 5.0f;
    l.m6c = 3.0f;
    l.m70 = 6.0f;
    l.m68 = 300.0f;
    l.m5c = 1;
    l.m54 = -1;
    l.m4c = 1.0f;
    l.m50 = 1.0f;
    l.m3c = 0;
    l.m58 = 0;
    l.m64 = 0;
    l.m74 = 0;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0xd00);
    if (z.q) func_00967320(z.q, &l);
}
