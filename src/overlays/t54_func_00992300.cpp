#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_BEETLE {
    f32 x, y, z;
    CVector_BEETLE() { func_001F94C0(this); }
    virtual ~CVector_BEETLE() {}
    virtual void unk_v1();
};
struct R { f32 x, y, z, w; };
struct Q4 { f32 x, y, z, w; Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) {}
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_0098D2F0_0098F3A0 {
    char pad[0xC];
    CO_0098D2F0_0098F3A0(const char* s);
    ~CO_0098D2F0_0098F3A0();
};
struct O {
    u8 p0[0x4D0]; u8 u4D0[0x594 - 0x4D0]; void* u594; u8 p1[0x59C - 0x598]; u8 u59C[0x600 - 0x59C];
    CVector_BEETLE u600; R u610; CVector_BEETLE u620; CVector_BEETLE u630; CVector_BEETLE u640; CVector_BEETLE u650;
    CVector_BEETLE u660; R u670; u8 p2[0x690 - 0x680]; s32 u690; s32 u694; s32 u698; u8 p3[4];
    f32 f6A0; f32 f6A4; s32 u6A8; s32 u6AC; u8 p4[0x704 - 0x6B0]; s32 u704;
};
extern "C" R D_007C2DC0;
extern "C" CVector_BEETLE D_007C2DD0;
extern "C" char D_00998DC0[];
extern "C" CVector_BEETLE func_00984AF0(CVector_BEETLE*, const CVector_BEETLE&);
extern "C" CVector_BEETLE func_00986E70(CVector_BEETLE*, CVector_BEETLE*);
extern "C" CVector_BEETLE func_001F93C0(CVector_BEETLE*);
extern "C" f32 func_00238B10(void*, CVector_BEETLE*, f32);
extern "C" void func_00238560(void*, CVector_BEETLE*, f32);
extern "C" s32 func_00680488();
extern "C" Q4 func_001F8AC0(CVector_BEETLE*, s32);
extern "C" void func_001FA0B0(void*, const CVector_BEETLE*);
extern "C" void func_001F9E80(void*, const Q4*);
extern "C" void func_00278B40(O*, const CVector_BEETLE*);
extern "C" void func_00278BB0(O*, const Q4*);
extern "C" void func_001F94D0(CVector_BEETLE*, f32);
extern "C" SP func_001620C0(void*, const CO_0098D2F0_0098F3A0&, f32);
extern "C" void func_0023B100(O*, s32, s32, s32);
extern "C" void func_00992300(O* s, const CVector_BEETLE& a, const R& q, const CVector_BEETLE& b, const CVector_BEETLE& c, s32 n) {
    func_00984AF0(&s->u600, a);
    s->u610.x = q.x;
    s->u610.y = q.y;
    s->u610.z = q.z;
    s->u610.w = q.w;
    func_00984AF0(&s->u620, b);
    func_00984AF0(&s->u630, c);
    s->u670.x = D_007C2DC0.x;
    s->u670.y = D_007C2DC0.y;
    s->u670.z = D_007C2DC0.z;
    s->u670.w = D_007C2DC0.w;
    s->u698 = n;
    s->f6A0 = 0;
    s->f6A4 = 0;
    s->u694 = 0;
    s->u690 = -1;
    func_00984AF0(&s->u660, D_007C2DD0);
    s->u6A8 = 1;
    s->u6AC = 1;
    func_00238560(s->u594, &s->u650, func_00238B10(s->u594, &s->u600, 1.0f));
    CVector_BEETLE v;
    v.x = (f32)(func_00680488() % 10);
    v.y = (f32)(func_00680488() % 10);
    v.z = (f32)(func_00680488() % 10);
    Q4 r = func_001F8AC0(&v, (s32)(182.04443359375f * (f32)(func_00680488() % 360)));
    func_001FA0B0(s->u4D0, &s->u600);
    func_001F9E80(s->u4D0, &r);
    func_00278B40(s, &s->u600);
    func_00278BB0(s, &r);
    func_001F94D0(&s->u630, 2.0f * (f32)s->u698);
    func_00984AF0(&s->u650, func_00986E70(&s->u650, &s->u630));
    func_00984AF0(&s->u640, func_001F93C0(&s->u620));
    func_001F94D0(&s->u640, -0.1f);
    {
        CO_0098D2F0_0098F3A0 c(D_00998DC0);
        SP r = func_001620C0(s->u59C, c, 0.0f);
    }
    func_0023B100(s, 1, s->u704, 0);
}
