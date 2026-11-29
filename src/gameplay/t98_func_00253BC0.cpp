#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Q { f32 q[4]; Q(const Q&); };
struct R { f32 m[16]; R(const R&); };
struct S { u32 u0; f32 f4; f32 f8; f32 fC; char pad10[0x40]; f32 f50; char pad54[4]; f32 f58; };
struct T { char pad[0x3CC]; s32 i3CC; char pad3D0[0x90]; char m460[0x10]; };
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" R func_001FA2C0(s32);
extern "C" Q func_001F8B90(const R&);
extern "C" f32 func_00516E00(f32);
extern "C" void func_001EF1E0(T*, const V&);
extern "C" void func_001EF2A0(T*, const Q&);
extern "C" V func_001DA790(const R&, const V&);
extern "C" V func_000DB420(const void*, const V&);
extern "C" V D_00880F30;
extern "C" void func_00253BC0(S* o, T* t, const V& v, s32 unused, const V& p) {
    s32 a = (s32)(10430.378f * func_0067B4B8(-o->f58, o->f50));
    s32 c = (s32)(10430.378f * func_0067B4B8(-p.z, p.x)) + 0x8000;
    a = a - c + 0x4000;
    R r = func_001FA2C0(a + 0x4000);
    Q q = func_001F8B90(r);
    f32 len = func_00516E00(p.x * p.x + p.z * p.z);
    V w(o->f4 + len * o->f50, v.y, o->fC + len * o->f58);
    s32 b = (o->u0 & 2) != 0;
    if (b) w.y = o->f8 + p.y;
    func_001EF1E0(t, w);
    func_001EF2A0(t, q);
    V u = func_001DA790(r, D_00880F30);
    t->i3CC = a;
    func_000DB420(t->m460, u);
}
