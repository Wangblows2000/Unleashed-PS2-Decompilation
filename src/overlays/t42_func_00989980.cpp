#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct M { u8 b[64]; };
struct S { u8 p0[0x9E0]; V u9E0; u8 p9F0[0xD30 - 0x9F0]; V uD30; };
extern "C" V func_00987960(const V*, const V*);
extern "C" V func_00985B10(const V*, const V*);
extern "C" f32 func_001F93A0(const V*);
extern "C" f32 func_0067B530(f32, f32);
extern "C" f32 func_0067B488(f32);
extern "C" M func_001FA2C0(s32);
extern "C" void Vec3_Normalize(V*);
extern "C" void func_001F94D0(V*, f32);
extern "C" void func_001F94E0(V*, const M*);
extern "C" void func_001F92E0(V*, const V*);
extern "C" void func_00989980(S* s, const V* p) {
    V d = func_00985B10(&func_00987960(&s->uD30, p), &s->u9E0);
    d.y = 0.0f;
    if (func_001F93A0(&d) < 4.5f) {
        f32 l = func_001F93A0(p);
        f32 a = func_0067B530(l, 2.0f);
        f32 b = func_0067B530(4.5f, 2.0f);
        V r = func_00985B10(&s->uD30, &s->u9E0);
        r.y = 0.0f;
        f32 dd = func_001F93A0(&r);
        f32 dd2 = func_0067B530(dd, 2.0f); f32 ang = 0.0054931640625f * (f32)(s32)(10430.378f * func_0067B488(((a - b) + dd2) / (2.0f * dd) / l));
        const M& m0 = func_001FA2C0((s32)(182.04443f * ang));
        const M& m1 = func_001FA2C0((s32)(182.04443f * -ang));
        V n = func_00985B10(&s->u9E0, &s->uD30);
        Vec3_Normalize(&n);
        func_001F94D0(&n, func_001F93A0(p));
        V c0(n);
        V c1(n);
        func_001F94E0(&c0, &m0);
        func_001F94E0(&c1, &m1);
        V e0 = func_00985B10(&c0, p);
        V e1 = func_00985B10(&c1, p);
        if (func_001F93A0(&e0) <= func_001F93A0(&e1)) {
            func_001F92E0(&s->uD30, &c0);
        } else {
            func_001F92E0(&s->uD30, &c1);
        }
    } else {
        func_001F92E0(&s->uD30, p);
    }
}
