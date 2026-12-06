#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_LANCER {
    f32 x, y, z;
    CVector_LANCER() { func_001F94C0(this); }
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_LANCER() {}
};
struct Q { f32 x, y, z, w; Q() {} Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct M { u8 b[0x40]; };
struct T0 { u8 p[0x1C]; };
struct S : T0 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const void* v24();
    u8 p20[0x4D0 - 0x20]; u8 u4D0[0x524 - 0x4D0]; f32 f524; u8 p528[8];
    Q q530; u8 p540[0x5CC - 0x540];
    s32 w5CC; u8 p5D0[4]; s32 w5D4; u8 p5D8[0x5EC - 0x5D8];
    f32 f5EC; f32 v5F0[4]; u8 p600[0x10]; Q q610; u8 u620[0x10]; f32 v630[4]; u8 u640[0x10];
    u8 u650[4]; f32 f654; u8 p658[8]; u8 u660[0x10]; s32 w670; u8 p674[4];
    u8 u678[0xC]; u8 u684[0xC]; u8 u690[0xC]; void* p69C;
};
extern "C" void func_001F92E0(void*, const void*);
extern "C" CVector_LANCER func_009865E0(const CVector_LANCER&, const void*);
extern "C" void Vec3_Normalize(CVector_LANCER*);
extern "C" Q func_001F8BE0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" void func_00278B40(S*, const CVector_LANCER*);
extern "C" void func_00278BB0(S*, const Q*);
extern "C" void func_0099AA40(S*, void*, s32, s32);
extern "C" void func_0099A870(S*, s32);
extern "C" CVector_LANCER func_00985EE0(const void*, const CVector_LANCER&);
extern "C" void func_0099A640(S*);
extern "C" void func_00279180(S*);
extern "C" void func_0023B010(S*, void*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001F9D70(M*, const void*);
extern "C" void func_002F39E0(void*, M*);
extern "C" void func_0099A200(S*);
extern "C" void func_00999AD0(S* s) {
    if (s->w5CC == 0) {
        CVector_LANCER v;
        Q q = s->q530;
        func_001F92E0(s->u620, s->u640);
        func_001F92E0(s->v5F0, s->u620);
        f32 t = s->f5EC; t += 0.05f;
        s->f5EC = t;
        if (t > 1.0f) s->f5EC = 1.0f;
        v.x = s->v5F0[0] + s->v630[0] * s->f5EC;
        v.y = s->v5F0[1] + s->v630[1] * s->f5EC;
        v.z = s->v5F0[2] + s->v630[2] * s->f5EC;
        CVector_LANCER d = func_009865E0(v, s->u660);
        Vec3_Normalize(&d);
        q = func_001F8BE0(CVector_LANCER(0.0f, 0.0f, 1.0f), d);
        func_00278B40(s, &v);
        func_00278BB0(s, &q);
        func_0099AA40(s, s->u678, 1, 0);
        if (v.y < s->f654) {
            v.y = s->f654;
            q = s->q610;
            func_00278B40(s, &v);
            func_00278BB0(s, &q);
            s->w5D4 = 0;
            func_0099A870(s, 1);
            func_0099AA40(s, s->u678, 2, 0);
            func_0099AA40(s, s->u684, 0, 0);
            func_0099AA40(s, s->u690, 0, 1);
        }
        func_00985EE0(s->u660, v);
    } else if (s->w5CC == 1) {
        func_0099A640(s);
        func_0099AA40(s, s->u690, 1, 0);
    }
    if (s->w670) {
        func_00279180(s);
        func_0023B010(s, s->u4D0);
    }
    if (s->w5CC == 0 && s->p69C) {
        M m;
        func_001FA490(&m, s->v24());
        func_001F9D70(&m, s->u650);
        func_002F39E0(s->p69C, &m);
    }
    if (s->f524 <= -1000.0f) func_0099A200(s);
}
