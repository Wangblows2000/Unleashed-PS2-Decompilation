#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086FC70 {
    f32 x; f32 y; f32 z;
    C_0086FC70(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    C_0086FC70(const C_0086FC70& o) { func_001F9760(this, &o); }
    virtual ~C_0086FC70() {}
};
struct Q { f32 x, y, z, w; Q() {} };
struct M { f32 v[16]; };
struct O {
    char p0[0x520]; C_0086FC70 u520;
    char p0b[0x99C - 0x530]; f32 f99C; Q q9A0; char p0c[0x9B8 - 0x9B0]; f32 f9B8;
    char p1[0xCE0 - 0x9BC]; s32 uCE0; s32 uCE4;
    char p2[0xD50 - 0xCE8]; C_0086FC70 uD50; f32 fD60; char p2b[0xD70 - 0xD64]; C_0086FC70 uD70;
    char p3[0x1190 - 0xD80]; C_0086FC70 u1190;
    void func_00993DB0(); void func_00993770(); void func_00994260(); void func_00995B30();
    void func_00996C90(); void func_00996CA0(); void func_00997B30(); void func_00997440();
    void func_00998240(); void func_009986F0(); void func_009997D0(); void func_00999E30();
    void func_0099A2A0(); void func_0099A7E0();
};
typedef void (O::*PM)();
struct T { PM a; PM b; };
static inline void setstate(O* s, s32 n) {
    T tab[12] = {
        { &O::func_00993DB0, &O::func_00993770 },
        { &O::func_00994260, &O::func_00993770 },
        { &O::func_00995B30, &O::func_00996C90 },
        { &O::func_00996CA0, &O::func_00993770 },
        { &O::func_00997B30, &O::func_00993770 },
        { &O::func_00997440, &O::func_00993770 },
        { &O::func_00998240, &O::func_00993770 },
        { &O::func_009986F0, &O::func_00993770 },
        { &O::func_009997D0, &O::func_00993770 },
        { &O::func_00999E30, &O::func_00993770 },
        { &O::func_0099A2A0, &O::func_00993770 },
        { &O::func_0099A7E0, &O::func_00993770 },
    };
    s32 i = s->uCE0;
    s->uCE4 = i;
    (s->*tab[i].b)();
    s->uCE0 = n;
    s->f99C = 0.0f;
    (s->*tab[s->uCE0].a)();
}
extern "C" Q func_001F8AC0(const C_0086FC70&, s32);
extern "C" Q func_001F8840(const Q&, const Q&);
extern "C" Q func_001F8890(const Q&);
extern "C" C_0086FC70 func_00984C20(const C_0086FC70&, const C_0086FC70&);
extern "C" M func_001F8A30(const Q&);
extern "C" C_0086FC70 func_001F9C80(const M&);
extern "C" f32 func_001F93A0(const C_0086FC70&);
extern "C" void func_001F94D0(C_0086FC70*, f32);
extern "C" C_0086FC70 func_00985F60(const C_0086FC70&, const C_0086FC70&);
extern "C" C_0086FC70 func_001F93C0(const C_0086FC70&);
extern "C" C_0086FC70 func_00984890(C_0086FC70*, const C_0086FC70&);
extern "C" void func_00984C30(O*, f32, f32, f32);
extern "C" f32 func_00984AF0(O*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" f32 func_00278F40(O*, f32);
extern "C" f32 func_00278FB0(O*, f32);
extern "C" s32 func_009842C0(O*);
extern "C" void func_00995100(O* s) {
    Q q = func_001F8AC0(C_0086FC70(0.0f, 1.0f, 0.0f), (s32)(182.04443f * s->f9B8));
    s->q9A0 = func_001F8840(q, s->q9A0);
    s->q9A0 = func_001F8890(s->q9A0);
    C_0086FC70 d = func_00984C20(s->u520, s->u1190);
    C_0086FC70 f = func_001F9C80(func_001F8A30(s->q9A0));
    func_001F94D0(&f, func_001F93A0(d));
    C_0086FC70 g = func_00985F60(s->u1190, f);
    g.y = s->u520.y;
    s->uD50.x = g.x - s->u520.x;
    s->uD50.z = g.z - s->u520.z;
    func_00984890(&s->uD50, func_001F93C0(s->uD50));
    func_001F94D0(&s->uD50, s->fD60);
    func_00984C30(s, 0.1f, 4.0f, 10.0f);
    f32 dist = func_00984AF0(s);
    C_0086FC70 a(s->uD50);
    func_00984890(&a, func_001F93C0(a));
    C_0086FC70 b(s->uD70);
    func_00984890(&b, func_001F93C0(b));
    f32 rb = func_00278F40(s, (f32)(s32)(10430.378f * func_0067B4B8(b.z, b.x)) * 0.0054931640625f);
    f32 ra = func_00278F40(s, (f32)(s32)(10430.378f * func_0067B4B8(a.z, a.x)) * 0.0054931640625f);
    f32 r = func_00278FB0(s, ra - rb);
    if (func_009842C0(s)) {
        if ((r > 0.0f && s->f9B8 < 0.0f) || (r < 0.0f && s->f9B8 > 0.0f) || dist <= 7.0f) {
            setstate(s, 2);
        }
    }
}
