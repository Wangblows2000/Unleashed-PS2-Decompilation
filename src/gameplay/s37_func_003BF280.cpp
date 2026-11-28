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
    f32 m64;
    f32 m68;
    f32 m6c;
    int m70;
    f32 m74;
    int m78;
    char tail[8];
};
extern "C" void func_00265C10(void* l, s32 a, s32 b, int c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_008EE990(void* p, void* l);
extern "C" void func_003BF280(int a, int b) {
    L l;
    func_00265C10(&l, 0x74, 0x20000014, b);
    l.m40 = 1.0f;
    l.m44 = 5.0f;
    l.m48 = 5.0f;
    l.m4c = 1.0f;
    l.m50 = 1.0f;
    l.m64 = 10.0f;
    l.m68 = 1.0f;
    l.m6c = 1.0f;
    l.m74 = 20.0f;
    l.m3c = 0;
    l.m58 = 0;
    l.m70 = 0;
    l.m5c = 0;
    l.m54 = 0;
    l.m78 = 0;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0xcf0);
    if (z.q) func_008EE990(z.q, &l);
}
