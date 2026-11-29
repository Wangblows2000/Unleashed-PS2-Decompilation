#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct L_003BF4A0 {
    char pad[0x2C];
    int m2c; f32 m30; f32 m34; f32 m38; f32 m3c; f32 m40; int m44; int m48; int m4c;
    char pad50[4];
    f32 m54; int m58; f32 m5c; f32 m60; f32 m64; int m68; int m6c; f32 m70; int m74;
    char tail[4];
};
extern "C" void func_00265C10(void* l, s32 a, s32 b, int c);
extern "C" C_0084A2C0 func_001F9D00(void* m);
extern "C" void func_002C5D30(int id, const C_0084A2C0& v, int a, int b, f32 f);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_0095CD40(void* p, void* l);
extern "C" void func_003BF4A0(int a, void* b) {
    L_003BF4A0 l;
    func_00265C10(&l, 0x7C, 0x2000001E, (int)b);
    l.m30 = 1.0f;
    l.m34 = 5.0f;
    l.m38 = 5.0f;
    l.m3c = 1.0f;
    l.m40 = 1.0f;
    l.m54 = 10.0f;
    l.m58 = 1;
    l.m5c = 0.3f;
    l.m60 = 0.5f;
    l.m64 = 10.0f;
    l.m68 = 2;
    l.m70 = 300.0f;
    l.m2c = 0;
    l.m48 = 0;
    l.m6c = 0;
    l.m4c = 0;
    l.m44 = 0;
    l.m74 = 0;
    func_002C5D30(0x73CAE, func_001F9D00(b), 0, 0, 500.0f);
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0xDE0);
    if (z.q) func_0095CD40(z.q, &l);
}
