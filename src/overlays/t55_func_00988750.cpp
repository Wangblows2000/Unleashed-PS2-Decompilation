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
    char p0c[0xB44 - 0x598]; f32 fB44[4];
    char p1[0xD70 - 0xB54]; CVector_KEEPER uD70; u8 pD80[0x40]; E90 uDC0[1];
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
extern "C" f32 D_008702B4;
extern G D_0099DD64[];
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
static inline void effect(O* s) {
    M40 m3;
    M40 m2(D_007C2DE0);
    s32 a = s->u124C->uC;
    if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m3, &s->u4D0) == 0) {
        m3 = s->u4D0;
    }
    CVector_KEEPER p2 = func_001F9D00(m3);
    p2.y = p2.y - 0.75f;
    func_001FA090(&m2, 2.5f, 2.5f, 2.5f);
    func_001F9D70(&m2, &p2);
    func_002AF780(mgr(), 0x9B, &m2, 0, 1);
}
extern "C" void func_00988750(O* s) {
    u32 fr = (u32)s->u594->f110;
    s32 b;
    if (fr < 4) {
        func_00984890(&s->u1050, func_00984C20(s->u1190, s->u520));
        s->u1050.y = 0.0f;
        func_00984890(&s->u1050, func_001F93C0(s->u1050));
        func_00278C80(s, &s->u1050, &s->uD70, 5.0f, 20.0f, 10.0f);
        func_00984890(&s->uD70, func_001F9C80(func_001F8A30(s->u530)));
    }
    switch (s->u1248) {
    case 0:
        b = fr < 3;
        if (!b) {
            s32 i = s->u1048;
            if (i != -1) {
                s32 k = D_0099DD20[i];
                if (k >= 0) func_002F72F0(&s->uDC0[k], 1, s);
            }
            s->u1248++;
        }
        break;
    case 1:
        b = fr < 6;
        if (!b) {
            M40 m1;
            s32 a = s->u124C->uC;
            if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m1, &s->u4D0) == 0) {
                m1 = s->u4D0;
            }
            CVector_KEEPER p1 = func_001F9D00(m1);
            { G* g = D_0099DD64; PLAY(g, &p1); }
            effect(s);
            S st;
            st.a = D_008702B4;
            st.b = 2.0f;
            st.c = 10;
            st.d = 0.5f;
            func_00984890(&st.v, CVector_KEEPER(0.0f, 1.0f, 0.0f));
            func_00985F70(s, &st);
            s->u1248++;
        }
        break;
    case 2:
        b = fr < 9;
        if (!b) {
            s32 i = s->u1048;
            if (i != -1) {
                s32 k = D_0099DD20[i];
                if (k >= 0) func_002F72F0(&s->uDC0[k], 0, s);
            }
            s->f11A4 = s->fB44[s->u11F0];
            s->u1214 = 1;
            s->u1248++;
        }
        break;
    case 3:
        b = fr < 11;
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
