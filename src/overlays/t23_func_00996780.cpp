#include "common.h"
struct C_0086E170 {
    f32 x, y, z;
    C_0086E170() {}
    C_0086E170(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0086E170() {}
};
struct Q { u8 b[0x40]; };
struct E { u8 p[0xCD0]; f32 uCD0; };
struct S {
    u8 p0[0x4D0]; u8 u4D0[0x50]; C_0086E170 u520; u8 p1[0x5A0 - 0x530]; C_0086E170 u5A0;
    u8 p2[0xEB4 - 0x5B0]; E* uEB4;
};
extern "C" const char* D_0099BB48[];
extern "C" void func_009859D0(E*, const char*, Q*);
extern "C" C_0086E170 func_001F9D00(const Q*);
extern "C" C_0086E170 func_00985890(const C_0086E170&, const C_0086E170&);
extern "C" void func_001FA0A0(void*);
extern "C" void func_001FA0B0(void*, const C_0086E170&);
extern "C" C_0086E170 func_009968B0(E*);
extern "C" C_0086E170 func_00986D20(const C_0086E170&, f32);
extern "C" void func_001FA0D0(void*, f32, f32, f32);
extern "C" void func_001F94D0(C_0086E170*, f32);
extern "C" void func_00996780(S* s) {
    Q m;
    func_009859D0(s->uEB4, D_0099BB48[0], &m);
    func_00985890(s->u520, func_001F9D00(&m));
    func_001FA0A0(s->u4D0);
    func_001FA0B0(s->u4D0, func_001F9D00(&m));
    C_0086E170 r = func_00986D20(func_009968B0(s->uEB4), 1.5f);
    func_001FA0D0(s->u4D0, r.x, r.y, r.z);
    func_00985890(s->u5A0, C_0086E170(0.0f, 1.0f, 0.0f));
    func_001F94D0(&s->u5A0, s->uEB4->uCD0);
}
