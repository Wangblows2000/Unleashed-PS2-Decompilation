#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct M40 {
    u8 b[0x40];
    M40() {}
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
extern "C" const M40 D_007C2DE0;
extern "C" const CVector_KEEPER D_007C2DD0;
struct S {
    f32 a; f32 b; s32 c; f32 d; CVector_KEEPER v;
    S() : a(0.0f), b(0.0f), c(0), d(0.0f), v(D_007C2DD0) {}
};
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
struct R4 { s32 v; };
extern "C" R4 func_002F3800(void*, s32);
extern "C" s32 func_002F37E0(void*);
extern "C" void Vec3_Normalize(CVector_KEEPER*);
extern "C" void func_001F94D0(CVector_KEEPER*, f32);
struct G { s32 a; s32 b; u8 c; };
struct P { u8 p[0xC]; s32 uC; };
struct E90 { u8 b[0x90]; };
struct M594 { char p[0x110]; f32 f110; };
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
class O : public B {
public:
    char p0[0x4D0 - 0x20]; M40 u4D0; CVector_KEEPER u510; CVector_KEEPER u520; u8 u530[0x10];
    char p0b[0x594 - 0x540]; M594* u594;
    char p0c[0xB7C - 0x598]; s32 uB7C[3]; f32 fB88[3]; s32 uB94; s32 uB98;
    char p1[0xDBC - 0xB9C]; u8 uDBC[4]; E90 uDC0[1];
    char p1b[0x1048 - 0xE50]; s32 u1048; s32 p104C; CVector_KEEPER u1050;
    char p1c[0x1190 - 0x1060]; CVector_KEEPER u1190;
    char p1d[0x11A4 - 0x11A0]; f32 f11A4; char p1e[0x11B0 - 0x11A8]; s32 u11B0;
    char p1f[0x11F0 - 0x11B4]; s32 u11F0;
    char p1g[0x1214 - 0x11F4]; s32 u1214;
    char p2[0x1248 - 0x1218]; s32 u1248; P* u124C;
};
extern "C" CVector_KEEPER func_00984C20(const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" CVector_KEEPER func_001F93C0(const CVector_KEEPER&);
extern "C" void func_00278C80(O*, void*, void*, f32, f32, f32);
extern "C" M40 func_001F8A30(void*);
extern "C" CVector_KEEPER func_001F9C80(const M40&);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" void func_002F72F0(void*, s32, O*);
extern "C" s32 D_0099DD20[];
extern "C" s32 func_0039CCB0(void*, s32, void*, void*);
extern "C" CVector_KEEPER func_001F9D00(const M40&);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_002AF780(void*, s32, void*, s32, s32);
extern "C" void func_00985F70(O*, S*);
extern "C" f32 D_00870178;
extern G D_0099DD58[];
extern G D_0099DD70[];
extern G D_0099DD4C[];
#define PLAY(g, pos) if (g != 0) { if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); }
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
static inline void* mgr() {
    if (!D_00873234) {
        if (!D_008744BC) {
            func_002AF3C0(D_0099F750);
            __register_global_object(D_0099F750, (void*)func_002AF400, D_0099F740);
            D_008744BC = 1;
        }
        D_00873234 = D_0099F750;
    }
    return D_00873234;
}
extern "C" void func_00989110(O* s) {
    u32 fr = (u32)s->u594->f110;
    s32 b;
    switch (s->u1248) {
    case 0:
        b = fr < 2;
        if (!b) {
            M40 m;
            s32 a = s->u124C->uC;
            if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m, &s->u4D0) == 0) {
                m = s->u4D0;
            }
            CVector_KEEPER p = func_001F9D00(m);
            { G* g = D_0099DD58; PLAY(g, &p); }
            s->u1248++;
        }
        break;
    case 1:
        b = fr < 12;
        if (!b) {
            M40 m(D_007C2DE0);
            s32 a = s->u124C->uC;
            if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m, &s->u4D0) == 0) {
                m = s->u4D0;
            }
            CC_0099C400 p;
            func_00984890(&p.a, func_001F9D00(m));
            p.a.y = p.a.y - 0.75f;
            func_00984890(&p.b, func_00984C20(s->u1190, p.a));
            Vec3_Normalize(&p.b);
            func_001F94D0(&p.b, 3.0f);
            p.f20 = 1;
            p.f24 = func_002F37E0(s->uDBC);
            p.f2C = s->uB98;
            p.f28 = s->uB94;
            p.f30 = (f32)s->uB7C[s->u11F0] / 2.0f;
            p.f34 = 18.0f;
            p.f3C = 0.5f;
            p.f40 = 6.25f;
            p.f44 = 1.0f;
            p.f48 = 0x9A;
            p.f4C = 5.0f;
            new CC_0099C6F0(p);
            func_002F3800(s->uDBC, 0);
            { G* g = D_0099DD70; PLAY(g, &p); }
            S st;
            st.a = D_00870178;
            st.b = 2.0f;
            st.c = 5;
            st.d = 0.5f;
            func_00984890(&st.v, CVector_KEEPER(0.0f, 1.0f, 0.0f));
            func_00985F70(s, &st);
            s->u1248++;
        }
        break;
    case 2:
        b = fr < 15;
        if (!b) {
            s32 i = s->u1048;
            if (i != -1) {
                s32 k = D_0099DD20[i];
                if (k >= 0) func_002F72F0(&s->uDC0[k], 0, s);
            }
            s->f11A4 = s->fB88[s->u11F0];
            s->u1214 = 1;
            s->u1248++;
        }
        break;
    case 3:
        b = fr < 17;
        if (!b) {
            s->f11A4 = 1.0f;
            s->u1214 = 0;
            M40 m;
            s32 a = s->u124C->uC;
            if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m, &s->u4D0) == 0) {
                m = s->u4D0;
            }
            CVector_KEEPER p = func_001F9D00(m);
            { G* g = D_0099DD4C; PLAY(g, &p); }
            s->u1248++;
        }
        break;
    }
    if (s->v28()) s->u11B0 = 1;
}
