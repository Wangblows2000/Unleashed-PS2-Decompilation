#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
struct G { s32 a; s32 b; u8 c; };
struct E8 { s32 a; s32 b; };
struct M594 { u8 p[0x110]; f32 f110; };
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
    char p0b[0x594 - 0x530]; M594* u594;
    char p0c[0x994 - 0x598]; s32 u994;
    char p1[0x11A0 - 0x998];
    u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p2[0x1248 - 0x11B0]; s32 u1248;
    char p3[0x1290 - 0x124C]; s32 u1290;
    char p4[0x12F0 - 0x1294]; s32 u12F0;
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
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_001F9D70(M*, const CVector_KEEPER&);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
extern G D_0099DEC0[];
extern G D_0099DDA0[];
static inline void* Mgr() {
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
extern "C" void func_00989D70(O* s) {
    if (s->u594->f110 >= 20.0f) {
        if (s->u1248 == 0) {
            G* g = D_0099DEC0;
            if (g != 0) {
                if (g->c) func_002C5D30(g->a, &s->u520, 500.0f, 0, 0);
                else func_002C5C30(g->b, 0, 0, 0);
            }
            s->u1248++;
        }
    }
    if (s->v28()) {
        setanim(s, 0x17, 1, 1, 0.2f);
        {
            M q(D_007C2DE0);
            CVector_KEEPER v(s->u520);
            v.y += 12.5f;
            func_001FA090(&q, 2.5f, 2.5f, 2.5f);
            func_001F9D70(&q, v);
            s->u12F0 = func_002AF780(Mgr(), 0xA0, &q, 0, 1);
            func_002AF780(Mgr(), 0xA1, &q, 0, 1);
        }
        s->u11AC = 2;
        s->u1290 = 0;
        G* g = D_0099DDA0;
        s32 r;
        if (g != 0) {
            if (g->c) r = func_002C5D30(g->a, &s->u520, 500.0f, 0, 0);
            else r = func_002C5C30(g->b, 0, 0, 0);
        } else {
            r = -1;
        }
        s->u994 = r;
    }
}
