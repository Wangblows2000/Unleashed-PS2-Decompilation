#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct L {
    char pad[0x2C];
    s32 m2C;
    f32 m30, m34, m38, m3C, m40;
    s32 m44, m48, m4C;
    char pad50[4];
    f32 m54;
    s32 m58;
    f32 m5C, m60, m64;
    s32 m68, m6C;
    f32 m70;
    s32 m74;
    char tail[4];
};
extern "C" void func_00265C10(void* l, s32 a, s32 b, void* c);
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_0095CD40(void* p, void* l);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_002C5D30(s32, const C_0084A2C0&, s32, s32, f32);
extern "C" void func_003BF3B0(int a, void* b) {
    L l;
    func_00265C10(&l, 0x7C, 0x2000001E, b);
    l.m30 = 1.0f;
    l.m34 = 5.0f;
    l.m38 = 5.0f;
    l.m3C = 1.0f;
    l.m40 = 1.0f;
    l.m54 = 10.0f;
    l.m5C = 0.3f;
    l.m60 = 0.5f;
    l.m64 = 10.0f;
    l.m68 = 2;
    l.m70 = 300.0f;
    l.m2C = 0;
    l.m48 = 0;
    l.m58 = 0;
    l.m6C = 0;
    l.m4C = 0;
    l.m44 = 0;
    l.m74 = 0;
    func_002C5D30(0x73CAE, func_001F9D00(b), 0, 0, 500.0f);
    struct Z { void* q; };
    Z z; z.q = func_000D6BD0(0xDE0);
    if (z.q) func_0095CD40(z.q, &l);
}
