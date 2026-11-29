#include "common.h"
extern "C" void func_001F9760(void* d, void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(void* p) { func_001F9760(this, p); }
    virtual ~C_0084A2C0() {}
};
struct S {
    char pad0[0xC];
    s32 nC;
    char pad10[0x47 - 0x10];
    u8 b47;
    char pad48[0x88 - 0x48];
    f32 f88;
    char pad8C[0x140 - 0x8C];
    f32 f140;
    f32 f144;
    f32 f148;
};
extern "C" void func_0024BF30(void* p, s32 a, s32 b);
extern "C" void* func_001EF220(void* p);
extern "C" void func_002746B0(S* s, void* p, C_0084A2C0* v, s32 n);
extern "C" void func_002725B0(S* s, void* p) {
    if (s->nC == 0) {
        func_0024BF30(p, 0xA2, 0);
        s->f140 *= 0.1f;
        if (s->f144 < 0.0f) s->f144 *= -0.2f;
        s->f148 *= 0.1f;
        s->b47 = 1;
    }
    if (s->nC < 2) {
        C_0084A2C0 v(func_001EF220(p));
        v.y = s->f88;
        func_002746B0(s, p, &v, 1);
    }
}
