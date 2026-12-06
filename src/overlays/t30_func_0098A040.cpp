#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
extern "C" const CVector_KEEPER D_007C2DD0;
struct Par { f32 a; f32 b; s32 c; f32 d; Par() : a(0), b(0), c(0), d(0) {} };
struct Shot { Par p; CVector_KEEPER v; Shot() : v(D_007C2DD0) {} };
struct E2 { s32 a; s32 b; };
struct E8 { s32 a; s32 b; };
struct M594 { u8 p[0x128]; s32 u128; };
struct G { s32 a; s32 b; u8 c; };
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
    char p0[0x520 - 0x20]; u8 u520[0x10];
    char p0b[0x594 - 0x530]; M594* u594;
    char p0c[0x994 - 0x598]; s32 u994;
    char p0d[0xCE4 - 0x998]; s32 uCE4;
    char p1[0x11A0 - 0xCE8];
    u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p1b[0x11F0 - 0x11B0]; s32 u11F0;
    char p2[0x1248 - 0x11F4]; s32 u1248;
    char p3[0x128C - 0x124C]; s32 u128C; s32 u1290;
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
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF860(void* mgr, s32);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" void func_00985F70(O*, Par*);
extern "C" void func_0098A550(O*, f32, s32);
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern SndMgr* D_00873264;
extern s8 D_008744B8;
extern u8 D_0099F530[];
extern u8 D_0099F520[];
extern void* D_00873234;
extern s8 D_008744BC;
extern u8 D_0099F750[];
extern u8 D_0099F740[];
static inline SndMgr* SMgr() {
    if (!D_00873264) {
        if (!D_008744B8) {
            func_002C2510(D_0099F530);
            __register_global_object(D_0099F530, (void*)func_002C2570, D_0099F520);
            D_008744B8 = 1;
        }
        D_00873264 = (SndMgr*)D_0099F530;
    }
    return D_00873264;
}
static inline void Stop1(s32 a, s32 id) {
    SndMgr* m = SMgr();
    if (m && m->u0 && m->u4) func_002C5000(m->u4, a, id, -1);
}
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
extern G D_0099DDA0[];
extern G D_0099DE6C[];
#define PLAY(G0, P) { G* g = G0; if (g != 0) { if (g->c) func_002C5D30(g->a, P, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); } }
extern "C" void func_0098A040(O* s) {
    if (s->u128C) {
        s32 c = ++s->u1290;
        if (c == 0x48) {
            {
                G* g = D_0099DDA0;
                s32 h = s->u994;
                if (g != 0 && h >= 0) {
                    if (g->c) Stop1(h, g->a);
                    else Stop1(h, g->b);
                }
            }
            PLAY(D_0099DE6C, s->u520)
        } else if (c == 0x50) {
            Shot w;
            w.p.a = 0.39999998f;
            w.p.b = 2.0f;
            w.p.c = 7;
            w.p.d = 0.5f;
            func_00984890(&w.v, CVector_KEEPER(0.0f, 1.0f, 0.0f));
            func_00985F70(s, &w.p);
        }
    }
    if (!(u8)func_002AF860(Mgr(), s->u12F0)) {
        s32 ok = s->u594->u128 != 0;
        if (ok) {
            setanim(s, 0x16, 0, 1, 0.2f);
            s->u11AC = 3;
        }
        if (s->uCE4 == 2) {
            E2 tab[3] = { { 90, 4 }, { 60, 6 }, { 60, 8 } };
            func_0098A550(s, (f32)tab[s->u11F0].a, tab[s->u11F0].b);
        } else {
            func_0098A550(s, 5.0f, -1);
        }
    }
}
