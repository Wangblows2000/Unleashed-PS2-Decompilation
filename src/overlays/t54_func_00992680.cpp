#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE() { func_001F94C0(this); }
    CVector_BEETLE(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
    virtual ~CVector_BEETLE() {}
};
struct R { f32 x, y, z, w; };
struct M { char b[0x40]; };
struct O {
    u8 p0[0x520]; CVector_BEETLE u520; R u530; u8 p1[0x610 - 0x540]; R u610; u8 p2[0x660 - 0x620];
    CVector_BEETLE u660; R u670; u8 p3[0x698 - 0x680]; s32 u698; u8 p4[4]; f32 f6A0; u8 p5[0x718 - 0x6A4]; u8 u718[4];
};
extern "C" CVector_BEETLE func_00984AF0(CVector_BEETLE*, const CVector_BEETLE&);
extern "C" CVector_BEETLE func_00986E90(CVector_BEETLE*, CVector_BEETLE*);
extern "C" M func_001F8A30(const R*);
extern "C" void func_001F94E0(CVector_BEETLE*, const M&);
extern "C" R func_001F8AC0(CVector_BEETLE*, s32);
extern "C" void func_001FA0A0(M*);
extern "C" void func_001F9E80(M*, const R*);
extern "C" void func_001F92E0(CVector_BEETLE*, const CVector_BEETLE*);
extern "C" void func_001F8830(R*, const R*);
extern "C" void func_00278BB0(O*, const R*);
extern "C" void func_00278B40(O*, const CVector_BEETLE*);
extern "C" void func_001F8970(R*);
extern "C" void func_00992C00(O*, void*, s32, s32);
extern "C" s32 func_00992680(O* s, s32 mode) {
    CVector_BEETLE a;
    CVector_BEETLE b;
    CVector_BEETLE c;
    M m;
    R q;
    q.x = s->u610.x;
    q.y = s->u610.y;
    q.z = s->u610.z;
    q.w = s->u610.w;
    switch (mode) {
    case 0:
        func_00984AF0(&a, CVector_BEETLE(0.0f, 0.0f, -1.0f));
        func_00984AF0(&b, func_00984AF0(&c, CVector_BEETLE(-1.0f, 1.0f, 0.0f)));
        break;
    case 1:
        func_00984AF0(&a, CVector_BEETLE(0.0f, 0.0f, 1.0f));
        func_00984AF0(&b, func_00984AF0(&c, CVector_BEETLE(1.0f, 1.0f, 0.0f)));
        break;
    case 2:
        func_00984AF0(&a, CVector_BEETLE(1.0f, 0.0f, 0.0f));
        func_00984AF0(&b, func_00984AF0(&c, CVector_BEETLE(0.0f, 1.0f, -1.0f)));
        break;
    case 3:
        func_00984AF0(&a, CVector_BEETLE(-1.0f, 0.0f, 0.0f));
        func_00984AF0(&b, func_00984AF0(&c, CVector_BEETLE(0.0f, 1.0f, 1.0f)));
        break;
    }
    func_001F94E0(&a, func_001F8A30(&q));
    func_001F94E0(&b, func_001F8A30(&q));
    func_001F94E0(&c, func_001F8A30(&q));
    s->f6A0 += 8.0f;
    if (s->f6A0 < 90.0f) {
        s->u670 = func_001F8AC0(&a, (s32)(182.04443359375f * s->f6A0));
        func_001FA0A0(&m);
        func_001F9E80(&m, &s->u670);
        func_001F94E0(&c, m);
        func_00984AF0(&s->u660, func_00986E90(&c, &b));
    } else {
    CVector_BEETLE p(s->u520);
    CVector_BEETLE d(0.0f, 0.0f, 0.0f);
    R q2;
    q2.x = s->u530.x;
    q2.y = s->u530.y;
    q2.z = s->u530.z;
    q2.w = s->u530.w;
    s->f6A0 = 90.0f;
    switch (mode) {
    case 0: d.x = 2.0f; s->u698++; break;
    case 1: d.x = -2.0f; s->u698--; break;
    case 2: d.z = 2.0f; break;
    case 3: d.z = -2.0f; break;
    }
    func_001F94E0(&d, func_001F8A30(&q));
    func_001F92E0(&p, &d);
    s->u670 = func_001F8AC0(&a, (s32)(182.04443359375f * s->f6A0));
    func_001F8830(&s->u670, &q2);
    func_00278BB0(s, &s->u670);
    func_00278B40(s, &p);
    s->f6A0 = 0.0f;
    func_001F94C0(&s->u660);
    func_001F8970(&s->u670);
    func_00992C00(s, s->u718, 0, 0);
    return -1;
    }
    return mode;
}
