#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
struct CC_0099C400 {
    CVector_KEEPER a; CVector_KEEPER b;
    s32 u20; s32 u24; s32 u28; s32 u2C; s32 u30; f32 f34; f32 f38; f32 f3C; f32 f40; f32 f44; s32 u48; f32 f4C; s32 u50;
    CC_0099C400();
};
extern "C" void* func_000D6BD0(unsigned int);
struct CC_0099C6F0 {
    u8 pad[0x670];
    CC_0099C6F0(const CC_0099C400&);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct G { s32 a; s32 b; u8 c; };
struct E8 { s32 a; s32 b; };
struct W { u8 p[0x380]; u8 b380; };
extern "C" E8 D_0099DB54[];
extern "C" void func_0039C140(void*, s32);
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(u32, s32, s32, f32); virtual void v27(); virtual s32 v28();
};
class O : public B {
public:
    char p0[0x520 - 0x20]; CVector_KEEPER u520;
    char p0b[0x594 - 0x530]; void* u594;
    char p1[0x110C - 0x598]; s32 u110C;
    char p1c[0x1190 - 0x1110]; CVector_KEEPER u1190;
    u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p2[0x1248 - 0x11B0]; s32 u1248;
};
static inline void setanim(O* s, u32 a, s32 b, s32 c, f32 f) {
    if (a < 0x35) {
        s->u1248 = 0;
        s->u11A0 = a;
        s->u11A8 = c;
        if (s->u11A8) func_0039C140(s->u594, D_0099DB54[a].a);
        else func_0039C140(s->u594, 0);
        s->v26(a, b, 0, f);
    }
}
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(const CVector_KEEPER&);
extern "C" CVector_KEEPER func_009848E0(O*);
extern "C" CVector_KEEPER func_009849B0(O*);
extern "C" void func_001F94D0(CVector_KEEPER*, f32);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern W* D_008730C4;
extern G D_0099DDC4[];
extern "C" void func_0098AB60(O* s) {
    s32 fl = 1;
    if (s->v28()) {
        setanim(s, 0x14, 0, 1, 1.0f);
        CC_0099C400 p;
        func_00984890(&p.a, s->u520);
        if ((u32)(s->u110C - 7) < 2) {
            func_00984890(&p.b, func_00984C20(func_009848E0(s), func_009849B0(s)));
            func_00984890(&p.b, func_001F93C0(p.b));
            func_001F94D0(&p.b, 20.0f);
        } else {
            if (D_008730C4->b380) fl = 0;
            func_00984890(&p.b, func_00984C20(s->u1190, p.a));
            func_00984890(&p.b, func_001F93C0(p.b));
            func_001F94D0(&p.b, 15.0f);
        }
        p.f3C = 0.5f;
        p.f40 = 10.0f;
        p.f34 = 50.0f;
        p.f44 = 10.0f;
        p.u48 = 0x9E;
        p.f38 = 10.0f;
        p.f4C = 1.0f;
        p.u2C = fl;
        p.u28 = 1;
        p.u20 = 0;
        p.u30 = 0;
        new CC_0099C6F0(p);
        s->u11AC = 2;
        G* g = D_0099DDC4;
        if (g != 0) {
            if (g->c) func_002C5D30(g->a, &s->u520, 500.0f, 0, 0);
            else func_002C5C30(g->b, 0, 0, 0);
        }
    }
}
