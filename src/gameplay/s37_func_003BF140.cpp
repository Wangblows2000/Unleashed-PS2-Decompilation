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
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    f32 m74;
    int m78;
    int m7c;
    char tail[4];
};
extern "C" void func_00265C10(void* l, s32 a, s32 b, int c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_008CF520(void* p, void* l);
extern "C" void func_003BF140(int a, int b) {
    L l;
    func_00265C10(&l, 0x74, 0x20000012, b);
    l.m3c = 0;
    l.m40 = 1.0f;
    l.m44 = 5.0f;
    l.m48 = 5.0f;
    l.m4c = 1.0f;
    l.m50 = 1.0f;
    l.m54 = 0;
    l.m58 = 0;
    l.m5c = 0;
    l.m60 = 0;
    l.m64 = 0;
    l.m68 = 0;
    l.m6c = 0;
    l.m70 = 0;
    l.m74 = 8.0f;
    l.m78 = 0;
    l.m7c = 1;
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0x1140);
    if (z.q) func_008CF520(z.q, &l);
}
