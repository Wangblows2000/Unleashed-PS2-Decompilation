#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_LANCER {
    f32 x, y, z;
    CVector_LANCER() { func_001F94C0(this); }
    virtual ~CVector_LANCER() {}
};
struct Q {
    f32 x, y, z, w;
    Q() {}
    Q(const Q& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Q& operator=(const Q& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct E { s32 a; s32 b; s32 c; s32 d; };
struct G { s32 a; s32 b; s32 c; s32 d; s32 e; };
extern "C" G D_0099F340[];
struct T0 { u8 p[0x1C]; };
struct S : T0 {
    virtual void v0();
    u8 p20[0x4D0 - 0x20]; u8 u4D0[0x594 - 0x4D0]; void* p594; u8 p598[8];
    E a5A0[3]; s32 w5D0; s32 w5D4; s32 w5D8; u8 p5DC[0xC];
    s32 w5E8; f32 f5EC; CVector_LANCER v5F0; CVector_LANCER v600; Q q610; CVector_LANCER u620;
    CVector_LANCER v630; CVector_LANCER v640; CVector_LANCER v650; CVector_LANCER u660; s32 w670; s32 w674;
};
extern "C" CVector_LANCER func_00985EE0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" CVector_LANCER func_009865F0(const CVector_LANCER&, const CVector_LANCER&);
extern "C" CVector_LANCER func_001F93C0(const CVector_LANCER*);
extern "C" f32 func_00238B10(void*, const CVector_LANCER*, f32);
extern "C" void func_00238560(void*, const CVector_LANCER*, f32);
extern "C" s32 func_00680488();
extern "C" Q func_001F8AC0(const CVector_LANCER*, s32);
extern "C" void func_001FA0B0(void*, const CVector_LANCER*);
extern "C" void func_001F9E80(void*, const Q*);
extern "C" void func_00278B40(S*, const CVector_LANCER*);
extern "C" void func_00278BB0(S*, const Q*);
extern "C" void func_001F94D0(CVector_LANCER*, f32);
extern "C" void func_0099A870(S*, s32);
extern "C" void func_00999EA0(S* s, const CVector_LANCER& a, const Q* q, const CVector_LANCER& b, const CVector_LANCER& c, s32 n) {
    func_00985EE0(s->v5F0, a);
    func_00985EE0(s->v600, a);
    s->q610 = *q;
    func_00985EE0(s->u620, b);
    func_00985EE0(s->v630, c);
    s->w5D8 = n;
    s->w5E8 = 0;
    s->f5EC = 0.0f;
    s->w5D4 = 0;
    s->w5D0 = -1;
    func_00985EE0(s->u660, a);
    s->w670 = 1;
    s->w674 = 1;
    for (u32 i = 0; i < 3; i++) {
        s->a5A0[i].a = D_0099F340[i].c;
        s->a5A0[i].c = -1;
    }
    func_00238560(s->p594, &s->v650, func_00238B10(s->p594, &s->v600, 1.0f));
    CVector_LANCER v;
    v.x = func_00680488() % 10;
    v.y = func_00680488() % 10;
    v.z = func_00680488() % 10;
    Q r = func_001F8AC0(&v, (s32)(182.04444f * (func_00680488() % 360)));
    func_001FA0B0(s->u4D0, &s->v600);
    func_001F9E80(s->u4D0, &r);
    func_00278B40(s, &s->v600);
    func_00278BB0(s, &r);
    if (s->w5D8 == 0) {
        func_001F94D0(&s->v630, (func_00680488() % 2 != 0) ? 1 : -1);
    } else {
        func_001F94D0(&s->v630, 2.0f * s->w5D8);
    }
    func_00985EE0(s->v650, func_009865F0(s->v650, s->v630));
    func_00985EE0(s->v640, func_001F93C0(&s->u620));
    func_001F94D0(&s->v640, -0.2f);
    func_0099A870(s, 0);
}
