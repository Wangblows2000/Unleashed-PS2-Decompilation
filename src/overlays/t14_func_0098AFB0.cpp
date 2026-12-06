#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q { u8 b[0x40]; };
struct P { u8 u0[0x10]; s32 u10; };
struct G { s32 a; s32 b; u8 c; };
struct E8 { s32 a; s32 b; };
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
    char p0[0x4D0 - 0x20]; u8 u4D0[0x50];
    u8 u520[0x10]; char p0b[0x594 - 0x530]; void* u594;
    char p1[0xC8C - 0x598]; s32 uC8C[6]; s32 uCA4; s32 uCA8; u8 pCAC[0xDB8 - 0xCAC]; u8 uDB8[8];
    char p1b[0x1190 - 0xDC0]; u8 u1190[0x10]; u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p2[0x11F0 - 0x11B0]; s32 u11F0; char p2b[0x1248 - 0x11F4]; s32 u1248; P* u124C;
    char p3[0x1260 - 0x1250]; u8 u1260[0x10];
    char p4[0x12D8 - 0x1270]; s32 u12D8; s32 u12DC;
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
struct CC_0099C400 {
    CVector_KEEPER a; CVector_KEEPER b;
    s32 f20; s32 f24; s32 f28; s32 f2C; f32 f30; f32 f34; f32 f38; f32 f3C; f32 f40; f32 f44; s32 f48; f32 f4C; f32 f50;
    CC_0099C400();
};
extern "C" void* func_000D6BD0(unsigned int);
struct CC_0099C6F0 {
    char pad[0x670];
    CC_0099C6F0(const CC_0099C400&);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_00984C20(void*, void*);
extern "C" CVector_KEEPER func_001F93C0(void*);
extern "C" void func_001F94D0(void*, f32);
extern "C" s32 func_002F37E0(void*);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern G D_0099DD94[];
extern "C" void func_0098AFB0(O* s) {
    if (s->v28()) {
        setanim(s, 0x14, 0, 1, 1.0f);
        CC_0099C400 p;
        func_00984890(&p.a, *(CVector_KEEPER*)s->u520);
        func_00984890(&p.b, func_00984C20(s->u1190, &p.a));
        func_00984890(&p.b, func_001F93C0(&p.b));
        func_001F94D0(&p.b, 15.0f);
        p.f20 = 1;
        p.f24 = func_002F37E0(s->uDB8);
        p.f2C = s->uCA8;
        p.f28 = s->uCA4;
        p.f30 = s->uC8C[s->u11F0];
        p.f34 = 35.0f;
        p.f38 = 10.0f;
        p.f3C = 0.5f;
        p.f40 = 6.0f;
        p.f44 = 6.0f;
        p.f48 = 0xA3;
        p.f4C = 3.0f;
        p.f50 = 15.0f;
        new CC_0099C6F0(p);
        s->u11AC = 2;
        G* g = D_0099DD94;
        if (g != 0) {
            if (g->c) func_002C5D30(g->a, s->u520, 500.0f, 0, 0);
            else func_002C5C30(g->b, 0, 0, 0);
        }
    }
}
