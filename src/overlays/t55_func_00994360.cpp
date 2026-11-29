#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct C_0086FC70 {
    f32 x; f32 y; f32 z;
    C_0086FC70(const C_0086FC70& o) { func_001F9760(this, &o); }
    virtual ~C_0086FC70() {}
};
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28();
};
struct M594 { char p[0x110]; f32 f110; };
class O : public B {
public:
    char p0[0x520 - 0x20]; C_0086FC70 u520;
    char p0a[0x594 - 0x530]; M594* u594;
    char p0b[0x99C - 0x598]; f32 f99C;
    char p1[0xCE0 - 0x9A0]; s32 uCE0; s32 uCE4;
    char p2[0xD50 - 0xCE8]; C_0086FC70 uD50; f32 fD60; f32 fD64; f32 fD68; s32 pD6C; C_0086FC70 uD70;
    char p3[0x1190 - 0xD80]; C_0086FC70 u1190; s32 u11A0;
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
extern "C" f32 func_00984AF0(O*);
extern "C" s32 func_00984B00(O*, C_0086FC70*, f32);
extern "C" void func_00984C30(O*, f32, f32, f32);
extern "C" void func_00984E10(O*);
extern "C" C_0086FC70 func_00984C20(const C_0086FC70&, const C_0086FC70&);
extern "C" C_0086FC70 func_001F93C0(const C_0086FC70&);
extern "C" C_0086FC70 func_00984890(C_0086FC70*, const C_0086FC70&);
extern "C" void func_001F94D0(C_0086FC70*, f32);
extern "C" C_0086FC70 func_00985F60(const C_0086FC70&, const C_0086FC70&);
extern "C" s32 func_009842C0(O*);
extern "C" void func_00984210(O*, s32, s32, s32, f32);
extern "C" void func_00984D30(O*);
extern "C" void func_00987DA0(O*, s32, s32);
extern "C" void func_00994360(O* s) {
    C_0086FC70 p(s->u1190);
    f32 dist = func_00984AF0(s);
    if (!func_00984B00(s, &s->u1190, 150.0f)) {
        f32 f = s->u594->f110;
        if (f >= 3.0f && f <= 10.0f) func_00984C30(s, 5.0f, 20.0f, 10.0f);
        if (s->v28()) setstate(s, 1);
    } else {
        func_00984E10(s);
        C_0086FC70 d = func_00984C20(p, s->u520);
        func_00984890(&d, func_001F93C0(d));
        if (s->u11A0 != 0x10) {
            func_001F94D0(&d, 2.5f);
        } else {
            func_001F94D0(&d, 7.5f);
        }
        f32 y = s->uD50.y;
        func_00984890(&s->uD50, func_00985F60(s->uD70, d));
        s->uD50.y = y;
        func_00984890(&s->uD50, func_001F93C0(s->uD50));
        func_001F94D0(&s->uD50, s->fD60);
        if (s->u11A0 == 0x1D && dist > 20.0f && func_009842C0(s)) {
            func_00984210(s, 0x10, 1, 1, 0.2f);
            s->fD64 = 20.0f;
            s->fD68 = 0.1f;
        }
        func_00984D30(s);
        if (dist < 20.0f && s->u11A0 == 0x10) {
            if (func_00984B00(s, &s->u1190, 120.0f)) func_00987DA0(s, 3, 2);
        } else if (dist < 50.0f && func_009842C0(s) && s->u11A0 != 0x10) {
            setstate(s, 2);
        }
    }
}
