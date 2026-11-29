#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct S1 { u8 p0[8]; s32 u8_; u8 p1[0x140 - 0xC]; V v140; u8 p2[0x160 - 0x150]; V v160; };
struct S0 {
    u8 p0[0x37C]; u8 b37C; u8 p1[2]; u8 b37F; u8 p2[0x3E0 - 0x380]; f32 f3E0;
    u8 p3[0x438 - 0x3E4]; u16 h438; u8 p4[0x860 - 0x43A]; u8 u860[4];
    u8 p5[0x1680 - 0x864]; u8 u1680[4]; u8 p6[0x17D0 - 0x1684]; V v17D0; V v17E0;
};
extern "C" {
extern V D_007C2DD0;
void func_0024BF30(S0*, s32, s32);
void func_002485E0(S0*, s32, s32);
V func_002726C0(S1*, const V&, const V&, s32);
V func_000DB420(V*, const V&);
void func_0024B900(S0*, void*);
void func_00248520(S0*, f32, const V&);
f32 func_00260100(void*);
f32 func_002600C0(void*);
s32 func_0024C300(S0*);
void func_0024C2C0(S0*, f32);
V func_0016FF70(const V&);
void func_002676B0(S1*, s32, S0*);
f32 func_00518920(s32);
f32 func_002726B0(S1*);
V func_0016F6E0(const V&, f32);
V func_0016F6D0(const V&, f32);
V func_000ED300(const V&, const V&);
V* func_001EF220(S0*);
}
extern "C" void func_0026AAB0(S1* s, S0* o) {
    f32 t;
    f32 r = 0.0f;
    V e(o->v17E0);
    switch (s->u8_) {
    case 0: {
        func_0024BF30(o, 0x16, 0);
        o->h438 |= 0x2000;
        o->b37C = 0;
        s->u8_++;
        func_002485E0(o, 1, 0);
        o->b37F = 1;
        V d(o->v17D0);
        func_000DB420(&s->v160, func_002726C0(s, d, e, 0));
        func_0024B900(o, o->u1680);
        func_00248520(o, 1.0f, e);
        func_000DB420(&s->v140, D_007C2DD0);
        break;
    }
    case 1:
    case 2:
        t = func_00260100(o->u860);
        r = func_002600C0(o->u860) / t;
        if (func_0024C300(o)) {
            o->b37F = 0;
            o->b37C = 0;
            s->u8_++;
            func_0024C2C0(o, 0.0f);
            func_00248520(o, 1.0f, func_0016FF70(e));
            func_002676B0(s, 6, o);
            r = 1.0f;
        }
        break;
    }
    t = r + 3.0f * func_00518920(((s32)(512.0f * r) << 15) / 512);
    V c = func_0016F6E0(o->v17E0, func_002726B0(s));
    V b = func_000ED300(func_0016F6D0(c, t), o->v17D0);
    V a(*func_001EF220(o));
    s->v140.x = (b.x - a.x) / o->f3E0;
    s->v140.z = (b.z - a.z) / o->f3E0;
    if (r > 0.9f) {
        func_00248520(o, 0.5f, func_0016FF70(e));
    }
}
